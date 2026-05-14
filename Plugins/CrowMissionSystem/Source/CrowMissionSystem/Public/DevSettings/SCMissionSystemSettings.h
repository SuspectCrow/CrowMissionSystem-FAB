// Copyright (c) 2025 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Engine/DeveloperSettings.h"


#include "SCMissionSystemSettings.generated.h"


/**
 * Developer settings for the SC Mission System.
 * Configurable via Project Settings -> Game -> Mission System Settings.
 */
UCLASS(Config=Game, DefaultConfig, meta=(DisplayName="Crow Systems"))
class CROWMISSIONSYSTEM_API USCMissionSystemSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	USCMissionSystemSettings();

	/** Default gameplay tag category assigned to new missions. */
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category="SC|Mission|Settings", meta=(Categories="SC.Mission.Category"))
	FGameplayTag DefaultMissionCategory;

	/** If true, missions can be cancelled by the player by default. */
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category="SC|Mission|Settings")
	bool bAllowMissionCancellation;

	/** If true, sequential missions will be automatically accepted upon completion of the previous one. */
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category="SC|Mission|Settings")
	bool bAutoAcceptSequentialQuests;

	/** Default rarity value assigned to new missions. */
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category="SC|Mission|Settings")
	int32 DefaultMissionRarity;
	
	/** In mission assignment, Mission Status is marked as 'Active' by default. */
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category="SC|Mission|Settings")
	bool MarkAsNewMissionActive;
	
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category="SC|Mission|Settings")
	bool StartDirectorWhenMissionAdded;
};
