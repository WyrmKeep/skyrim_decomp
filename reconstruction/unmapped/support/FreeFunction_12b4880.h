// Source exposure: mixed (merged units; community headers; the pinned image listing).
// Code origin: original reconstruction, checked against the pinned image; StoreText adapted from a merged header of this project.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: StoreText, after BSString::CopyText in bscore/BSString_5bdd80.h (this project)
// WriteTime12b4880, a_time, a_out, StoreText, kTimeFormat, a_string, a_text, a_maxLength, seconds, localTime, text, length, limit, size, old, release: GUESS(low)
// tm, _localtime64, strftime, a_buffer, a_size, a_format: GUESS(high); the C runtime's own names, declared here in place of its time header
// NoteTime1298720, BSStringT_5f8e60: from ReleaseNoteRecord1298720.h and the headers it includes, labelled there
#pragma once

#include <cstddef>
#include <cstdint>
#include <string.h>

#include "ReleaseNoteRecord1298720.h"
#include "bscore/BSString_5bdd80.h"

struct tm;  // the parts of a calendar time, from the C runtime

// Splits a time, in seconds since 1970, into the parts of the local time.
extern "C" __declspec(dllimport) tm* _localtime64(const std::int64_t* a_time);
// Writes the parts of a time as a format asks; returns the number of characters, zero when they do not fit.
extern "C" __declspec(dllimport) std::size_t strftime(char* a_buffer, std::size_t a_size, const char* a_format, const tm* a_time);

// How the date and the time are written.
extern const char kTimeFormat[];

// Copies a text into the string's own block, which is replaced when it is too small. A null text is treated as an empty one.
// a_maxLength limits the number of characters when it is not zero.
// The steps are those of BSStringT_5f8e60::Set, which the game also has as a function of its own; WriteTime12b4880 does not call it.
// BUG: original does not handle a failed allocation: the old block is not given back, and the string keeps its old length without a text.
inline void StoreText(BSStringT_5f8e60& a_string, const char* a_text, std::uint32_t a_maxLength = 0)
{
    std::uint32_t       length = a_text ? static_cast<std::uint32_t>(strlen(a_text)) : 0;
    const std::uint32_t limit = a_maxLength ? a_maxLength : length;
    std::uint32_t       size = limit + 1;
    char* const         old = a_string._data;
    if (size > a_string._capacity) {
        a_string._capacity = ClampLength5bdd80(AllocateBlock5bdd80(size, a_string._data));
        size = Smaller5bdd80<std::uint32_t>(a_string._capacity, size);
    }
    if (size <= length) {
        length = size - 1;
    }
    if (a_string._data) {
        if (a_text) {
            if (a_string._capacity >= 1) {  // false when the noted size is zero, although there is a block
                if (a_string._data > a_text && a_string._data <= a_text + length) {
                    memmove_s(a_string._data, a_string._capacity, a_text, length);
                } else if (a_string._data != a_text) {
                    Function10c240(a_string._data, a_string._capacity, a_text, length);  // a copy between blocks that do not overlap
                }
                a_string._data[length] = 0;
                a_string._size = ClampLength5bdd80(length);
            } else {
                a_string._size = 0;
            }
        } else if (size) {  // zero only when a_maxLength is 0xFFFFFFFF and the sum above wrapped around
            a_string._data[0] = 0;
            a_string._size = 0;
        } else {
            a_string._data = nullptr;
            a_string._size = 0;
            a_string._capacity = 0;
        }
        if (old != a_string._data && old) {
            // The old block is given back at the end of this scope.
            const BufferRelease_5865d0 release(old);
        }
    }
}

// Writes a time as text, as the local clock shows it.
void WriteTime12b4880(const NoteTime1298720& a_time, BSStringT_5f8e60* a_out);  // compared: 0x12b4880
