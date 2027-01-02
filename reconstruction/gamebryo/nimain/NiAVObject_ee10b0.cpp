// Source exposure: mixed (community declarations; sibling sources through the included shared header; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; the class views follow the community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0xee10b0 NiAVObject::NiAVObject
// Adapted bodies: none
#include "NiAVObject_ee10b0.h"

// Starts as an object without a parent: all three transforms do nothing, and every kind of selective update but the rigid one is on.
NiAVObject::NiAVObject() :
    parent(nullptr),
    parentIndex(kNoParentIndex),
    worldBound(g_defaultBound331c4b8),
    userData(nullptr),
    fadeAmount(1.0f),
    lastUpdatedFrameCounter(0),
    lodMode(0)
{
    flags02 &= ~kFlag02Bit6;
    flags = 0;

    local.MakeIdentity();
    world.MakeIdentity();
    previousWorld.MakeIdentity();

    std::uint32_t updateFlags = flags;
    updateFlags |= kSelectiveUpdate | kSelectiveUpdateTransforms | kSelectiveUpdateController;
    flags = updateFlags;
    flags &= ~kSelectiveUpdateRigid;
    flags02 &= ~kFlag02Bit5;
}
