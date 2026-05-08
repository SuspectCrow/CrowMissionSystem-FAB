//  Copyright (c) 2025 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Info.h"


#include "SCMissionDirector.generated.h"

struct FSCMissionInstance;
class USCMissionDefinition;

/**
 * Actor responsible for managing the runtime logic and world interactions for a specific mission instance.
 * Typically spawned when a mission becomes active.
 */
UCLASS(Blueprintable, BlueprintType, Category="SC|Mission|Director")
class CROWMISSIONSYSTEM_API ASCMissionDirector : public AInfo
{
	GENERATED_BODY()

public:
	ASCMissionDirector();
	
	/** 
	 * Initializes the director with the mission it's managing.
	 * @param InMissionIndex The index of the mission within the Missions Component.
	 */
	UFUNCTION(BlueprintCallable, Category="SC|Mission|Director")
	void InitializeDirector(const int32& InMissionIndex);
	
protected:
	virtual void BeginPlay() override;

	/** Reference to the static definition of the mission being managed. */
	UPROPERTY(BlueprintReadOnly, Category="SC|Mission|Director")
	TObjectPtr<const USCMissionDefinition> MissionDefinition;
	
	/** Index of the mission instance within the managing component. */
	UPROPERTY(BlueprintReadOnly, Category="SC|Mission|Director")
	int32 MissionIndex;
	
	/** Event triggered after the director is initialized with mission data. */
	UFUNCTION(BlueprintImplementableEvent, Category="SC|Mission|Director", meta=(DisplayName="On Director Initialized"))
	void OnDirectorInitialized();

public:
	/** Returns the runtime instance data of the mission being managed by this director. */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="SC|Mission|Director")
	FSCMissionInstance GetMissionInstance() const;

	/**
	 * Retrieves the static mission definition being managed by the director.
	 * The returned mission definition contains configuration and metadata for the specific mission instance.
	 * This method does not modify state and can be called in both Blueprint and C++ contexts.
	 * @return A pointer to the constant USCMissionDefinition representing the mission's static definition.
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="SC|Mission|Director")
	const USCMissionDefinition* GetMissionDefinition() const { return MissionDefinition.Get(); }
};
