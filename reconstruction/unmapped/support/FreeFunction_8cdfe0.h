// Source exposure: mixed (the Fallout 4 sibling decompilation; community headers; merged units; the pinned image listing).
// Code origin: adapted from momusdigital/f4_decomp@ac7151ed (CC0-1.0), checked against the pinned image
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140840000_9_f4_mnipoint3copy-nipoint3.cpp:615
// CreateSearchWanderPath, WanderRequest, a_actor, a_goal, a_search, a_destination, a_speed: GUESS(low)
#pragma once

#include <cstdint>

#include "../../skyrim/ai/combat/CombatPathUtilities_8a5bc0.h"
#include "../../skyrim/ai/combat/CombatPathingGoalPolicySearchWander_8c9eb0.h"

CombatPath* CreateSearchWanderPath(Actor* a_actor, const CombatPathingGoalPolicySearchWander& a_goal, const CombatPathingSearchPolicyStandard& a_search,
                                   const CombatPathDestinationNone& a_destination, std::uint32_t a_speed);  // compared: 0x8cdfe0
