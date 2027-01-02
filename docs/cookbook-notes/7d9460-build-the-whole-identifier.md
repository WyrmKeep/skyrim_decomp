# 0x7d9460 AnimationStreamLoadGame::ReadID

<!-- tags: wall/layout, construct/constructor, sibling/fo4 -->

- Function: 0x7d9460 AnimationStreamLoadGame::ReadID
- Label: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
- Outcome: fixed
- Cause: struct-layout
- Best score: 148/148
- Attempts: 28 forms in the earlier give-up record; the later session started from the sibling's structure

## What differed

How the two halves of the file identifier are put together and taken apart again when they are stored.

## Spellings tried that did not help

- No local for the whole identifier.
- A helper that only sets the file part.
- The assignment that the compiler generates.

## Spelling that fixed it

Derive `BSResource::ID` from `FileID`. Build the whole identifier from the three hashes, then assign it: the folder first, then the
name and the extension as one number.

```cpp
dir = a_other.dir;
setFileID(a_other.fileID());
```
