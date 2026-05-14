// Copyright (c) 2025 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Info.h"
#include "SCMissionDirector.generated.h"

struct FSCMissionInstance;
class USCMissionDefinition;
class USCMissionsComponent;

UCLASS(Blueprintable, BlueprintType, Category="SC|Mission|Director")
class CROWMISSIONSYSTEM_API ASCMissionDirector : public AInfo
{
	GENERATED_BODY()

public:
	ASCMissionDirector();
	
	/**
	 * @param InMissionsComponent 
	 * @param InMissionIndex 
	 */
	UFUNCTION(BlueprintCallable, Category="SC|Mission|Director")
	void InitializeDirector(USCMissionsComponent* InMissionsComponent, int32 InMissionIndex);
	
	/**
	 * @return FSCMissionInstance
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="SC|Mission|Director")
	FSCMissionInstance GetMissionInstance() const;

	/**
	 * @return const USCMissionDefinition*
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="SC|Mission|Director")
	const USCMissionDefinition* GetMissionDefinition() const { return MissionDefinition.Get(); }

	/**
	 * @param ActorToTrack 
	 */
	UFUNCTION(BlueprintCallable, Category="SC|Mission|Director|Cleanup")
	void RegisterActorForCleanup(AActor* ActorToTrack);

	UFUNCTION(BlueprintCallable, Category="SC|Mission|Director|Cleanup")
	void CleanupTrackedActors();
	
protected:
	virtual void BeginPlay() override;

	UPROPERTY(BlueprintReadOnly, Category="SC|Mission|Director")
	TObjectPtr<const USCMissionDefinition> MissionDefinition;
	
	UPROPERTY(BlueprintReadOnly, Category="SC|Mission|Director")
	int32 MissionIndex;

	UPROPERTY(BlueprintReadOnly, Category="SC|Mission|Director")
	TObjectPtr<USCMissionsComponent> OwningMissionComponent;
	
	UPROPERTY(Transient)
	TArray<TObjectPtr<AActor>> TrackedActors;
	
	UFUNCTION(BlueprintImplementableEvent, Category="SC|Mission|Director", meta=(DisplayName="On Director Initialized"))
	void OnDirectorInitialized();
};