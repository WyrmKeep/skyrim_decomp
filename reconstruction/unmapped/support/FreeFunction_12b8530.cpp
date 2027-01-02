// Source exposure: mixed (the pinned image listing; type names in the pinned image and CrashLogger PDB names, through the included headers).
// Code origin: original reconstruction from the pinned image listing and this project's unit for 0x12b8910, on the types of the merged headers it includes.
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2.json
// 0x12b8530 Callee12b8530
// CI hash: 0x12b8530 ?Callee12b8530@@YAXPEAVObj12b7e00@@@Z
// Adapted bodies: Obj12b7e00::RestartTimer, from Function12b8910 in unmapped/support/FreeFunction_12b8910.cpp (this project); ~UniquePtr and the move, from Holder13d83f0 in unmapped/support/Obj13d83f0.h, by way of unmapped/support/UniquePtr.h (this project, CC0-1.0)
#include "FreeFunction_12b8530.h"

// Asks the service for content made by players when that is possible, and notes in a_self what came of it.
void Callee12b8530(Obj12b7e00* a_self)
{
    if (a_self->CanSearch()) {
        ContentSearchParams params;
        params.unk318.Add(4);
        params.unk020.Assign(1);
        params.unk030.Assign(10000);

        const bnet::AsyncOperationProxy proxy =
            SendSearchPlayerContent(params, ContentCallback(Handler12b8530{ a_self }, &DestroyHandler_12b9100));
        a_self->unk08 = proxy.unk08;
        if (a_self->unk08 != kInvalidRequest) {
            a_self->unk10 = kSent12b8530;
            BSPlatform::NameRequest(a_self->unk08, g_requestName_1add160);
        } else {
            a_self->RestartTimer();
            a_self->unk10 = kNotSent12b8530;
        }
    } else {
        a_self->unk10 = kUnavailable12b8530;
    }
}
