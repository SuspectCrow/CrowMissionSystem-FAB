//  Copyright (c) 2025 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"


#include "SCMissionInterface.generated.h"

class ASCMissionDirector;
struct FGameplayTag;
class USCMissionDefinition;

/**
 * Interface for actors that can participate in missions or be assigned objectives.
 */
UINTERFACE(MinimalAPI, Blueprintable)
class USCMissionInterface : public UInterface
{
	GENERATED_BODY()
};

class CROWMISSIONSYSTEM_API ISCMissionInterface
{
	GENERATED_BODY()

public:
	/**
	 * Called to assign a mission objective to this actor.
	 * @param MissionDefinition The mission defining this objective.
	 * @param ObjectiveTag The specific objective tag being assigned.
	 * @param MissionDirectorRef A reference to the director managing the mission instance.
	 */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="SC|Mission|Interface")
	void AssignObjective(const USCMissionDefinition* MissionDefinition, const FGameplayTag ObjectiveTag, ASCMissionDirector* MissionDirectorRef);
	
	/** Called to remove or clear mission objectives from this actor. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="SC|Mission|Interface")
	void RevokeObjective();

	/** Returns true if this actor can currently accept a mission objective assignment. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="SC|Mission|Interface")
	bool CanAssignObjective();
};
