// Source exposure: mixed (community headers; the public Fallout 4 sibling through the included shared header; the pinned image listing).
// Code origin: written from the pinned image listing; the read through the thread-safe handle follows TESFile::ReadFormHeader of TESFile.cpp.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// g_threadSafeFiles, g_tes4RecordType: GUESS(low); the names the merged TESFile.cpp gives them
// ByteOrder, ByteOrder::Swap: from bscore/ByteOrder.h, labelled there
// ChunkHeader, ChunkHeader::id, ChunkHeader::size, kCompressedFlag, kLargeChunkID, kChunkHeaderSize, Function1cee60, a_file: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

#include "TESFile.h"
#include "bscore/ByteOrder.h"

extern bool          g_threadSafeFiles;  // data at 0x2077fe8
extern std::uint32_t g_tes4RecordType;   // data at 0x2078250

// Unpacks the current record into the file's decompressedFormBuffer. A member of TESFile; the shared header does not declare it.
void Function1cee60(TESFile* a_file);  // callee at 0x1cee60

#pragma pack(push, 2)
// What stands in the file before the data of a chunk.
struct ChunkHeader
{
    std::uint32_t id;    // 0
    std::uint16_t size;  // 4
};
#pragma pack(pop)
static_assert(sizeof(ChunkHeader) == 6, "ChunkHeader size");
