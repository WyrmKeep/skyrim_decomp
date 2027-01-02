// Source exposure: mixed (the Fallout 4 sibling decompilation; community headers; merged units; the pinned image listing).
// Code origin: adapted from momusdigital/f4_decomp@ac7151ed (CC0-1.0), checked against the pinned image.
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140f80000_f_o2.cpp:730
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0x7d9460 AnimationStreamLoadGame::ReadID
// Adapted bodies: AnimationStreamLoadGame::ReadID; in bssystem/ID_bea4f0.h ID::ID(a_file, a_ext, a_dir) and ID::operator=; in bssystem/FileID.h FileID::fileID and FileID::setFileID
#include "AnimationStreamLoadGame_7d9460.h"

// Reads which resource file the saved animation state refers to: the save holds the hashes of its folder, name and extension.
bool AnimationStreamLoadGame::ReadID(BSResource::ID& a_value)
{
    std::uint32_t dir;
    std::uint32_t file;
    std::uint32_t ext;
    loadBuffer->LoadDataEndian(&dir, sizeof(dir), sizeof(dir));
    loadBuffer->LoadDataEndian(&file, sizeof(file), sizeof(file));
    loadBuffer->LoadDataEndian(&ext, sizeof(ext), sizeof(ext));

    a_value = BSResource::ID(file, ext, dir);

    // The buffer does not report errors, so there is no failure to pass on.
    return true;
}
