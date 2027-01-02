// Source exposure: mixed (merged units; community headers; the pinned image listing).
// Code origin: original reconstruction, checked against the pinned image; StoreText adapted from a merged header of this project.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x12b4880 WriteTime12b4880
// Adapted bodies: StoreText, after BSString::CopyText in bscore/BSString_5bdd80.h (this project)
#include "FreeFunction_12b4880.h"

// Writes a time as text, as the local clock shows it; the notes of a release keep their dates in this form.
void WriteTime12b4880(const NoteTime1298720& a_time, BSStringT_5f8e60* a_out)
{
    const std::int64_t seconds = a_time.ToSeconds();
    // BUG: original does not check localTime, which is null for a time before 1970 or after the year 3000.
    const tm* const localTime = _localtime64(&seconds);
    char            text[128];
    // When the formatted text does not fit, a_out keeps what it held.
    if (strftime(text, sizeof(text), kTimeFormat, localTime) != 0) {
        StoreText(*a_out, text);
    }
}
