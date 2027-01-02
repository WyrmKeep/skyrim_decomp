// Source exposure: mixed (as in the header: community declarations, CrashLogger PDB names, sibling code and, through CombatBehaviorThread.h, GPL-3.0 CommonLibSSE fork declarations).
// Code origin: original reconstruction from the pinned image listing; the bodies under Adapted bodies come through the included headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations in the included CombatBehaviorThread.h; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// Names as labelled in the header.
// Recipe: reconstruction/recipes/o2-fpfast.json
// 0x88e5b0 CombatBehaviorFindAllyAttackLocation::Enter
// CI hash: 0x88e5b0 ?Enter@CombatBehaviorFindAllyAttackLocation@@QEAAXXZ
// Adapted bodies: NiPointer::~NiPointer and NiPointer::operator=(T*) (the sibling sources named here, via gamebryo/nimain/NiPointer.h); NiRefObject::NiRefObject and NiRefObject::DecRefCount after CharmedBaryon/CommonLibSSE-NG@b93280e src/RE/N/NiRefObject.cpp (MIT, via gamebryo/nimain/NiRefObject.h); Setting::GetFloat (CharmedBaryon/CommonLibSSE-NG@b93280e src/RE/S/Setting.cpp, MIT, via Setting.h); CombatActorLock::CombatActorLock and CombatActorRef as in the merged CombatActorLock.h (via CombatController.h); NiPoint3::NiPoint3 (CharmedBaryon/CommonLibSSE-NG@b93280e include/RE/N/NiPoint3.h, MIT, via CombatController.h); the release of a reference to an actor (via skyrim_shared/refs/BSHandleRefObject.h, credited there); NiPoint3::operator= (CharmedBaryon/CommonLibSSE-NG@b93280e include/RE/N/NiPoint3.h, MIT, via CombatController.h); BSScrapArray::Add (fo4-private@1b765c70 src/BSCore/BSTArray.h:332, author-permission, through bscore/BSScrapArray_2c5890.h and bscore/BSTArray_3aa130.h)
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/bsmenu/debugtext_ob1_variant.cpp:1535 (similar body: NiPointer::~NiPointer)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/bssystem/archive.cpp:2513 (similar body: NiPointer::~NiPointer)
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/bsshader/shadowscenenode.cpp:72 (similar body: NiPointer::operator=(const NiPointer&); operator=(T*) is at line 61 there)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_004c0000_o2_2.cpp:1754 (similar body: NiPointer::operator=(const NiPointer&); operator=(T*) is at line 1746 there)
// Sibling source: fo4-private@1b765c70 src/BSCore/BSTArray.h:332
// NiPointer::~NiPointer, NiPointer::operator=: SIBLING(momusdigital/fnv_decomp@2b07cb3e, CC0-1.0); the adapted bodies, via gamebryo/nimain/NiPointer.h
// NiPointer::~NiPointer, NiPointer::operator=: SIBLING(momusdigital/f3_decomp@f5bac1b5, CC0-1.0); the adapted bodies, via gamebryo/nimain/NiPointer.h
// BSScrapArray::Add: SIBLING(fo4-private@1b765c70, author-permission); the adapted body, via bscore/BSScrapArray_2c5890.h
#include "CombatBehaviorFindAllyAttackLocation_88e5b0.h"

// Whether a place beside the ally may be used: the ally has a combat controller of its own and the state's unk09 is set, or the
// function at 0x6a2460 accepts the target for it. The state is asked again for each ally, because the calls made for the allies
// before can change it.
inline bool IsAllyUsable(Actor* a_ally, const CombatController* a_controller, Actor* a_target)
{
    return (a_ally->combatController && a_controller->state->unk09) || a_ally->Function6a2460(a_target, 1);
}

// Gathers places beside allies, at the allowed distances, and takes a path to one of them. Fails when there is none.
void CombatBehaviorFindAllyAttackLocation::Enter()
{
    const CombatActorLock attacker(CurrentController()->GetAttacker());
    const CombatActorLock target(CurrentController()->GetTarget());
    BSScrapArray<LocationTuple> locations;
    CombatController* const controller = CurrentController();
    CombatGroup* const group = controller->combatGroup;
    if (!controller->state->unk09 && group->members.size() > 1) {
        const float maxRange = controller->inventory->maxRange;
        const float boundRadius = attacker.actor->GetBoundRadius();
        const BGSWorldLocation origin = attacker.actor->GetWorldLocation();
        const BGSWorldLocation destination = target.actor->GetWorldLocation();
        for (std::uint32_t i = 0; i < group->members.size(); ++i) {
            const ActorHandle handle = (group->members.begin() + i)->memberHandle;
            const ActorRefPtr ally(handle);
            if (!ally) {
                continue;
            }
            const BGSWorldLocation location = ally->GetWorldLocation();
            const float distance = origin.GetDistanceSquared(location);
            if (distance < fCombatFindAllyAttackLocationDistanceMin.GetFloat() * fCombatFindAllyAttackLocationDistanceMin.GetFloat() ||
                distance > fCombatFindAllyAttackLocationDistanceMax.GetFloat() * fCombatFindAllyAttackLocationDistanceMax.GetFloat()) {
                continue;
            }
            if (location.Function86a7a0(destination) > maxRange * maxRange) {
                continue;
            }
            if (!IsAllyUsable(ally.get(), controller, target.actor)) {
                continue;
            }
            if (!CheckLocation_8c7f50(CurrentController(), location, 0.0f)) {
                continue;
            }
            const float margin = fCombatFindAllyAttackLocationAllyRadius.GetFloat();
            LocationTuple entry;
            entry.first = location;
            entry.second = ally->GetBoundRadius() + boundRadius + margin;
            locations.Add(entry);
        }
    }
    if (locations.size() != 0) {
        path = CombatPathUtilities::CreatePath(attacker.actor, locations, 3);
        path->Start();
        checkTimer.Start(1.0f);
    } else {
        FailCurrentBehavior();
    }
}
