//  Copyright (c) 2025 SuspectCrow. All rights reserved.


#include "Actors/SCMissionDirector.h"

#include "Components/SCMissionsComponent.h"


ASCMissionDirector::ASCMissionDirector()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ASCMissionDirector::InitializeDirector(const int32& InMissionIndex)
{
	MissionIndex = InMissionIndex;
	if (GetMissionInstance().IsValid())
	{
		MissionDefinition = GetMissionInstance().Definition;
	}
	OnDirectorInitialized();
}

void ASCMissionDirector::BeginPlay()
{
	Super::BeginPlay();
	
}

FSCMissionInstance ASCMissionDirector::GetMissionInstance() const
{
	if (const AActor* DirectorOwner = GetOwner())
	{
		if (USCMissionsComponent* Component = DirectorOwner->FindComponentByClass<USCMissionsComponent>())
		{
			return Component->GetMissionInstance(MissionIndex);
		}
	}
	return FSCMissionInstance();
}
