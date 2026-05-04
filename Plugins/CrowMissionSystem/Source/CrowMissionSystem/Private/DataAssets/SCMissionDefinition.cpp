#include "DataAssets/SCMissionDefinition.h"

#include "DevSettings/SCMissionSystemSettings.h"

USCMissionDefinition::USCMissionDefinition()
{
	bIsSequential = true;
	bIsCancellable = true;
	
	const USCMissionSystemSettings* Settings = GetDefault<USCMissionSystemSettings>();
	if (Settings)
	{
		if (Settings->DefaultMissionCategory.IsValid())
		{
			Category = Settings->DefaultMissionCategory;
		}

		bIsCancellable = Settings->bAllowMissionCancellation;
		MissionRarity = Settings->DefaultMissionRarity;
	}
}

#if WITH_EDITOR
EDataValidationResult USCMissionDefinition::IsDataValid(FDataValidationContext& Context) const
{
	// Call the parent class validation first
	EDataValidationResult Result = Super::IsDataValid(Context);

	// 1. Check if the Mission ID is valid
	if (!MissionID.IsValid())
	{
		Context.AddError(FText::FromString(TEXT("MissionID must be a valid Gameplay Tag!")));
		Result = EDataValidationResult::Invalid;
	}

	// 2. Ensure the mission has at least one objective
	if (Objectives.IsEmpty())
	{
		Context.AddError(FText::FromString(TEXT("The mission must have at least one Objective!")));
		Result = EDataValidationResult::Invalid;
	}

	// 3. Validate individual objectives
	for (int32 i = 0; i < Objectives.Num(); ++i)
	{
		const FSCObjectiveDefinition& Obj = Objectives[i];

		if (!Obj.ObjectiveTag.IsValid())
		{
			Context.AddError(FText::Format(FText::FromString(TEXT("Objective Tag at index {0} is invalid or missing!")), i));
			Result = EDataValidationResult::Invalid;
		}

		// If the objective is not infinite, the required value must be at least 1
		if (Obj.RequiredValue <= 0 && !Obj.bIsInfinite)
		{
			Context.AddError(FText::Format(FText::FromString(TEXT("RequiredValue for Objective at index {0} cannot be 0 or negative unless it is marked as Infinite!")), i));
			Result = EDataValidationResult::Invalid;
		}
	}

	return Result;
}
#endif