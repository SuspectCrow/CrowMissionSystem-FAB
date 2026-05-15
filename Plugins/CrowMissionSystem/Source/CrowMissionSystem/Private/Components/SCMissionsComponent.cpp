// Copyright (c) 2025 SuspectCrow. All rights reserved.

#include "Components/SCMissionsComponent.h"

#include "EngineUtils.h"
#include "Actors/SCMissionDirector.h"
#include "DataAssets/SCMissionDefinition.h"
#include "DevSettings/SCMissionSystemSettings.h"
#include "Net/UnrealNetwork.h"
#include "Other/SCMissionReward.h"
#include "Structs/SCMissionInstance.h"

USCMissionsComponent::USCMissionsComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
}

void USCMissionsComponent::BeginPlay()
{
	Super::BeginPlay();
}

void USCMissionsComponent::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME_CONDITION(USCMissionsComponent, MissionInstances, COND_OwnerOnly);
}

int32 USCMissionsComponent::AddMission(const USCMissionDefinition* NewMission)
{
	if (!GetOwner()->HasAuthority())
	{
		Server_AddMission(NewMission);
		return INDEX_NONE;
	}
	
	if (!NewMission) return INDEX_NONE;
	
	FSCMissionInstance& Instance = MissionInstances.AddDefaulted_GetRef();
	Instance.Definition = NewMission;
	Instance.Status = ESCMissionStatus::NotStarted;

	const USCMissionSystemSettings* Settings = GetDefault<USCMissionSystemSettings>();
	
	if (Settings && Settings->MarkAsNewMissionActive)
	{
		Instance.Status = ESCMissionStatus::Active;
	}
	
	Instance.ObjectiveProgresses.Reserve(NewMission->Objectives.Num());
	Instance.Instigator = GetOwner();

	Instance.bIsPinned = NewMission->bPinnedByDefault;
	
	for (const FSCObjectiveDefinition& Objective : NewMission->Objectives)
	{
		FSCObjectiveProgress& Progress = Instance.ObjectiveProgresses.AddDefaulted_GetRef();
		Progress.ObjectiveTag = Objective.ObjectiveTag;
	}
	
	int NewMissionIndex = MissionInstances.Num() - 1;
	
	UpdateObjectiveLookup();
	
	OnMissionAdded.Broadcast(NewMissionIndex);
	BroadcastActiveLocations();
	
	if (Settings && Settings->StartDirectorWhenMissionAdded)
	{
		StartMissionDirector(NewMissionIndex, NewMission);
	}
	
	return NewMissionIndex;
}

void USCMissionsComponent::Server_AddMission_Implementation(const USCMissionDefinition* NewMission)
{
	AddMission(NewMission);
}

void USCMissionsComponent::ActivateMission(int32 MissionIndex)
{
	if (!GetOwner()->HasAuthority())
	{
		return;
	}

	if (!MissionInstances.IsValidIndex(MissionIndex))
	{
		return;
	}

	FSCMissionInstance& MissionToActivate = MissionInstances[MissionIndex];

	if (MissionToActivate.Status != ESCMissionStatus::NotStarted)
	{
		return;
	}

	MissionToActivate.Status = ESCMissionStatus::Active;
	
	
	OnMissionUpdated.Broadcast(MissionIndex);
	OnMissionInstancesUpdated.Broadcast();
	
	BroadcastActiveLocations();

	StartMissionDirector(MissionIndex, MissionToActivate.Definition);
}

bool USCMissionsComponent::CancelMission(int32 MissionIndex)
{
	if (!GetOwner()->HasAuthority()) return false;
	if (!IsMissionValid(MissionIndex)) return false;

	FSCMissionInstance& Instance = MissionInstances[MissionIndex];
    
	if (Instance.Definition && Instance.Definition->bIsCancellable)
	{
		Instance.Status = ESCMissionStatus::Cancelled;
		UpdateObjectiveLookup();
		
		
		OnMissionCancelled.Broadcast(MissionIndex);
		OnMissionInstancesUpdated.Broadcast();
		
		BroadcastActiveLocations();
		
		return true;
	}

	return false;
}

