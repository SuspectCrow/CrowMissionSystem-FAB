// Copyright (c) 2025 SuspectCrow. All rights reserved.

#include "FuncLibs/SCMissionSystemHelper.h"

#include "Actors/SCMissionDirector.h"
#include "Components/SCMissionsComponent.h"
#include "Kismet/GameplayStatics.h"

USCMissionsComponent* USCMissionSystemHelper::GetMissionsComponent(AActor* TargetActor)
{
	if (!TargetActor)
	{
		return nullptr;
	}

	return TargetActor->FindComponentByClass<USCMissionsComponent>();
}

// Compares two FSCObjectiveHandle structs for equality using their overloaded == operator.
bool USCMissionSystemHelper::EqualEqual_ObjectiveHandle(const FSCObjectiveHandle& A, const FSCObjectiveHandle& B)
{
	return A == B;
}

ASCMissionDirector* USCMissionSystemHelper::GetDirectorByActorTag(const UObject* WorldContextObject, const FName ActorTag)
{
	if (!WorldContextObject || ActorTag.IsNone())
	{
		return nullptr;
	}

	TArray<AActor*> FoundActors;
	UGameplayStatics::GetAllActorsOfClassWithTag(WorldContextObject, ASCMissionDirector::StaticClass(), ActorTag, FoundActors);

	if (FoundActors.Num() > 0)
	{
		return Cast<ASCMissionDirector>(FoundActors[0]);
	}

	return nullptr;
}
