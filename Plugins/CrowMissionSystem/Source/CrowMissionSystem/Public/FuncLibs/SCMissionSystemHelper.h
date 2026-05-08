// Copyright (c) 2025 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Structs/SCObjectiveHandle.h"

#include "SCMissionSystemHelper.generated.h"

class USCMissionsComponent;
class USCMissionDefinition;
class ASCMissionDirector;
/**
 * A library of utility functions for the Crow Mission System.
 * Provides helper nodes for Blueprints to manipulate and evaluate mission-related data types.
 */
UCLASS()
class CROWMISSIONSYSTEM_API USCMissionSystemHelper : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
public:
	/**
	 * Retrieves the Missions Component associated with the specified actor, if available.
	 *
	 * @param TargetActor The actor from which to retrieve the Missions Component.
	 * @return A pointer to the USCMissionsComponent associated with the actor, or nullptr if no component is found.
	 */
	UFUNCTION(BlueprintPure, Category = "SC|Mission")
	static USCMissionsComponent* GetMissionsComponent(AActor* TargetActor);
	
	/** 
	 * Checks if two Objective Handles point to the exact same mission and objective index.
	 * 
	 * @param A The first objective handle to compare.
	 * @param B The second objective handle to compare.
	 * @return True if both handles are equal (same MissionIndex and ObjectiveIndex).
	 */
	UFUNCTION(BlueprintPure, meta=(DisplayName="Equal (SC Objective Handle)", CompactNodeTitle="==", BlueprintThreadSafe), Category="SC|Mission")
	static bool EqualEqual_ObjectiveHandle( const FSCObjectiveHandle& A, const FSCObjectiveHandle& B );


	/**
	 * Retrieves the mission director associated with an actor identified by a specific tag.
	 *
	 * @param WorldContextObject The context object for accessing world information, typically provided by the calling blueprint.
	 * @param ActorTag The tag used to identify the actor whose mission director is to be retrieved.
	 * @return A pointer to the mission director associated with the specified actor tag, or nullptr if no matching director is found.
	 */
	UFUNCTION(BlueprintPure, Category = "SC|Mission", meta = (WorldContext, DefaultToSelf = "WorldContextObject"))
	static ASCMissionDirector* GetDirectorByActorTag(const UObject* WorldContextObject, const FName ActorTag);
};