void USCMissionsComponent::ToggleMissionPin(int32 MissionIndex)
{
	if (!GetOwner()->HasAuthority())
	{
		Server_ToggleMissionPin(MissionIndex);
		return;
	}

	if (IsMissionValid(MissionIndex))
	{
		bool bNewIsPinnedValue = !MissionInstances[MissionIndex].bIsPinned;
		MissionInstances[MissionIndex].bIsPinned = bNewIsPinnedValue;
		
		OnMissionUpdated.Broadcast(MissionIndex);
		OnMissionInstancesUpdated.Broadcast();
		
		BroadcastActiveLocations();
	}
}

void USCMissionsComponent::Server_ToggleMissionPin_Implementation(int32 MissionIndex)
{
	ToggleMissionPin(MissionIndex);
}

void USCMissionsComponent::ReportObjectiveUpdate(FGameplayTag ObjectiveTag, int32 Value)
{
	if (!GetOwner()->HasAuthority()) return;
	
	if (!ObjectiveTag.IsValid() || Value <= 0 || MissionInstances.IsEmpty()) return;
	
	TArray<TPair<int32, int32>>* FoundHandles = ActiveObjectiveLookup.Find(ObjectiveTag);
	
	if (!FoundHandles) return;

	TSet<int32> UpdatedMissions;
	bool bNeedsLookupUpdate = false;
	
	for (const TPair<int32, int32>& Handle : *FoundHandles)
	{
		int32 MissionIndex = Handle.Key;
		int32 ObjectiveIndex = Handle.Value;

		if (!MissionInstances.IsValidIndex(MissionIndex)) continue;

		FSCMissionInstance& MissionInstance = MissionInstances[MissionIndex];
		if (!MissionInstance.Definition || 
			MissionInstance.Status == ESCMissionStatus::Completed ||
			MissionInstance.Status == ESCMissionStatus::Cancelled ||
			MissionInstance.Status == ESCMissionStatus::NotStarted) continue;

		if (!MissionInstance.ObjectiveProgresses.IsValidIndex(ObjectiveIndex) || !MissionInstance.Definition->Objectives.IsValidIndex(ObjectiveIndex))
		{
			continue;
		}
		
		FSCObjectiveProgress& Objective = MissionInstance.ObjectiveProgresses[ObjectiveIndex]; 
		
		if (MissionInstance.Definition->bIsSequential && ObjectiveIndex != MissionInstance.CurrentSequenceIndex)
			continue;
		
		const FSCObjectiveDefinition& ObjectiveDef = MissionInstance.Definition->Objectives[ObjectiveIndex];

		bool bIsAlreadyMet = Objective.CurrentValue >= ObjectiveDef.RequiredValue || Objective.bCompleted;
		if (bIsAlreadyMet && !ObjectiveDef.bIsInfinite)
		{
			continue;
		}

		Objective.CurrentValue += Value;
		UpdatedMissions.Add(MissionIndex);
		
		OnObjectiveUpdated.Broadcast(ObjectiveTag, FSCObjectiveHandle(MissionIndex, ObjectiveIndex));
		
		BroadcastActiveLocations();
		
		if (Objective.CurrentValue >= ObjectiveDef.RequiredValue && !Objective.bCompleted)
		{
			Objective.bCompleted = true;
			bNeedsLookupUpdate = true;
			
			if (MissionInstance.Definition->bIsSequential && MissionInstance.CurrentSequenceIndex == ObjectiveIndex)
			{
				if (MissionInstance.CurrentSequenceIndex < MissionInstance.ObjectiveProgresses.Num() - 1)
				{
					MissionInstance.CurrentSequenceIndex++;
				}
			}
		}
	}
	
	for (int32 UpdatedMissionIndex : UpdatedMissions)
	{
		
		OnMissionUpdated.Broadcast(UpdatedMissionIndex);
		
		BroadcastActiveLocations();

		FSCMissionInstance& MissionInstance = MissionInstances[UpdatedMissionIndex];
		if (MissionInstance.AllObjectivesCompleted())
		{
			MissionInstance.CurrentSequenceIndex = MissionInstance.ObjectiveProgresses.Num();
			MissionInstance.Status = ESCMissionStatus::Completed;
			
			for (const USCMissionReward* Reward : MissionInstance.Definition->Rewards)
			{
				if (Reward)
				{
					Reward->GiveReward(MissionInstance.Instigator);
				}
			}
			
			for (const USCMissionDefinition* NextQuest : MissionInstance.Definition->QuestsToAddAfterComplete)
			{
				if (NextQuest)
				{
					const USCMissionSystemSettings* Settings = GetDefault<USCMissionSystemSettings>();
					if (Settings && Settings->bAutoAcceptSequentialQuests)
					{
						 int32 NewIndex = AddMission(NextQuest);
						if (MissionInstances.IsValidIndex(NewIndex))
						{
							MissionInstances[NewIndex].Status = ESCMissionStatus::Active;
							
							OnMissionUpdated.Broadcast(NewIndex);
							
							BroadcastActiveLocations();
						}
					}
				}
			}
			OnMissionCompleted.Broadcast(UpdatedMissionIndex);
			
			BroadcastActiveLocations();
		}
	}
	
	if (bNeedsLookupUpdate)
	{
		UpdateObjectiveLookup();
	}
}

