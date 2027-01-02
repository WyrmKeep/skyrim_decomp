// Source exposure: mixed (the pinned image listing; the image's run-time type information; community declarations, sibling code and CrashLogger PDB names through the included and cited combat headers; GPL-3.0 CommonLibSSE fork declarations through CombatBehaviorThread.h).
// Code origin: original reconstruction from the pinned image listing; the request and destination views follow CombatPathRequestGeneric_8875c0.h, whose header cannot be included together with CombatController.h.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations in the included CombatBehaviorThread.h; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// CombatPathSpeedController, CombatApproachTargetSpeedController: EXE_RTTI STANDIN; only the members used here are declared
// CombatApproachTargetSpeedController::targetHandle, CombatApproachTargetSpeedController::innerDistance, CombatApproachTargetSpeedController::outerDistance, CombatApproachTargetSpeedController::pathDistance, CombatApproachTargetSpeedController::maxSpeed, CombatApproachTargetSpeedController::timer, CombatApproachTargetSpeedController::flags, CombatApproachTargetSpeedController::kSprint: GUESS(low); as in the merged CombatApproachTargetSpeedController_8edf60.h
// CombatTargetLocationSearch, CombatTargetLocationSearchResult: EXE_RTTI STANDIN; only the members used here are declared
// result, array1, array2, target, target_formid, P, r, me_r, field_68, field_6C, CombatTargetLocationSearchResult::search, ans: CRASHLOGGER_PDB(59818@2026.10.24); as in the merged CombatTargetLocationSearch_85a3c0.h and CombatTargetLocationSearchResult_85a770.h
// searcher, unk70, SearchPlace85a3c0: GUESS(low)
// hRef, Location, fRadius, UpdateRefTimer: GUESS(low); as in the merged CombatPathRequestGeneric_8875c0.h
// NavmeshTriangleHandle_8875c0, BSFastNavmeshTriLocation_8875c0, TargetLocationsPointer_8875c0, CreateGenericPath: STANDIN GUESS(low); as in the merged CombatPathRequestGeneric_8875c0.h and CombatPathRequestGeneric_887820.h, labelled there
// CombatNavmeshSearch, CombatPathingGoalPolicyFindTargetLocation_8875c0, CombatPathingSearchPolicyStandard, CombatPathDestinationRef_8875c0: EXE_RTTI STANDIN; only the members used here are declared
// NavmeshTriangleHandle_8875c0::navMesh, triIndex, position, BSFastNavmeshTriLocation_8875c0, nodes, CombatPathingGoalPolicyFindTargetLocation_8875c0::search, pathingRequest, unk08, unk09, unk0A, unk0B, unk00, GoalPolicy, SearchPolicy, Destination, a_actor, a_target, a_distance, a_innerDistance, a_outerDistance, a_search, a_object, a_ref, a_radius, a_goalPolicy, a_searchPolicy, a_destination, a_parameters, a_path, a_size, ptr: GUESS(low)
// Adapted bodies: NiPointer::~NiPointer and NiPointer::operator=(T*) (the sibling sources named here, via gamebryo/nimain/NiPointer.h); NiRefObject::NiRefObject and NiRefObject::DecRefCount after CharmedBaryon/CommonLibSSE-NG@b93280e src/RE/N/NiRefObject.cpp (MIT, via gamebryo/nimain/NiRefObject.h); Setting::GetFloat (CharmedBaryon/CommonLibSSE-NG@b93280e src/RE/S/Setting.cpp, MIT, via Setting.h); CombatActorLock::CombatActorLock and CombatActorRef as in the merged CombatActorLock.h (via CombatController.h); NiPoint3::NiPoint3 (CharmedBaryon/CommonLibSSE-NG@b93280e include/RE/N/NiPoint3.h, MIT, via CombatController.h); the release of a reference to an actor (via skyrim_shared/refs/BSHandleRefObject.h, credited there)
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/bsmenu/debugtext_ob1_variant.cpp:1535 (similar body: NiPointer::~NiPointer)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/bssystem/archive.cpp:2513 (similar body: NiPointer::~NiPointer)
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/bsshader/shadowscenenode.cpp:72 (similar body: NiPointer::operator=(const NiPointer&); operator=(T*) is at line 61 there)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_004c0000_o2_2.cpp:1754 (similar body: NiPointer::operator=(const NiPointer&); operator=(T*) is at line 1746 there)
// fCombatAdvancePathRetryTime: OBSERVED; the setting's own name string in the image
// NiPointer::~NiPointer, NiPointer::operator=: SIBLING(momusdigital/fnv_decomp@2b07cb3e, CC0-1.0); the adapted bodies, via gamebryo/nimain/NiPointer.h
// NiPointer::~NiPointer, NiPointer::operator=: SIBLING(momusdigital/f3_decomp@f5bac1b5, CC0-1.0); the adapted bodies, via gamebryo/nimain/NiPointer.h
#pragma once

#include <cfloat>
#include <cstddef>
#include <cstdint>

#include "CombatBehaviorReposition_883400.h"
#include "Setting.h"

extern Setting fCombatAdvancePathRetryTime;  // data at 0x20a1cd0

// Sets the speed of a path.
class CombatPathSpeedController : public CombatObject
{
public:
    virtual void UpdateSpeed(CombatPath* a_path) = 0;  // 05
};

// Sets the speed of a path that leads to a target.
class CombatApproachTargetSpeedController : public CombatPathSpeedController
{
public:
    CombatApproachTargetSpeedController(ActorHandle a_target, float a_innerDistance, float a_outerDistance) :
        targetHandle(a_target), innerDistance(a_innerDistance), outerDistance(a_outerDistance), pathDistance(FLT_MAX), maxSpeed(kSprint), flags(0)
    {}

