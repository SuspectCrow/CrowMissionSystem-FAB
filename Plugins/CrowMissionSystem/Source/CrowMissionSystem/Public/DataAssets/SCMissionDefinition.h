//  Copyright (c) 2025 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Engine/DataAsset.h"

#if WITH_EDITOR
#include "Misc/DataValidation.h"
#endif

#include "SCMissionDefinition.generated.h"


class USCMissionReward;
class ASCMissionDirector;
class ASCMissionAssignableActor;

/**
 * Defines a single objective within a mission.
 */
USTRUCT(BlueprintType, DisplayName="SC Objective De")
struct CROWMISSIONSYSTEM_API FSCObjectiveDefinition
{
	GENERATED_BODY()

public:
	/** Unique tag identifying this objective. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="SC|Mission|Objective")
	FGameplayTag ObjectiveTag;
	
	/** Text displayed when the objective is introduced to the player. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="SC|Mission|Objective")
	FText IntroductionText;
	
	/** The value required to complete this objective (e.g., number of enemies to defeat). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="SC|Mission|Objective")
	int32 RequiredValue = 1;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="SC|Mission|Objective")
	FGameplayTagContainer RelevantLocations;
	
	/** If true, this objective never formally completes and stays active until the mission ends. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="SC|Mission|Objective")
	bool bIsInfinite;
};

/**
 * Primary data asset defining a mission's static data, including its objectives, rewards, and behavior.
 */
UCLASS(BlueprintType, Category="SC|Mission|Core")
class CROWMISSIONSYSTEM_API USCMissionDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()
public:
	USCMissionDefinition();
	
#if WITH_EDITOR
	virtual EDataValidationResult IsDataValid(class FDataValidationContext& Context) const override;
#endif
	
	/** Unique identifier for this mission. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="SC|Mission|Core", meta=(AssetRegistrySearchable))
	FGameplayTag MissionID;
	
	/** The title of the mission displayed in the UI. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="SC|Mission|Core")
	FText MissionTitle;
	
	/** Detailed description of the mission's goals and background. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="SC|Mission|Core")
	FText Description;
	
	/** Classes of actors that can be assigned tasks or objectives for this mission. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="SC|Mission|Core")
	TArray<TSubclassOf<AActor>> AssignableActorClasses;
	
	/** The director class responsible for managing this mission's runtime logic. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="SC|Mission|Core")
	TSubclassOf<ASCMissionDirector> MissionDirectorClass;
	
	/** The rarity of the mission, which can be used for loot or spawn probability. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="SC|Mission|Core", meta=(AssetRegistrySearchable))
	int32 MissionRarity;
	
	/** The category tag for grouping missions (e.g., Main, Side, Event). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="SC|Mission|Core")
	FGameplayTag Category;
	
	/** The minimum level recommended for the player to attempt this mission. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="SC|Mission|Core")
	int32 MinRecommendedLevel;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="SC|Mission|Core")
	bool bPinnedByDefault;
	
	/** If true, objectives in this mission must be completed in the order they are listed. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="SC|Mission|Core")
	bool bIsSequential;
	
	/** If true, the player is allowed to cancel this mission after starting it. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="SC|Mission|Core")
	bool bIsCancellable;
	
	/** If true, this mission will not appear in the active mission log. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="SC|Mission|Core")
	bool bIsHidden;
	
	/** If true, the mission will fail automatically if the player (instigator) dies. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="SC|Mission|Core")
	bool bFailOnInstigatorDeath;
	
	/** Rewards granted to the player upon successful completion of the mission. */
	UPROPERTY(EditDefaultsOnly, Instanced, BlueprintReadOnly, Category="SC|Mission|Rewards")
	TArray<TObjectPtr<USCMissionReward>> Rewards;
	
	/** List of missions that will be automatically added or unlocked after this one is completed. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="SC|Mission|Core")
	TArray<TObjectPtr<USCMissionDefinition>> QuestsToAddAfterComplete; 
	
	/** The list of objectives that must be completed to finish the mission. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="SC|Mission|Objective", meta=(BaseStruct="/Script/CrowMissionSystem.SC", ExcludeBaseStruct))
	TArray<FSCObjectiveDefinition> Objectives;
};