bool USCMissionsComponent::HasMission(const USCMissionDefinition* MissionDefinition)
{
	if (!MissionDefinition || MissionInstances.IsEmpty()) return false;

	for (int32 i = 0; i < MissionInstances.Num(); ++i)
	{
		if (MissionInstances[i].IsValid() && MissionInstances[i].Definition == MissionDefinition)
		{
			return true;
		}
	}

	return false;
}

int32 USCMissionsComponent::FindMissionIndexByDefinition(const USCMissionDefinition* MissionDefinition) const
{
	if (!MissionDefinition || MissionInstances.IsEmpty()) return INDEX_NONE;

	for (int32 i = 0; i < MissionInstances.Num(); ++i)
	{
		if (MissionInstances[i].IsValid() && MissionInstances[i].Definition == MissionDefinition)
		{
			return i;
		}
	}

	return INDEX_NONE;
}

FSCMissionInstance USCMissionsComponent::GetMissionInstance(const int32& MissionIndex)
{
	FSCMissionInstance MissionInstance = FSCMissionInstance();
	if (MissionIndex == INDEX_NONE || MissionInstances.IsEmpty() || !MissionInstances.IsValidIndex(MissionIndex)) return MissionInstance;
	return MissionInstances[MissionIndex];
}

TArray<FSCMissionInstance> USCMissionsComponent::GetActiveMissions() const
{
	TArray<FSCMissionInstance> ActiveMissions;

	for (const FSCMissionInstance& MissionInstance : MissionInstances)
	{
		if (MissionInstance.IsValid() && MissionInstance.Status == ESCMissionStatus::Active)
		{
			ActiveMissions.Add(MissionInstance);
		}
	}

	return ActiveMissions;
}

