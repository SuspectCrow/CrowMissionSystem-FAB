#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "Structs/SCMissionInstance.h"
#include "Structs/SCObjectiveHandle.h"

#include "SCMissionsComponent.generated.h"

class USCMissionDefinition;
struct FSCObjectiveHandle;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMissionStateChanged, int32, MissionIndex);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnObjectiveStateChanged, FGameplayTag, ObjectiveTag, FSCObjectiveHandle, ObjectiveHandle);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnMissionInstancesUpdated);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnRelevantLocationsUpdated, const FGameplayTagContainer&, ActiveLocations);

UCLASS(ClassGroup=(Custom), Blueprintable, BlueprintType, meta=(BlueprintSpawnableComponent))
class CROWMISSIONSYSTEM_API USCMissionsComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	USCMissionsComponent();
	
	virtual void BeginPlay() override;
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
	UPROPERTY(BlueprintAssignable, Category="SC|Mission|Core")
	FOnMissionStateChanged OnMissionAdded;
	
	UPROPERTY(BlueprintAssignable, Category="SC|Mission|Core")
	FOnMissionStateChanged OnMissionUpdated;

	UPROPERTY(BlueprintAssignable, Category="SC|Mission|Core")
	FOnMissionStateChanged OnMissionCompleted;
	
	UPROPERTY(BlueprintAssignable, Category="SC|Mission|Core")
	FOnMissionStateChanged OnMissionCancelled;
	
	UPROPERTY(BlueprintAssignable, Category="SC|Mission|Objective")
	FOnObjectiveStateChanged OnObjectiveUpdated;
	
	UPROPERTY(BlueprintAssignable, Category="SC|Mission|Core")
	FOnMissionInstancesUpdated OnMissionInstancesUpdated;
	
	UPROPERTY(BlueprintAssignable, Category="SC|Mission|Events")
	FOnRelevantLocationsUpdated OnRelevantLocationsUpdated;
	
	/**
	 * @param NewMission The mission definition to add.
	 * @return The index of the added mission, or INDEX_NONE if it failed.
	 */
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category="SC|Mission|Core")
	int32 AddMission(const USCMissionDefinition* NewMission);
	
	UFUNCTION(Server, Reliable)
	void Server_AddMission(const USCMissionDefinition* NewMission);

	/**
	 * @param MissionIndex 
	 */
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category = "SC|Mission")
	void ActivateMission(int32 MissionIndex);
	
	/**
	 * @param MissionIndex The index of the mission to cancel.
	 * @return True if the mission was successfully cancelled, false otherwise.
	 */
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category="SC|Mission|Core")
	bool CancelMission(int32 MissionIndex);

	/**
	 * @param MissionIndex The index of the mission to pin.
	 */
	UFUNCTION(BlueprintCallable, Category="SC|Mission|Core")
	void ToggleMissionPin(int32 MissionIndex);

	/**
	 * @param MissionIndex The index of the mission to pin on the server.
	 */
	UFUNCTION(Server, Reliable)
	void Server_ToggleMissionPin(int32 MissionIndex);
	/**
	 * @param ObjectiveTag The gameplay tag of the objective to update.
	 * @param Value The amount to add to the objective's progress.
	 */
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category="SC|Mission|Objective")
	void ReportObjectiveUpdate(FGameplayTag ObjectiveTag, int32 Value);
	
	/** * @param MissionDefinition The mission definition to check.
	 * @return True if the component already has an active or completed instance of the specified mission.
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="SC|Mission|Core")
	bool HasMission(const USCMissionDefinition* MissionDefinition);
	
	/** * @param MissionDefinition The mission definition to search for.
	 * @return The index of the mission instance if found, or INDEX_NONE if not found.
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="SC|Mission|Core", meta=(CompactNodeTitle="Find Mission Index"))
	int32 FindMissionIndexByDefinition(const USCMissionDefinition* MissionDefinition) const;
	
	/** * @param MissionIndex The index of the mission to retrieve.
	 * @return The runtime instance data for the mission at the specified index.
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="SC|Mission|Core")
	FSCMissionInstance GetMissionInstance(const int32& MissionIndex);
	
	/**
	 * @return All mission instances whose status is Active.
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="SC|Mission|Core")
	TArray<FSCMissionInstance> GetActiveMissions() const;
	
	/** * @param MissionIndex The index of the mission to check.
	 * @return True if the mission at the given index is valid and tracked.
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="SC|Mission|Helpers")
	bool IsMissionValid(int32 MissionIndex) const;
	
	/** * @param MissionIndex The index of the mission to check.
	 * @return True if all objectives for the mission at the given index have been completed.
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="SC|Mission|Helpers")
	bool AreAllObjectivesCompleted(int32 MissionIndex) const;
	
	/** * @param MissionIndex The index of the mission.
	 * @param ObjectiveTag The tag of the objective to find.
	 * @return The index of the objective within the mission based on its tag.
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="SC|Mission|Helpers")
	int32 FindObjectiveIndexByTag(int32 MissionIndex, FGameplayTag ObjectiveTag) const;
	
	/** * @param Handle The handle of the objective.
	 * @param OutObjectiveProgress The progress information for the objective.
	 * @return True if the progress information was successfully retrieved.
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="SC|Mission|Helpers")
	bool GetObjectiveProgress(const FSCObjectiveHandle& Handle, FSCObjectiveProgress& OutObjectiveProgress) const;
	
	/** * @param Handle The handle of the objective.
	 * @param OutObjectiveDefinition The static definition for the objective.
	 * @return True if the objective definition was successfully retrieved.
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="SC|Mission|Helpers")
	bool GetObjectiveDefinition(const FSCObjectiveHandle& Handle, FSCObjectiveDefinition& OutObjectiveDefinition) const;
	
	/** * @return A list of all mission instances for saving.
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="SC|Mission|Save")
	TArray<FSCMissionInstance> GetMissionSaveData() const;
	
	/** * @param SavedData The previously saved mission data to restore.
	 */
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category="SC|Mission|Save")
	void LoadMissionSaveData(const TArray<FSCMissionInstance>& SavedData);
	
	/**
	 * Checks if the specified mission's current status matches the given status.
	 * @param MissionIndex The index of the mission to check.
	 * @param StatusToCheck The status to compare against.
	 * @return True if the mission is valid and its status matches the given status.
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="SC|Mission|Helpers", meta=(CompactNodeTitle="Status == "))
	bool IsMissionStatusEqual(int32 MissionIndex, ESCMissionStatus StatusToCheck) const;
	
	UFUNCTION(BlueprintCallable, Category="SC|Mission|Internal")
	void BroadcastActiveLocations();
	
	/**
	 * @param MissionIndex 
	 * @param MissionDef 
	 */
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category = "SC|Mission|Internal")
	void StartMissionDirector(int32 MissionIndex, const USCMissionDefinition* MissionDef);
	
protected:

	UPROPERTY(ReplicatedUsing=OnRep_MissionInstances, VisibleInstanceOnly, BlueprintReadOnly, Category="SC|Mission|Core")
	TArray<FSCMissionInstance> MissionInstances;
	
	UFUNCTION()
	void OnRep_MissionInstances();
	
private:
	TArray<FSCMissionInstance> MissionInstances_Previous;
	
	TMap<FGameplayTag, TArray<TPair<int32, int32>>> ActiveObjectiveLookup;
	
	void UpdateObjectiveLookup();
};