    void          UpdateSpeed(CombatPath* a_path) override;  // 05
    std::uint32_t GetObjectType() override;                  // 02

    static void* operator new(std::size_t a_size) throw() { return MemoryManager::Instance().Allocate(a_size, 0, false); }

    static constexpr std::uint32_t kSprint = 4;

    ActorHandle   targetHandle;   // 10
    float         innerDistance;  // 14
    float         outerDistance;  // 18
    float         pathDistance;   // 1C
    std::uint32_t maxSpeed;       // 20
    AITimer       timer;          // 24
    std::uint32_t flags;          // 2C
};
static_assert(sizeof(CombatApproachTargetSpeedController) == 0x30, "CombatApproachTargetSpeedController size");

struct SearchPlace85a3c0;

// A search for a place to fight a target from. The members are those of the merged CombatTargetLocationSearch_85a3c0.h.
class CombatTargetLocationSearch : public CombatObject
{
public:
    CombatTargetLocationSearch(Actor* a_actor, Actor* a_target, float a_distance);  // callee at 0x858db0

    static void* operator new(std::size_t a_size) throw() { return MemoryManager::Instance().Allocate(a_size, 0, false); }

    CombatObject*               result;         // 10
    BSTArray<std::uint32_t>     array1;         // 18
    BSTArray<SearchPlace85a3c0> array2;         // 30
    ActorHandle                 searcher;       // 48
    ActorHandle                 target;         // 4C
    std::uint32_t               target_formid;  // 50
    NiPoint3                    P;              // 54
    float                       r;              // 60
    float                       me_r;           // 64
    std::uint32_t               field_68;       // 68
    std::uint32_t               field_6C;       // 6C
    void*                       unk70;          // 70
};
static_assert(sizeof(CombatTargetLocationSearch) == 0x78, "CombatTargetLocationSearch size");

// What a target location search has found.
class CombatTargetLocationSearchResult : public CombatObject
{
public:
    explicit CombatTargetLocationSearchResult(CombatTargetLocationSearch* a_search);  // callee at 0x85a770

    static void* operator new(std::size_t a_size) throw() { return MemoryManager::Instance().Allocate(a_size, 0, false); }

    NiPointer<CombatTargetLocationSearch> search;  // 10
    NiPointer<CombatTargetLocation>       ans;     // 18
};
static_assert(sizeof(CombatTargetLocationSearchResult) == 0x20, "CombatTargetLocationSearchResult size");

class CombatNavmeshSearch;

// One triangle of a navigation mesh.
struct NavmeshTriangleHandle_8875c0
{
    void*         navMesh;   // 00
    std::uint16_t triIndex;  // 08
};

// A point on a triangle.
struct BSFastNavmeshTriLocation_8875c0 : public NavmeshTriangleHandle_8875c0
{
    BSFastNavmeshTriLocation_8875c0() : position(0.0f, 0.0f, 0.0f) {}

    NiPoint3 position;  // 10
};

// Holds one count of the search.
class TargetLocationsPointer_8875c0
{
public:
    explicit TargetLocationsPointer_8875c0(CombatTargetLocationSearch* a_object) : ptr(a_object)
    {
        if (a_object) {
            a_object->IncRefCount();
        }
    }
    ~TargetLocationsPointer_8875c0()
    {
        // The pointer drops its count itself, as the one of the other combat paths does (CombatPathRequestGeneric_89c800.h, CombatPathBuilderT_8871a0.h).
        // The count is shared between threads; the last holder frees the object.
        if (ptr && _InterlockedDecrement(reinterpret_cast<volatile long*>(&ptr->_refCount)) == 0) {
            ptr->DeleteThis();
        }
    }

private:
    CombatTargetLocationSearch* ptr;  // 00
};

// Goes to a place near the target.
class CombatPathingGoalPolicyFindTargetLocation_8875c0
{
public:
    explicit CombatPathingGoalPolicyFindTargetLocation_8875c0(CombatTargetLocationSearch* a_search) : nodes(a_search), search(nullptr) {}

    BSFastNavmeshTriLocation_8875c0       location;  // 00
    TargetLocationsPointer_8875c0         nodes;     // 20
    CombatNavmeshSearch*                  search;    // 28
};
static_assert(sizeof(CombatPathingGoalPolicyFindTargetLocation_8875c0) == 0x30, "CombatPathingGoalPolicyFindTargetLocation_8875c0 size");

// The usual search rules.
class CombatPathingSearchPolicyStandard
{
public:
    CombatPathingSearchPolicyStandard() : pathingRequest(nullptr), unk08(false), unk09(false), unk0B(false) {}

    void* pathingRequest;  // 00
    bool  unk08;           // 08
    bool  unk09;           // 09
    bool  unk0A;           // 0A
    bool  unk0B;           // 0B
};

// Leads to a reference.
class CombatPathDestinationRef_8875c0
{
public:
    CombatPathDestinationRef_8875c0(TESObjectREFR* a_ref, float a_radius);  // callee at 0x8dbce0

    std::uint32_t    hRef;            // 00
    BGSWorldLocation Location;        // 08
    float            fRadius;         // 20
    AITimer          UpdateRefTimer;  // 24
};
static_assert(offsetof(CombatPathDestinationRef_8875c0, fRadius) == 0x20, "CombatPathDestinationRef_8875c0::fRadius offset");
static_assert(sizeof(CombatPathDestinationRef_8875c0) == 0x30, "CombatPathDestinationRef_8875c0 size");

// Makes a path that follows the given rules to the given destination.
template <class GoalPolicy, class SearchPolicy, class Destination>
CombatPath* CreateGenericPath(Actor* a_actor, const GoalPolicy& a_goalPolicy, const SearchPolicy& a_searchPolicy, const Destination& a_destination, std::uint32_t a_parameters);
