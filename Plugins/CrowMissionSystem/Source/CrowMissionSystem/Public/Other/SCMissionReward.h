// Copyright (c) 2025 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"


#include "SCMissionReward.generated.h"

/**
 * Abstract base class for mission rewards. 
 * Inherit from this to create custom reward types (e.g., XP, Items, Currency).
 */
UCLASS(Abstract, Blueprintable, EditInlineNew, DefaultToInstanced, Category="SC|Mission|Rewards")
class CROWMISSIONSYSTEM_API USCMissionReward : public UObject
{
	GENERATED_BODY()

public:
	/**
	 * Logic for granting the reward to the player.
	 * @param Instigator The controller of the actor who completed the mission.
	 */
	UFUNCTION(BlueprintNativeEvent, Category="SC|Mission|Rewards")
	void GiveReward(AActor* Instigator) const;
	void GiveReward_Implementation(AActor* Instigator) const;
};