void USCMissionsComponent::OnRep_MissionInstances()
{
	UpdateObjectiveLookup();

	const int32 OldNum = MissionInstances_Previous.Num();
	const int32 NewNum = MissionInstances.Num();
	
	for (int32 i = OldNum; i < NewNum; ++i)
	{
		OnMissionAdded.Broadcast(i);
	}
	
	const int32 SharedNum = FMath::Min(OldNum, NewNum);
	for (int32 i = 0; i < SharedNum; ++i)
	{
		const FSCMissionInstance& Old = MissionInstances_Previous[i];
		const FSCMissionInstance& New = MissionInstances[i];
		
		if (Old.Status != New.Status)
		{
			if (New.Status == ESCMissionStatus::Completed)
			{
				OnMissionCompleted.Broadcast(i);
			}
			else if (New.Status == ESCMissionStatus::Cancelled)
			{
				OnMissionCancelled.Broadcast(i);
			}
			else
			{
				OnMissionUpdated.Broadcast(i);
			}
		}
		else if (Old.bIsPinned != New.bIsPinned || Old.CurrentSequenceIndex != New.CurrentSequenceIndex)
		{
			OnMissionUpdated.Broadcast(i);
		}
		
		const int32 ObjNum = FMath::Min(Old.ObjectiveProgresses.Num(), New.ObjectiveProgresses.Num());
		for (int32 j = 0; j < ObjNum; ++j)
		{
			const FSCObjectiveProgress& OldObj = Old.ObjectiveProgresses[j];
			const FSCObjectiveProgress& NewObj = New.ObjectiveProgresses[j];

			if (OldObj.CurrentValue != NewObj.CurrentValue || OldObj.bCompleted != NewObj.bCompleted)
			{
				OnObjectiveUpdated.Broadcast(NewObj.ObjectiveTag, FSCObjectiveHandle(i, j));
			}
		}
	}
	
	MissionInstances_Previous = MissionInstances;
	BroadcastActiveLocations();
	
	OnMissionInstancesUpdated.Broadcast();
}

void USCMissionsComponent::UpdateObjectiveLookup()
{
	ActiveObjectiveLookup.Empty();
	
	for (int32 M_Idx = 0; M_Idx < MissionInstances.Num(); ++M_Idx)
	{
		const FSCMissionInstance& Instance = MissionInstances[M_Idx];
		
		if (Instance.Status == ESCMissionStatus::Completed || 
			Instance.Status == ESCMissionStatus::Cancelled ||
			Instance.Status == ESCMissionStatus::NotStarted || 
			!Instance.Definition) continue;

		for (int32 O_Idx = 0; O_Idx < Instance.ObjectiveProgresses.Num(); ++O_Idx)
		{
			const FSCObjectiveProgress& Progress = Instance.ObjectiveProgresses[O_Idx];
			
			const FSCObjectiveDefinition& ObjectiveDef = Instance.Definition->Objectives[O_Idx];

			if (Progress.bCompleted && !ObjectiveDef.bIsInfinite) continue;

			FGameplayTag Tag = Progress.ObjectiveTag;
			
			ActiveObjectiveLookup.FindOrAdd(Tag).Add(TPair<int32, int32>(M_Idx, O_Idx));
		}
	}
}

bool USCMissionsComponent::IsMissionValid(int32 MissionIndex) const
{
	if (!MissionInstances.IsValidIndex(MissionIndex)) return false;
	
	return MissionInstances[MissionIndex].IsValid();
}

bool USCMissionsComponent::AreAllObjectivesCompleted(int32 MissionIndex) const
{
	if (!IsMissionValid(MissionIndex)) return false;

	return MissionInstances[MissionIndex].AllObjectivesCompleted();
}

int32 USCMissionsComponent::FindObjectiveIndexByTag(int32 MissionIndex, FGameplayTag ObjectiveTag) const
{
	if (!IsMissionValid(MissionIndex)) return INDEX_NONE;

	const FSCMissionInstance& Instance = MissionInstances[MissionIndex];
	
	for (int32 i = 0; i < Instance.ObjectiveProgresses.Num(); ++i)
	{
		if (Instance.ObjectiveProgresses[i].ObjectiveTag == ObjectiveTag)
		{
			return i;
		}
	}

	return INDEX_NONE;
}

bool USCMissionsComponent::GetObjectiveProgress(const FSCObjectiveHandle& Handle, FSCObjectiveProgress& OutObjectiveProgress) const
{
	if (!Handle.IsValid() || !IsMissionValid(Handle.MissionIndex)) return false;

	const FSCMissionInstance& Instance = MissionInstances[Handle.MissionIndex];
	
	if (Instance.ObjectiveProgresses.IsValidIndex(Handle.ObjectiveIndex))
	{
		OutObjectiveProgress = Instance.ObjectiveProgresses[Handle.ObjectiveIndex];
		return true;
	}

	return false;
}

