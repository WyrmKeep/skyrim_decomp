// Source exposure: mixed (the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// 0x12b8910 Function12b8910
// CI hash: 0x12b8910 ?Function12b8910@@YAXPEAUTimerState12b8910@@@Z
// Adapted bodies: none
#include "FreeFunction_12b8910.h"

// Advances deadline by 100000000 and resets unk08 to -1 once deadline has passed.
void Function12b8910(TimerState12b8910* state)
{
    std::int64_t now = GetClock12b8910();
    if (state->deadline < now) {
        state->deadline = now + 100000000;
        state->unk08 = -1;
    }
}
