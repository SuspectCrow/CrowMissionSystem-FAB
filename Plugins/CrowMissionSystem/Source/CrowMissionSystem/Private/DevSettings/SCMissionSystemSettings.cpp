// Copyright (c) 2025 SuspectCrow. All rights reserved.


#include "DevSettings/SCMissionSystemSettings.h"

USCMissionSystemSettings::USCMissionSystemSettings()
{
	CategoryName = TEXT("SC Mission System");
	
	bAllowMissionCancellation = true;
	bAutoAcceptSequentialQuests = true;
	DefaultMissionRarity = 10;
	MarkAsNewMissionActive = true;
	StartDirectorWhenMissionAdded = true;
}
