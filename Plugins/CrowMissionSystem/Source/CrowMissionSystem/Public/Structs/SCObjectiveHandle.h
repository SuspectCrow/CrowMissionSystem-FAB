//  Copyright (c) 2025 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"

#include "SCObjectiveHandle.generated.h"

/**
 * A lightweight handle used to reference a specific objective within a mission instance.
 */
USTRUCT(BlueprintType)
struct FSCObjectiveHandle
{
	GENERATED_BODY()
	
	FSCObjectiveHandle() : MissionIndex(INDEX_NONE), ObjectiveIndex(INDEX_NONE) {  };
	FSCObjectiveHandle(int32 InMissionIndex, int32 InObjectiveIndex) : MissionIndex(InMissionIndex), ObjectiveIndex(InObjectiveIndex) {  };
	 
	/** The index of the mission instance in the Missions Component. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="SC|Mission|Objective")
	int32 MissionIndex;
	
	/** The index of the objective within that specific mission instance. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="SC|Mission|Objective")
	int32 ObjectiveIndex;
	
	/** Returns true if this handle points to a valid mission and objective index. */
	bool IsValid() const
	{
		return MissionIndex != INDEX_NONE && ObjectiveIndex != INDEX_NONE;
	}

	bool operator==(const FSCObjectiveHandle& Other) const
	{
		return MissionIndex == Other.MissionIndex && ObjectiveIndex == Other.ObjectiveIndex;
	}
};
