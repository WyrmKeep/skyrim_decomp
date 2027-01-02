// Source exposure: mixed (sibling sources, the image's run-time type information, CrashLogger PDB names and community headers through the merged units; the pinned image listing).
// Code origin: an instance of the merged CombatPathUtilities::CreateGenericPath, checked against the pinned image
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// CombatPath, CombatPathUtilities, CreateGenericPath, CombatPathingSearchPolicyStandard, CombatPathDestinationNone, apActor, arGoalData, arSearchData, arDestination, a_speed: from CombatPathUtilities_8a5bc0.h, labelled there
// CombatPathingGoalPolicySearchWander: from CombatPathingGoalPolicySearchWander_8c9eb0.h, labelled there
#pragma once

#include "CombatPathUtilities_8a5bc0.h"
#include "CombatPathingGoalPolicySearchWander_8c9eb0.h"

extern template CombatPath* CombatPathUtilities::CreateGenericPath(Actor* apActor, const CombatPathingGoalPolicySearchWander& arGoalData, const CombatPathingSearchPolicyStandard& arSearchData,
                                                                   const CombatPathDestinationNone& arDestination, std::uint32_t a_speed);  // compared: 0x8cdfe0
