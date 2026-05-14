// Copyright (c) 2025 SuspectCrow. All rights reserved.

#include "Actors/SCMissionDirector.h"
#include "Components/SCMissionsComponent.h"

ASCMissionDirector::ASCMissionDirector()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ASCMissionDirector::BeginPlay()
{
	Super::BeginPlay();
}

void ASCMissionDirector::InitializeDirector(USCMissionsComponent* InMissionsComponent, int32 InMissionIndex)
{
	if (!InMissionsComponent)
	{
		return;
	}

	OwningMissionComponent = InMissionsComponent;
	MissionIndex = InMissionIndex;

	if (GetMissionInstance().IsValid())
	{
		MissionDefinition = GetMissionInstance().Definition;
	}
	
	OnDirectorInitialized();
}

FSCMissionInstance ASCMissionDirector::GetMissionInstance() const
{
	if (OwningMissionComponent)
	{
		return OwningMissionComponent->GetMissionInstance(MissionIndex);
	}
	
	return FSCMissionInstance();
}

void ASCMissionDirector::RegisterActorForCleanup(AActor* ActorToTrack)
{
	if (ActorToTrack && !ActorToTrack->IsPendingKillPending())
	{
		TrackedActors.AddUnique(ActorToTrack);
	}
}

void ASCMissionDirector::CleanupTrackedActors()
{
	for (AActor* Actor : TrackedActors)
	{
		if (Actor && !Actor->IsPendingKillPending())
		{
			Actor->Destroy();
		}
	}
	TrackedActors.Empty();
}