bool USCMissionsComponent::GetObjectiveDefinition(const FSCObjectiveHandle& Handle, FSCObjectiveDefinition& OutObjectiveDefinition) const
{
	if (!Handle.IsValid() || !IsMissionValid(Handle.MissionIndex)) return false;

	const FSCMissionInstance& Instance = MissionInstances[Handle.MissionIndex];

	if (Instance.Definition->Objectives.IsValidIndex(Handle.ObjectiveIndex))
	{
		OutObjectiveDefinition = Instance.Definition->Objectives[Handle.ObjectiveIndex];
		return true;
	}

	return false;
}

TArray<FSCMissionInstance> USCMissionsComponent::GetMissionSaveData() const
{
	return MissionInstances;
}

void USCMissionsComponent::LoadMissionSaveData(const TArray<FSCMissionInstance>& SavedData)
{
	if (!GetOwner()->HasAuthority()) return;

	MissionInstances = SavedData;
	
	for (FSCMissionInstance& Instance : MissionInstances)
	{
		Instance.Instigator = GetOwner();
	}
	
	UpdateObjectiveLookup();
	
	OnMissionUpdated.Broadcast(INDEX_NONE);
	OnMissionInstancesUpdated.Broadcast();
}

bool USCMissionsComponent::IsMissionStatusEqual(int32 MissionIndex, ESCMissionStatus StatusToCheck) const
{
	if (!IsMissionValid(MissionIndex)) 
	{
		return false;
	}
	
	return MissionInstances[MissionIndex].Status == StatusToCheck;
}

void USCMissionsComponent::BroadcastActiveLocations()
{
	FGameplayTagContainer AllActiveLocations;

	for (const FSCMissionInstance& Mission : MissionInstances)
	{
		if (Mission.Status == ESCMissionStatus::Active && Mission.Definition)
		{
			for (int32 i = 0; i < Mission.Definition->Objectives.Num(); ++i)
			{
				if (!Mission.ObjectiveProgresses.IsValidIndex(i)) continue;

				const FSCObjectiveProgress& Progress = Mission.ObjectiveProgresses[i];
				const FSCObjectiveDefinition& ObjDef = Mission.Definition->Objectives[i];
				
				if (Progress.bCompleted && !ObjDef.bIsInfinite)
				{
					continue;
				}
				
				if (Mission.Definition->bIsSequential && i != Mission.CurrentSequenceIndex)
				{
					continue;
				}
				
				AllActiveLocations.AppendTags(ObjDef.RelevantLocations);
			}
		}
	}

	OnRelevantLocationsUpdated.Broadcast(AllActiveLocations);
}

void USCMissionsComponent::StartMissionDirector(int32 MissionIndex, const USCMissionDefinition* MissionDef)
{
	if (!GetOwner()->HasAuthority() || !MissionDef)
	{
		return;
	}
	
	if (!MissionDef->MissionDirectorClass) return;

	ASCMissionDirector* FoundDirector = nullptr;
	
	for (TActorIterator<ASCMissionDirector> It(GetWorld()); It; ++It)
	{
		ASCMissionDirector* ExistingDirector = *It;
		if (ExistingDirector->IsA(MissionDef->MissionDirectorClass)) 
		{
			FoundDirector = ExistingDirector;
			break;
		}
	}
	
	if (!FoundDirector)
	{
		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		SpawnParams.Owner = GetOwner();

		FoundDirector = GetWorld()->SpawnActor<ASCMissionDirector>(MissionDef->MissionDirectorClass, FVector::ZeroVector, FRotator::ZeroRotator, SpawnParams);
	}
	
	if (FoundDirector)
	{
		FoundDirector->InitializeDirector(this, MissionIndex);
	}
}
