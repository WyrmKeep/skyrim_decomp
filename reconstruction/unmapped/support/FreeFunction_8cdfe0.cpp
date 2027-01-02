// Source exposure: mixed (the Fallout 4 sibling decompilation; community headers; merged units; the pinned image listing).
// Code origin: adapted from momusdigital/f4_decomp@ac7151ed (CC0-1.0), checked against the pinned image
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140840000_9_f4_mnipoint3copy-nipoint3.cpp:615
// 0x8cdfe0 CreateSearchWanderPath
// Adapted bodies: CreateSearchWanderPath, from CombatPathUtilities::CreateGenericPath
#include "FreeFunction_8cdfe0.h"

// Makes the path on which an actor wanders about in search of a lost target, and sets it going at the given speed.
CombatPath* CreateSearchWanderPath(Actor* a_actor, const CombatPathingGoalPolicySearchWander& a_goal, const CombatPathingSearchPolicyStandard& a_search,
                                   const CombatPathDestinationNone& a_destination, std::uint32_t a_speed)
{
    using WanderRequest = CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>;

    CombatPath* const path = new CombatPathT<WanderRequest, CombatPathDestinationNone>(a_actor, WanderRequest(a_goal, a_search), a_destination);
    path->Function8da190();
    path->Function8d95e0(a_speed);
    return path;
}
