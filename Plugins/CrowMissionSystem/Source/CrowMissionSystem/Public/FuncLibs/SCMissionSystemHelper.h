// Copyright (c) 2025 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Structs/SCObjectiveHandle.h"

#include "SCMissionSystemHelper.generated.h"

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
	 * Checks if two Objective Handles point to the exact same mission and objective index.
	 * 
	 * @param A The first objective handle to compare.
	 * @param B The second objective handle to compare.
	 * @return True if both handles are equal (same MissionIndex and ObjectiveIndex).
	 */
	UFUNCTION(BlueprintPure, meta=(DisplayName="Equal (SC Objective Handle)", CompactNodeTitle="==", BlueprintThreadSafe), Category="SC|Mission")
	static bool EqualEqual_ObjectiveHandle( const FSCObjectiveHandle& A, const FSCObjectiveHandle& B );
};