// Copyright (c) 2025 SuspectCrow. All rights reserved.

#include "FuncLibs/SCMissionSystemHelper.h"

// Compares two FSCObjectiveHandle structs for equality using their overloaded == operator.
bool USCMissionSystemHelper::EqualEqual_ObjectiveHandle(const FSCObjectiveHandle& A, const FSCObjectiveHandle& B)
{
	return A == B;
}