# 0x12b4880 WriteTime12b4880

<!-- tags: abi/exception, construct/allocation -->

- Function: 0x12b4880 WriteTime12b4880
- Label: GUESS(low)
- Outcome: fixed
- Cause: inlining
- Best score: 498/498
- Attempts: one draft in the earlier give-up record

## What differed

The exception data, and the code that stores the finished text.

## Spellings tried that did not help

- The helper that stores the text without its branches for a missing text, or without its limit.
- The helpers of the merged BSStringT_10d710.h.

## Spelling that fixed it

Store the text with a helper that has the whole general body: the test for a missing text and the limit of the length, although
this caller passes neither a missing text nor one that long.
