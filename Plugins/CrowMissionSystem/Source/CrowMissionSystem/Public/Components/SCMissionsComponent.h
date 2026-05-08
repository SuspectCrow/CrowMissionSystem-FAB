// Copyright (c) 2025 SuspectCrow. All rights reserved.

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

/**
 * Component that manages missions for an actor (typically a player character or controller).
 * Handles mission tracking, objective progress, rewards, and persistence.
 */
UCLASS(ClassGroup=(Custom), Blueprintable, BlueprintType, meta=(BlueprintSpawnableComponent))
class CROWMISSIONSYSTEM_API USCMissionsComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	USCMissionsComponent();
	
	virtual void BeginPlay() override;
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
	/** Broadcast when a new mission is added. */
	UPROPERTY(BlueprintAssignable, Category="SC|Mission|Core")
	FOnMissionStateChanged OnMissionAdded;
	
	/** Broadcast when a mission's progress is updated. */
	UPROPERTY(BlueprintAssignable, Category="SC|Mission|Core")
	FOnMissionStateChanged OnMissionUpdated;

	/** Broadcast when a mission is successfully completed. */
	UPROPERTY(BlueprintAssignable, Category="SC|Mission|Core")
	FOnMissionStateChanged OnMissionCompleted;
	
	/** Broadcast when an objective's progress is updated. */
	UPROPERTY(BlueprintAssignable, Category="SC|Mission|Objective")
	FOnObjectiveStateChanged OnObjectiveUpdated;
	
	/** 
	 * Adds a new mission to this component.
	 * @param NewMission The mission definition to add.
	 * @return The index of the added mission, or INDEX_NONE if it failed.
	 */
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category="SC|Mission|Core")
	int32 AddMission(const USCMissionDefinition* NewMission);

	/**
	 * Attempts to cancel an active mission.
	 * @param MissionIndex The index of the mission to cancel.
	 * @return True if the mission was successfully cancelled, false otherwise.
	 */
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category="SC|Mission|Core")
	bool CancelMission(int32 MissionIndex);

	/**
	 * Pins a specific mission to be highlighted in the HUD/UI.
	 * Allows players to focus on a particular mission's progress.
	 * @param MissionIndex The index of the mission to pin.
	 */
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category="SC|Mission|Core")
	void ToggleMissionPin(int32 MissionIndex);

	/**
	 * Updates the progress of an objective based on its tag.
	 * @param ObjectiveTag The gameplay tag of the objective to update.
	 * @param Value The amount to add to the objective's progress.
	 */
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category="SC|Mission|Objective")
	void ReportObjectiveUpdate(FGameplayTag ObjectiveTag, int32 Value);
	
	/** Checks if the component already has an active or completed instance of the specified mission. */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="SC|Mission|Core")
	bool HasMission(const USCMissionDefinition* MissionDefinition);
	
	/** * Finds the index of an active or completed mission instance based on its definition.
	 * @param MissionDefinition The mission definition to search for.
	 * @return The index of the mission instance if found, or INDEX_NONE if not found.
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="SC|Mission|Core", meta=(CompactNodeTitle="Find Mission Index"))
	int32 FindMissionIndexByDefinition(const USCMissionDefinition* MissionDefinition) const;
	
	/** Retrieves the runtime instance data for a mission at the specified index. */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="SC|Mission|Core")
	FSCMissionInstance GetMissionInstance(const int32& MissionIndex);
	
	/** Returns true if the mission at the given index is valid and tracked. */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="SC|Mission|Helpers")
	bool IsMissionValid(int32 MissionIndex) const;
	
	/** Returns true if all objectives for the mission at the given index have been completed. */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="SC|Mission|Helpers")
	bool AreAllObjectivesCompleted(int32 MissionIndex) const;
	
	/** Finds the index of an objective within a mission based on its tag. */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="SC|Mission|Helpers")
	int32 FindObjectiveIndexByTag(int32 MissionIndex, FGameplayTag ObjectiveTag) const;
	
	/** Gets progress information for a specific objective via its handle. */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="SC|Mission|Helpers")
	bool GetObjectiveProgress(const FSCObjectiveHandle& Handle, FSCObjectiveProgress& OutObjectiveProgress) const;
	
	/** Gets the static definition for a specific objective via its handle. */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="SC|Mission|Helpers")
	bool GetObjectiveDefinition(const FSCObjectiveHandle& Handle, FSCObjectiveDefinition& OutObjectiveDefinition) const;
	
	/** Returns a list of all mission instances for saving. */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="SC|Mission|Save")
	TArray<FSCMissionInstance> GetMissionSaveData() const;
	
	/** Restores mission state from previously saved data. */
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category="SC|Mission|Save")
	void LoadMissionSaveData(const TArray<FSCMissionInstance>& SavedData);
	
protected:

	/** Replicated list of current mission instances. */
	UPROPERTY(ReplicatedUsing=OnRep_MissionInstances, BlueprintReadOnly, Category="SC|Mission|Core")
	TArray<FSCMissionInstance> MissionInstances;
	
	UFUNCTION()
	void OnRep_MissionInstances();
	
private:
	/** Internal lookup map for quickly finding active objectives by their tag. */
	TMap<FGameplayTag, TArray<TPair<int32, int32>>> ActiveObjectiveLookup;
	
	/** Rebuilds the objective lookup map. */
	void UpdateObjectiveLookup();
};