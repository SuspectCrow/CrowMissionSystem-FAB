//  Copyright (c) 2025 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "DataAssets/SCMissionDefinition.h"

#include "SCMissionInstance.generated.h"

class USCMissionDefinition;

/**
 * Possible states for a mission instance.
 */
UENUM(BlueprintType)
enum class ESCMissionStatus : uint8
{
	/** Mission is defined but not yet active for the player. */
	NotStarted,
	/** Mission is currently being tracked and objectives are active. */
	Active,
	/** Mission has been successfully finished. */
	Completed,
	/** Mission was failed due to certain conditions. */
	Failed,
	Cancelled
};

/**
 * Represents the runtime progress of a specific mission objective.
 */
USTRUCT(BlueprintType, DisplayName="SC Objective Progress")
struct CROWMISSIONSYSTEM_API FSCObjectiveProgress
{
	GENERATED_BODY()
	
	/** Tag identifying the objective being tracked. */
	UPROPERTY(BlueprintReadOnly, VisibleInstanceOnly, Category="SC|Mission|Objective", SaveGame)
	FGameplayTag ObjectiveTag;
	
	/** Current progress value (e.g., number of items collected). */
	UPROPERTY(BlueprintReadWrite, VisibleInstanceOnly, Category="SC|Mission|Objective", SaveGame)
	int32 CurrentValue = 0;
	
	/** Whether this specific objective is finished. */
	UPROPERTY(BlueprintReadOnly, VisibleInstanceOnly, Category="SC|Mission|Objective", SaveGame)
	bool bCompleted = false;
};

/**
 * Container for the runtime state of a mission, including its progress and owner.
 */
USTRUCT(BlueprintType)
struct CROWMISSIONSYSTEM_API FSCMissionInstance
{
	GENERATED_BODY()

public:
	FSCMissionInstance() : bIsPinned(false) {  };
	
	/** Static data for this mission. */
	UPROPERTY(BlueprintReadOnly, VisibleInstanceOnly, Category="SC|Mission|Instance", SaveGame)
	TObjectPtr<const USCMissionDefinition> Definition = nullptr;

	/** Current lifecycle status of the mission. */
	UPROPERTY(BlueprintReadOnly, VisibleInstanceOnly, Category="SC|Mission|Instance", SaveGame)
	ESCMissionStatus Status = ESCMissionStatus::NotStarted;
	
	/** Controller responsible for this mission instance. */
	UPROPERTY(BlueprintReadOnly, Category="SC|Mission|Instance", Transient)
	TObjectPtr<AActor> Instigator = nullptr;
	
	/** Whether the mission is highlighted or pinned in the HUD. */
	UPROPERTY(BlueprintReadOnly, VisibleInstanceOnly, Category="SC|Mission|Instance", SaveGame)
	bool bIsPinned;
	
	/** The current objective index for sequential missions. */
	UPROPERTY(BlueprintReadOnly, VisibleInstanceOnly, Category="SC|Mission|Instance", SaveGame)
	int32 CurrentSequenceIndex = 0;

	/** Progress tracking for all mission objectives. */
	UPROPERTY(BlueprintReadOnly, VisibleInstanceOnly, Category="SC|Mission|Instance", SaveGame)
	TArray<FSCObjectiveProgress> ObjectiveProgresses;

	/** Returns true if this instance has a valid mission definition. */
	bool IsValid() const { return Definition != nullptr; }
	
	/** Checks if all objectives in this mission have been completed. */
	bool AllObjectivesCompleted() const
	{	
		return ObjectiveProgresses.Num() > 0 &&
			   ObjectiveProgresses.FindByPredicate(
				   [](const FSCObjectiveProgress& P){ return !P.bCompleted; }
			   ) == nullptr;
	}
	
	/** Finds the progress index for a given objective tag. */
	int32 FindObjectiveWithTag(FGameplayTag ObjectiveTag) const
	{
		for (int32 i = 0; i < ObjectiveProgresses.Num(); ++i)
		{
			if (ObjectiveProgresses[i].ObjectiveTag == ObjectiveTag)
			{
				return i;
			}
		}
		return INDEX_NONE;
	}
};
