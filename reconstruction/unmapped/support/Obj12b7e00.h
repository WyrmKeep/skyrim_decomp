// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Adapted bodies: Obj12b7e00::RestartTimer, from Function12b8910 in unmapped/support/FreeFunction_12b8910.cpp (this project, CC0-1.0)
// Request12b8530, kRetryDelay12b8530, CanSearch, RestartTimer, unk0A, unk14: GUESS(low) STANDIN
// _Xtime_get_ticks: the name in the import table of the image
// Obj12b7e00, Obj12b7e00::Function12b7e00, Callee15a6ede, Callee12b8530, Obj12b7e00::unk00, Obj12b7e00::unk08, Obj12b7e00::unk10, Obj12b7e00::unk18, Obj12b7e00::unk20, Obj12b7e00::unk28, Obj12b7e00::unk30, Obj12b7e00::unk38, Obj12b7e00::unk40, Obj12b7e00::unk48, Obj12b7e00::unk50, Obj12b7e00::unk58, Obj12b7e00::unk60, Obj12b7e00::unk68, Obj12b7e00::unk70, Obj12b7e00::unk78, Obj12b7e00::unk80, Obj12b7e00::unk88: GUESS(low) STANDIN; the owner class and the fields are not identified, only the moves the function makes
#pragma once

#include <cstddef>
#include <cstdint>

class Obj12b7e00;

extern "C" long long _Xtime_get_ticks();  // the name in the import table of the image

// How far ahead, in ticks, RestartTimer sets the time at 0x88.
constexpr std::int64_t kRetryDelay12b8530 = 100000000;

// The object that the pointer at 0x00 leads to; only the byte that is asked is declared.
struct Request12b8530
{
    std::uint8_t unk00[0xA];  // 00
    bool         unk0A;       // 0A
};

std::uint64_t Callee15a6ede();  // callee at 0x15a6ede, declared only
void Callee12b8530(Obj12b7e00*);  // callee at 0x12b8530, compiled in unmapped/support/FreeFunction_12b8530.cpp

// A partial view of the class that owns the function.
class Obj12b7e00
{
public:
    void Function12b7e00();

    const Request12b8530* unk00;  // 00
    std::uint64_t unk08;  // 08
    std::int32_t  unk10;  // 10, the function at 0x12b8530 puts one of three numbers here
    std::uint32_t unk14;  // 14
    std::uint64_t unk18;  // 18
    std::uint64_t unk20;  // 20
    std::uint64_t unk28;  // 28
    std::uint64_t unk30;  // 30
    std::uint64_t unk38;  // 38
    std::uint64_t unk40;  // 40
    std::uint64_t unk48;  // 48
    std::uint64_t unk50;  // 50
    std::uint64_t unk58;  // 58
    std::uint64_t unk60;  // 60
    std::uint64_t unk68;  // 68
    std::uint64_t unk70;  // 70
    std::uint64_t unk78;  // 78
    std::uint64_t unk80;  // 80
    std::int64_t  unk88;  // 88, a time in the ticks of the clock

    // Whether there is an object at unk00 and it says yes.
    bool CanSearch() const { return unk00 && unk00->unk0A; }

    // Once the time at unk88 has passed: sets it ahead and forgets the number of the request. The image also has this as a function of
    // its own, at 0x12b8910, which is compiled in unmapped/support/FreeFunction_12b8910.cpp.
    void RestartTimer()
    {
        const long long now = _Xtime_get_ticks();
        if (unk88 < now) {
            unk88 = now + kRetryDelay12b8530;
            unk08 = static_cast<std::uint64_t>(-1);
        }
    }
};
