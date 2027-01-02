// Source exposure: mixed (the Fallout 4 sibling decompilation; community headers; merged units; the pinned image listing).
// Code origin: moved here from the merged skyrim_shared/audio/BGSStandardSoundDef_32c330.h; the constructor is declared from the sibling and the pinned image.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140f80000_f_o2.cpp:730
// Adapted bodies: FileID::fileID and FileID::setFileID, from src/f4staging/f4blk_1404c0000_2_f2.cpp of the Fallout 4 sibling
// BSResource, file, ext: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// FileID, FileID::FileID, fileID, setFileID: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// a_file, a_ext, a_other, a_id: GUESS(low)
#pragma once

#include <cstdint>

namespace BSResource
{
    // The name of a file without its folder, as two hashes.
    struct FileID
    {
        // The name of no file.
        FileID() : file(0), ext(0) {}
        // Names a file by the hashes of its name and its extension.
        FileID(std::uint32_t a_file, std::uint32_t a_ext);  // callee at 0xed3d40
        // Names the same file as another.
        FileID(const FileID& a_other) : file(a_other.file), ext(a_other.ext) {}

        // The name and extension hashes as one number.
        std::uint64_t fileID() const { return file | (static_cast<std::uint64_t>(ext) << 32); }

        // Takes both hashes from one number.
        void setFileID(std::uint64_t a_id)
        {
            file = static_cast<std::uint32_t>(a_id);
            ext = static_cast<std::uint32_t>(a_id >> 32);
        }

        std::uint32_t file;  // 00
        std::uint32_t ext;   // 04
    };
    static_assert(sizeof(FileID) == 0x8, "FileID size");
}
