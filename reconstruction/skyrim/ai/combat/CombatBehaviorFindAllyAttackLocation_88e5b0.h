// Source exposure: mixed (the pinned image listing; the image's run-time type information; community declarations, CrashLogger PDB names and sibling sources (the Fallout 3, Fallout 4 and New Vegas decompilations and fo4-private) through the included headers; GPL-3.0 CommonLibSSE fork declarations through CombatBehaviorThread.h).
// Code origin: original reconstruction from the pinned image listing; the bodies under Adapted bodies come through the included headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations in the included CombatBehaviorThread.h; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// CombatBehaviorFindAllyAttackLocation: EXE_RTTI STANDIN; only the members used here are declared, the bases between them are left out
// CombatBehaviorFindAllyAttackLocation::Enter: GUESS(low); the slot of the behavior's tree node that enters it
// ActorRefPtr: STANDIN GUESS(low); the alias in the merged skyrim/ai/BSPointerHandleManagerInterface.h, which cannot be used with CombatController.h
// LocationTuple, BSTTuple, first, second: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); as in bscore/BSTTuple_65a5d0.h and CombatPathUtilities_8ece50.h
// CheckLocation_8c7f50: GUESS(low); as in the merged unmapped/support/FreeFunction_8c7f50.h
// path, checkTimer, IsAllyUsable, a_ally, a_controller, a_target, a_handle, a_location, a_radius: GUESS(low)
// fCombatFindAllyAttackLocationDistanceMin, fCombatFindAllyAttackLocationDistanceMax, fCombatFindAllyAttackLocationAllyRadius: OBSERVED; the setting's own name string in the image
// Adapted bodies: NiPointer::~NiPointer and NiPointer::operator=(T*) (the sibling sources named here, via gamebryo/nimain/NiPointer.h); NiRefObject::NiRefObject and NiRefObject::DecRefCount after CharmedBaryon/CommonLibSSE-NG@b93280e src/RE/N/NiRefObject.cpp (MIT, via gamebryo/nimain/NiRefObject.h); Setting::GetFloat (CharmedBaryon/CommonLibSSE-NG@b93280e src/RE/S/Setting.cpp, MIT, via Setting.h); CombatActorLock::CombatActorLock and CombatActorRef as in the merged CombatActorLock.h (via CombatController.h); NiPoint3::NiPoint3 (CharmedBaryon/CommonLibSSE-NG@b93280e include/RE/N/NiPoint3.h, MIT, via CombatController.h); the release of a reference to an actor (via skyrim_shared/refs/BSHandleRefObject.h, credited there); NiPoint3::operator= (CharmedBaryon/CommonLibSSE-NG@b93280e include/RE/N/NiPoint3.h, MIT, via CombatController.h); BSScrapArray::Add (fo4-private@1b765c70 src/BSCore/BSTArray.h:332, author-permission, through bscore/BSScrapArray_2c5890.h and bscore/BSTArray_3aa130.h)
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/bsmenu/debugtext_ob1_variant.cpp:1535 (similar body: NiPointer::~NiPointer)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/bssystem/archive.cpp:2513 (similar body: NiPointer::~NiPointer)
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/bsshader/shadowscenenode.cpp:72 (similar body: NiPointer::operator=(const NiPointer&); operator=(T*) is at line 61 there)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_004c0000_o2_2.cpp:1754 (similar body: NiPointer::operator=(const NiPointer&); operator=(T*) is at line 1746 there)
// Sibling source: fo4-private@1b765c70 src/BSCore/BSTArray.h:332
// NiPointer::~NiPointer, NiPointer::operator=: SIBLING(momusdigital/fnv_decomp@2b07cb3e, CC0-1.0); the adapted bodies, via gamebryo/nimain/NiPointer.h
// NiPointer::~NiPointer, NiPointer::operator=: SIBLING(momusdigital/f3_decomp@f5bac1b5, CC0-1.0); the adapted bodies, via gamebryo/nimain/NiPointer.h
// BSScrapArray::Add: SIBLING(fo4-private@1b765c70, author-permission); the adapted body, via bscore/BSScrapArray_2c5890.h
#pragma once

#include <cstddef>
#include <cstdint>

#include "../../../bscore/BSScrapArray_2c5890.h"
#include "../../../bscore/BSTTuple_65a5d0.h"
#include "CombatPath.h"
#include "Setting.h"

// Holds the actor a handle names for as long as it lives.
class ActorRefPtr : public NiPointer<Actor>
{
public:
    explicit ActorRefPtr(const ActorHandle& a_handle) { BSPointerHandleManagerInterface::GetSmartPointer(a_handle, *this); }
};

// A place with the room that has to be kept around it.
using LocationTuple = BSTTuple<BGSWorldLocation, float>;
static_assert(sizeof(LocationTuple) == 0x20, "LocationTuple size");

extern Setting fCombatFindAllyAttackLocationDistanceMin;  // data at 0x20a3218
extern Setting fCombatFindAllyAttackLocationDistanceMax;  // data at 0x20a3230
extern Setting fCombatFindAllyAttackLocationAllyRadius;   // data at 0x20a3248

bool CheckLocation_8c7f50(CombatController* a_controller, const BGSWorldLocation& a_location, float a_radius);  // callee at 0x563180

// Takes a place beside an ally to attack from.
class CombatBehaviorFindAllyAttackLocation
{
public:
    void Enter();

    NiPointer<CombatPath> path;        // 00
    AITimer               checkTimer;  // 08
};
