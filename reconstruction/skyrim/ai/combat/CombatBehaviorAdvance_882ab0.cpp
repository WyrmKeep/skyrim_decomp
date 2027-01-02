// Source exposure: mixed (as in the header: community declarations, sibling code, CrashLogger PDB names and, through CombatBehaviorThread.h, GPL-3.0 CommonLibSSE fork declarations).
// Code origin: original reconstruction from the pinned image listing; the bodies under Adapted bodies come through the included headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations in the included CombatBehaviorThread.h; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// Names as labelled in the header.
// NiPointer::~NiPointer, NiPointer::operator=: SIBLING(momusdigital/fnv_decomp@2b07cb3e, CC0-1.0); the adapted bodies, via gamebryo/nimain/NiPointer.h
// NiPointer::~NiPointer, NiPointer::operator=: SIBLING(momusdigital/f3_decomp@f5bac1b5, CC0-1.0); the adapted bodies, via gamebryo/nimain/NiPointer.h
// Recipe: reconstruction/recipes/o2-fpfast.json
// 0x882ab0 CombatBehaviorAdvance::Enter
// CI hash: 0x882ab0 ?Enter@CombatBehaviorAdvance@@QEAAXXZ
// Adapted bodies: NiPointer::~NiPointer and NiPointer::operator=(T*) (the sibling sources named here, via gamebryo/nimain/NiPointer.h); NiRefObject::NiRefObject and NiRefObject::DecRefCount after CharmedBaryon/CommonLibSSE-NG@b93280e src/RE/N/NiRefObject.cpp (MIT, via gamebryo/nimain/NiRefObject.h); Setting::GetFloat (CharmedBaryon/CommonLibSSE-NG@b93280e src/RE/S/Setting.cpp, MIT, via Setting.h); CombatActorLock::CombatActorLock and CombatActorRef as in the merged CombatActorLock.h (via CombatController.h); NiPoint3::NiPoint3 (CharmedBaryon/CommonLibSSE-NG@b93280e include/RE/N/NiPoint3.h, MIT, via CombatController.h); the release of a reference to an actor (via skyrim_shared/refs/BSHandleRefObject.h, credited there)
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/bsmenu/debugtext_ob1_variant.cpp:1535 (similar body: NiPointer::~NiPointer)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/bssystem/archive.cpp:2513 (similar body: NiPointer::~NiPointer)
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/bsshader/shadowscenenode.cpp:72 (similar body: NiPointer::operator=(const NiPointer&); operator=(T*) is at line 61 there)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_004c0000_o2_2.cpp:1754 (similar body: NiPointer::operator=(const NiPointer&); operator=(T*) is at line 1746 there)
#include "CombatBehaviorAdvance_882ab0.h"

// Searches for a place at the target, makes a path to it and aims at the target while following it.
void CombatBehaviorAdvance::Enter()
{
    const CombatActorLock attacker(CurrentController()->GetAttacker());
    const CombatActorLock target(CurrentController()->GetTarget());
    CombatController* const controller = CurrentController();
    const float reach = controller->inventory->optimalMinRange;
    float minimum = 0.0f;
    float maximum = 0.0f;
    CombatAIFormulas::CalcAdvanceRanges(attacker.actor, target.actor, &minimum, &maximum);
    search = new CombatTargetLocationSearch(attacker.actor, target.actor, minimum + reach);
    searchResult = new CombatTargetLocationSearchResult(search.get());
    const CombatPathDestinationRef_8875c0 destination(target.actor, minimum + reach);
    path = CreateGenericPath(attacker.actor, CombatPathingGoalPolicyFindTargetLocation_8875c0(search.get()), CombatPathingSearchPolicyStandard(), destination, 1);
    path->GetPathingRequest()->flags |= 4;
    path->SetSpeedController(new CombatApproachTargetSpeedController(CurrentController()->targetHandle, minimum + reach, maximum + reach));
    path->pathRetryTimer.Start(fCombatAdvancePathRetryTime.data.f);
    path->Start();
    CombatBehaviorContextCloseMovement* const context = g_currentThread_tls_0x6a0->GetContext<CombatBehaviorContextCloseMovement>();
    CombatTrackTargetAimController* const tracking = context->aimController.get();
    tracking->flags |= 2;
    tracking->Function80a280();
    aimController = new CombatTrackTargetAimController(controller, 2, fCombatCloseRangeTrackTargetDistance.GetFloat(), false);
    aimController->Activate();
}
