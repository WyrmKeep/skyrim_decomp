// Source exposure: mixed (the Fallout 4 sibling decompilation; community headers; the pinned image listing; through the merged unit, sibling sources and sibling symbol map).
// Code origin: drafted from the pinned image listing, except the bodies named under Adapted bodies.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: ID::ID(const ID&) and ID::FileKey from the merged bssystem/EntryDBBase_20bd20.h; ID::ID(a_file, a_ext, a_dir) and ID::operator= from the Fallout 4 sibling (CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_141c90000_6_o2.cpp:214 (the assignment of an ID)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140f80000_f_o2.cpp:730
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_140160240.cpp:34, a similar ID::operator=
// BSResource, BSResource::ID, file, ext, dir: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// FileID: from FileID.h, labelled there
// FileKey, IsEmpty, a_other, a_file, a_ext, a_dir: GUESS(low)
#pragma once

#include <cstdint>

#include "FileID.h"

namespace BSResource
{
    // The name of a resource file, as three hashes: its FileID and the hash of its folder.
    struct ID : FileID
    {
        // The name of no file.
        ID() : dir(0) {}
        // Names a file by its three hashes.
        ID(std::uint32_t a_file, std::uint32_t a_ext, std::uint32_t a_dir) : FileID(a_file, a_ext), dir(a_dir) {}
        // Names the same file as another.
        ID(const ID& a_other) : FileID(a_other), dir(a_other.dir) {}

        // Copies the folder, then the name and extension hashes as one number.
        ID& operator=(const ID& a_other)
        {
            dir = a_other.dir;
            setFileID(a_other.fileID());
            return *this;
        }

        // The two hashes of the file itself in one number.
        std::uint64_t FileKey() const { return (static_cast<std::uint64_t>(ext) << 32) | file; }
        // Tells whether this names no file.
        bool IsEmpty() const { return FileKey() == 0 && dir == 0; }

        std::uint32_t dir;  // 08
    };
    static_assert(sizeof(ID) == 0xC, "ID size");
}
