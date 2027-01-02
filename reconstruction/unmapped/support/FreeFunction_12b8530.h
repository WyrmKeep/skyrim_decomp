// Source exposure: mixed (the pinned image listing; type names in the pinned image and CrashLogger PDB names, through the included headers; the executable's run-time type information).
// Code origin: original reconstruction from the pinned image listing; the members of the search are those of the merged ContentSearchParams.h, declared again because the constructor and destructor are not functions of their own here
// SPDX-License-Identifier: CC0-1.0
// Adapted bodies: Obj12b7e00::RestartTimer (in the included Obj12b7e00.h), from Function12b8910 in unmapped/support/FreeFunction_12b8910.cpp (this project); ~UniquePtr and the move, from Holder13d83f0 in unmapped/support/Obj13d83f0.h, by way of unmapped/support/UniquePtr.h (this project, CC0-1.0)
// Handler12b8530, DestroyHandler_12b9100, NameRequest, g_requestName_1add160: GUESS(low) STANDIN
// owner, a_reply, a_handler, a_number, a_name, a_self, kSent12b8530, kNotSent12b8530, kUnavailable12b8530: GUESS(low)
// Obj12b7e00, Callee12b8530, CanSearch, RestartTimer: declared and labelled in the included header Obj12b7e00.h
// ContentSearchParams, text, unk358, unk360, unk3A0, unk3E0, unk498, unk638, unk678, SendSearchPlayerContent, ContentCallback: GUESS(low); as in the merged ContentSearchParams.h and FreeFunction_12e5dd0.h
// bnet::Mods::ListContentResponse: EXE_RTTI
#pragma once

#include <cstddef>
#include <cstdint>

#include "Buffer126ded0.h"
#include "Buffer1281c30.h"
#include "Buffer1281dd0.h"
#include "Buffer1281e30.h"
#include "Callback.h"
#include "Obj12b7e00.h"
#include "PeerLink1284e80.h"
#include "SearchParams.h"

namespace bnet { namespace Mods {
class ListContentResponse;
}}  // namespace bnet::Mods

using ContentCallback = bnet::Callback<bnet::UniquePtr<bnet::Mods::ListContentResponse>, bnet::HttpResponseInfo>;
using ContentCallable12b8530 = ContentCallback::Base::Function::ICopyableCallable;

// The merged ContentSearchParams.h declares the constructor and destructor, which the function here has in its own body.
struct ContentSearchParams : public SearchParams
{
    bnet::Optional<bool>                          unk358;  // 358
    FixedList<Buffer1281c30, std::uint64_t, 0x4>  unk360;  // 360
    FixedList<Buffer1281e30, std::uint64_t, 0x4>  unk3A0;  // 3A0
    bnet::Optional<InlineString<0x40>>            unk3E0;  // 3E0
    bnet::Optional<InlineString<0x28>>            text;    // 448
    FixedList<Buffer126ded0, std::uint64_t, 0x30> unk498;  // 498
    FixedList<Buffer1281dd0, std::uint64_t, 0x4>  unk638;  // 638
    bnet::Optional<bool>                          unk678;  // 678
};
static_assert(offsetof(ContentSearchParams, unk678) == 0x678, "ContentSearchParams::unk678 offset");

bnet::AsyncOperationProxy SendSearchPlayerContent(const ContentSearchParams& a_params, const ContentCallback& a_callback);  // callee at 0x12e5dd0
namespace BSPlatform {
void NameRequest(std::uint64_t a_number, const char* a_name);  // callee at 0x12b1d50
}  // namespace BSPlatform
void DestroyHandler_12b9100(ContentCallable12b8530* a_handler);                                                           // callee at 0x12b9100

extern const char g_requestName_1add160[];  // data at 0x1add160

// The values that the function puts at 0x10; what the numbers stand for is not known.
constexpr std::int32_t kSent12b8530 = 0x2F;      // a request was started
constexpr std::int32_t kNotSent12b8530 = 2;      // none was started
constexpr std::int32_t kUnavailable12b8530 = 3;  // there is no object at unk00 or it says no

// The function object that receives the reply.
struct Handler12b8530
{
    void operator()(ContentCallback::Base::Params&& a_reply) const;

    Obj12b7e00* owner;  // 00
};
