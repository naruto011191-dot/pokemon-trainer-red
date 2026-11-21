#include "global.h"
#include "bug_contest.h"
#include "daycare.h"
#include "agb_flash.h"
#include "gba/flash_internal.h"
#include "fieldmap.h"
#include "save.h"
#include "task.h"
#include "decompress.h"
#include "load_save.h"
#include "overworld.h"
#include "hall_of_fame.h"
#include "pokemon_storage_system.h"
#include "trainer_hill.h"
#include "link.h"
#include "constants/game_stat.h"

static u16 CalculateChecksum(void *, u16);
static bool8 ReadFlashSector(u8, struct SaveSector *);
static u8 GetSaveValidStatus(const struct SaveSectorLocation *);
static u8 CopySaveSlotData(u16, struct SaveSectorLocation *);
static u8 TryWriteSector(u8, u8 *);
static u8 HandleWriteSector(u16, const struct SaveSectorLocation *);
static u8 HandleReplaceSector(u16, const struct SaveSectorLocation *);
static void CopyToSaveBlock3(u32, struct SaveSector *);
static void CopyFromSaveBlock3(u32, struct SaveSector *);
static u8 SavePokemonStorageExtension(void);
static u8 LoadPokemonStorageExtension(void);

// Divide save blocks into individual chunks to be written to flash sectors

/*
 * Sector Layout:
 *
 * Sectors 0 - 13:      Save Slot 1
 * Sectors 14 - 27:     Save Slot 2
 * Sectors 28 - 29:     Hall of Fame
 * Sector 30:           Trainer Hill
 * Sector 31:           Recorded Battle
 *
 * There are two save slots for saving the player's game data. We alternate between
 * them each time the game is saved, so that if the current save slot is corrupt,
 * we can load the previous one. We also rotate the sectors in each save slot
 * so that the same data is not always being written to the same sector. This
 * might be done to reduce wear on the flash memory, but I'm not sure, since all
 * 14 sectors get written anyway.
 *
 * See SECTOR_ID_* constants in save.h
 */

#define SAVEBLOCK_CHUNK(structure, chunkNum)                                   \
{                                                                              \
    chunkNum * SECTOR_DATA_SIZE,                                               \
    sizeof(structure) >= chunkNum * SECTOR_DATA_SIZE ?                         \
    min(sizeof(structure) - chunkNum * SECTOR_DATA_SIZE, SECTOR_DATA_SIZE) : 0 \
}

struct
{
    u16 offset;
    u16 size;
} static const sSaveSlotLayout[NUM_SECTORS_PER_SLOT] =
{
    SAVEBLOCK_CHUNK(struct SaveBlock2, 0), // SECTOR_ID_SAVEBLOCK2

    SAVEBLOCK_CHUNK(struct SaveBlock1, 0), // SECTOR_ID_SAVEBLOCK1_START
    SAVEBLOCK_CHUNK(struct SaveBlock1, 1),
    SAVEBLOCK_CHUNK(struct SaveBlock1, 2),
    SAVEBLOCK_CHUNK(struct SaveBlock1, 3), // SECTOR_ID_SAVEBLOCK1_END

    SAVEBLOCK_CHUNK(struct PokemonStorage, 0), // SECTOR_ID_PKMN_STORAGE_START
    SAVEBLOCK_CHUNK(struct PokemonStorage, 1),
    SAVEBLOCK_CHUNK(struct PokemonStorage, 2),
    SAVEBLOCK_CHUNK(struct PokemonStorage, 3),
    SAVEBLOCK_CHUNK(struct PokemonStorage, 4),
    SAVEBLOCK_CHUNK(struct PokemonStorage, 5),
    SAVEBLOCK_CHUNK(struct PokemonStorage, 6),
    SAVEBLOCK_CHUNK(struct PokemonStorage, 7),
    SAVEBLOCK_CHUNK(struct PokemonStorage, 8), // SECTOR_ID_PKMN_STORAGE_END
};

// These will produce an error if a save struct is larger than the space
// alloted for it in the flash.
STATIC_ASSERT(sizeof(struct SaveBlock3) <= SAVE_BLOCK_3_CHUNK_SIZE * NUM_SECTORS_PER_SLOT, SaveBlock3FreeSpace);
STATIC_ASSERT(sizeof(struct SaveBlock2) <= SECTOR_DATA_SIZE, SaveBlock2FreeSpace);
STATIC_ASSERT(sizeof(struct SaveBlock1) <= SECTOR_DATA_SIZE * (SECTOR_ID_SAVEBLOCK1_END - SECTOR_ID_SAVEBLOCK1_START + 1), SaveBlock1FreeSpace);
#define PKMN_STORAGE_BASE_SIZE (SECTOR_DATA_SIZE * (SECTOR_ID_PKMN_STORAGE_END - SECTOR_ID_PKMN_STORAGE_START + 1))
#define PKMN_STORAGE_EXT_SECTOR_SIZE (SECTOR_SIZE - sizeof(u32))

// Fixed logical anchor inside SaveBlock2's save sector.
// Everything from this offset to the end of sector data is reserved
// for the Pokemon Storage satellite on disk.
#define PKMN_STORAGE_SB2_ANCHOR 0x624
#define PKMN_STORAGE_SB2_SIZE   (SECTOR_DATA_SIZE - PKMN_STORAGE_SB2_ANCHOR)

#define PKMN_STORAGE_EXT_TOTAL_SIZE     (PKMN_STORAGE_EXT_SECTOR_SIZE * 2)
#define PKMN_STORAGE_SB2_SOURCE_OFFSET  (PKMN_STORAGE_BASE_SIZE + PKMN_STORAGE_EXT_TOTAL_SIZE)
#define PKMN_STORAGE_TOTAL_CAPACITY     (PKMN_STORAGE_SB2_SOURCE_OFFSET + PKMN_STORAGE_SB2_SIZE)

#define PKMN_STORAGE_PACKED_BOXES_SIZE \
    (TOTAL_BOXES_COUNT * IN_BOX_COUNT * PACKED_BOX_MON_SIZE)

#define PKMN_STORAGE_PACKED_NAMES_SIZE \
    (TOTAL_BOXES_COUNT * (BOX_NAME_LENGTH + 1))

#define PKMN_STORAGE_PACKED_WALLPAPERS_SIZE \
    (TOTAL_BOXES_COUNT)

#define PKMN_STORAGE_PACKED_FUSIONS_SIZE \
    (MAX_FUSION_STORAGE * sizeof(struct Pokemon))

#define PKMN_STORAGE_PACKED_SIZE \
    (1 \
     + PKMN_STORAGE_PACKED_BOXES_SIZE \
     + PKMN_STORAGE_PACKED_NAMES_SIZE \
     + PKMN_STORAGE_PACKED_WALLPAPERS_SIZE \
     + PKMN_STORAGE_PACKED_FUSIONS_SIZE)

STATIC_ASSERT(offsetof(struct SaveBlock2, contestLinkResults) == PKMN_STORAGE_SB2_ANCHOR, PokemonStorageSaveBlock2AnchorMoved);
STATIC_ASSERT(sizeof(struct Pokemon) == 100, PokemonSizeChanged);
STATIC_ASSERT(PKMN_STORAGE_PACKED_SIZE == 50151, PokemonStoragePackedSizeChanged);
STATIC_ASSERT(PKMN_STORAGE_PACKED_SIZE <= 50264, PokemonStoragePackedFreeSpace);


#define PKMN_STORAGE_PACKED_CURRENT_BOX_OFFSET  0
#define PKMN_STORAGE_PACKED_BOXES_OFFSET        1
#define PKMN_STORAGE_PACKED_NAMES_OFFSET        (PKMN_STORAGE_PACKED_BOXES_OFFSET + PKMN_STORAGE_PACKED_BOXES_SIZE)
#define PKMN_STORAGE_PACKED_WALLPAPERS_OFFSET   (PKMN_STORAGE_PACKED_NAMES_OFFSET + PKMN_STORAGE_PACKED_NAMES_SIZE)
#define PKMN_STORAGE_PACKED_FUSIONS_OFFSET      (PKMN_STORAGE_PACKED_WALLPAPERS_OFFSET + PKMN_STORAGE_PACKED_WALLPAPERS_SIZE)

static void PackPokemonStorageRange(u8 *dst, u32 offset, u32 size)
{
    u8 packedMon[PACKED_BOX_MON_SIZE];

    while (size != 0)
    {
        if (offset == PKMN_STORAGE_PACKED_CURRENT_BOX_OFFSET)
        {
            *dst++ = gPokemonStoragePtr->currentBox;
            offset++;
            size--;
        }
        else if (offset < PKMN_STORAGE_PACKED_NAMES_OFFSET)
        {
            u32 relative = offset - PKMN_STORAGE_PACKED_BOXES_OFFSET;
            u32 monIndex = relative / PACKED_BOX_MON_SIZE;
            u32 monOffset = relative % PACKED_BOX_MON_SIZE;
            u32 boxId = monIndex / IN_BOX_COUNT;
            u32 boxPosition = monIndex % IN_BOX_COUNT;
            u32 copySize = min(size, PACKED_BOX_MON_SIZE - monOffset);

            PackBoxMon(&gPokemonStoragePtr->boxes[boxId][boxPosition], packedMon);
            memcpy(dst, packedMon + monOffset, copySize);

            dst += copySize;
            offset += copySize;
            size -= copySize;
        }
        else if (offset < PKMN_STORAGE_PACKED_WALLPAPERS_OFFSET)
        {
            u32 relative = offset - PKMN_STORAGE_PACKED_NAMES_OFFSET;
            u32 copySize = min(size, PKMN_STORAGE_PACKED_NAMES_SIZE - relative);

            memcpy(dst, (u8 *)gPokemonStoragePtr->boxNames + relative, copySize);

            dst += copySize;
            offset += copySize;
            size -= copySize;
        }
        else if (offset < PKMN_STORAGE_PACKED_FUSIONS_OFFSET)
        {
            u32 relative = offset - PKMN_STORAGE_PACKED_WALLPAPERS_OFFSET;
            u32 copySize = min(size, PKMN_STORAGE_PACKED_WALLPAPERS_SIZE - relative);

            memcpy(dst, (u8 *)gPokemonStoragePtr->boxWallpapers + relative, copySize);

            dst += copySize;
            offset += copySize;
            size -= copySize;
        }
        else
        {
            u32 relative = offset - PKMN_STORAGE_PACKED_FUSIONS_OFFSET;
            u32 copySize = min(size, PKMN_STORAGE_PACKED_FUSIONS_SIZE - relative);

            memcpy(dst, (u8 *)gPokemonStoragePtr->fusions + relative, copySize);

            dst += copySize;
            offset += copySize;
            size -= copySize;
        }
    }
}



static void UnpackPokemonStorageInPlace(void)
{
    u8 *packedStorage = (u8 *)gPokemonStoragePtr;
    u8 packedMon[PACKED_BOX_MON_SIZE];
    u8 currentBox = packedStorage[PKMN_STORAGE_PACKED_CURRENT_BOX_OFFSET];
    s32 monIndex;

    // Move metadata to its final runtime positions first.
    // Their destinations are above the packed stream, so they cannot
    // destroy packed Pokemon records that still have to be expanded.
    memmove(
        gPokemonStoragePtr->fusions,
        packedStorage + PKMN_STORAGE_PACKED_FUSIONS_OFFSET,
        PKMN_STORAGE_PACKED_FUSIONS_SIZE);

    memmove(
        gPokemonStoragePtr->boxWallpapers,
        packedStorage + PKMN_STORAGE_PACKED_WALLPAPERS_OFFSET,
        PKMN_STORAGE_PACKED_WALLPAPERS_SIZE);

    memmove(
        gPokemonStoragePtr->boxNames,
        packedStorage + PKMN_STORAGE_PACKED_NAMES_OFFSET,
        PKMN_STORAGE_PACKED_NAMES_SIZE);

    // Expand backwards: 66-byte persistent records become
    // 80-byte runtime BoxPokemon records.
    //
    // Copy each packed record locally first because the source and
    // destination overlap for the first few Pokemon.
    for (monIndex = TOTAL_BOXES_COUNT * IN_BOX_COUNT - 1;
         monIndex >= 0;
         monIndex--)
    {
        u32 boxId = monIndex / IN_BOX_COUNT;
        u32 boxPosition = monIndex % IN_BOX_COUNT;
        u32 packedOffset =
            PKMN_STORAGE_PACKED_BOXES_OFFSET
            + monIndex * PACKED_BOX_MON_SIZE;

        memcpy(
            packedMon,
            packedStorage + packedOffset,
            PACKED_BOX_MON_SIZE);

        UnpackBoxMon(
            packedMon,
            &gPokemonStoragePtr->boxes[boxId][boxPosition]);
    }

    gPokemonStoragePtr->currentBox = currentBox;
}

COMMON_DATA u16 gLastWrittenSector = 0;
COMMON_DATA u32 gLastSaveCounter = 0;
COMMON_DATA u16 gLastKnownGoodSector = 0;
COMMON_DATA u32 gDamagedSaveSectors = 0;
COMMON_DATA u32 gSaveCounter = 0;
COMMON_DATA struct SaveSector *gReadWriteSector = NULL; // Pointer to a buffer for reading/writing a sector
COMMON_DATA u16 gIncrementalSectorId = 0;
COMMON_DATA u16 gSaveFileStatus = 0;
COMMON_DATA MainCallback gGameContinueCallback = NULL;
COMMON_DATA struct SaveSectorLocation gRamSaveSectorLocations[NUM_SECTORS_PER_SLOT] = {0};
COMMON_DATA u16 gSaveAttemptStatus = 0;

EWRAM_DATA struct SaveSector gSaveDataBuffer = {0}; // Buffer used for reading/writing sectors

void ClearSaveData(void)
{
    u16 i;

    // Clear the full save two sectors at a time
    for (i = 0; i < SECTORS_COUNT / 2; i++)
    {
        EraseFlashSector(i);
        EraseFlashSector(i + SECTORS_COUNT / 2);
    }
}

void Save_ResetSaveCounters(void)
{
    gSaveCounter = 0;
    gLastWrittenSector = 0;
    gDamagedSaveSectors = 0;
}

static bool32 SetDamagedSectorBits(u8 op, u8 sectorId)
{
    bool32 retVal = FALSE;

    switch (op)
    {
    case ENABLE:
        gDamagedSaveSectors |= (1 << sectorId);
        break;
    case DISABLE:
        gDamagedSaveSectors &= ~(1 << sectorId);
        break;
    case CHECK: // unused
        if (gDamagedSaveSectors & (1 << sectorId))
            retVal = TRUE;
        break;
    }

    return retVal;
}

static u8 WriteSaveSectorOrSlot(u16 sectorId, const struct SaveSectorLocation *locations)
{
    u32 status;
    u16 i;

    gReadWriteSector = &gSaveDataBuffer;

    if (sectorId != FULL_SAVE_SLOT)
    {
        // A sector was specified, just write that sector.
        // This is never reached, FULL_SAVE_SLOT is always used instead.
        status = HandleWriteSector(sectorId, locations);
    }
    else
    {
        // No sector was specified, write full save slot.
        gLastKnownGoodSector = gLastWrittenSector; // backup the current written sector before attempting to write.
        gLastSaveCounter = gSaveCounter;
        gLastWrittenSector++;
        gLastWrittenSector = gLastWrittenSector % NUM_SECTORS_PER_SLOT;
        gSaveCounter++;
        status = SAVE_STATUS_OK;

        for (i = 0; i < NUM_SECTORS_PER_SLOT; i++)
            HandleWriteSector(i, locations);

        if (gDamagedSaveSectors)
        {
            // At least one sector save failed
            status = SAVE_STATUS_ERROR;
            gLastWrittenSector = gLastKnownGoodSector;
            gSaveCounter = gLastSaveCounter;
        }
    }

    return status;
}


// MAGIC_BOX_V2_SATELLITE_LAYOUT
// ------------------------------------------------------------
// Preparazione del formato Magic Box V2.
// Queste definizioni non modificano ancora i salvataggi.
//
// I satelliti saranno sovrapposti ai soli byte FLASH delle
// strutture inutilizzate. La rappresentazione runtime resta
// separata.
//
// TARGET: 25 boxes, 30 Pokemon per box, 66 packed bytes.
// ------------------------------------------------------------

#define MBV2_TARGET_BOX_COUNT 25

#define MBV2_SB1_POKEBLOCK_OFFSET \
    __builtin_offsetof(struct SaveBlock1, pokeblocks)

#define MBV2_SB1_POKEBLOCK_SIZE \
    sizeof(((struct SaveBlock1 *)0)->pokeblocks)

#define MBV2_SB1_SECRET_OFFSET \
    (__builtin_offsetof(struct SaveBlock1, secretBases) \
     + sizeof(struct SecretBase))

#define MBV2_SB1_SECRET_SIZE \
    (sizeof(((struct SaveBlock1 *)0)->secretBases) \
     - sizeof(struct SecretBase))

#define MBV2_SB1_CONTEST_OFFSET \
    __builtin_offsetof(struct SaveBlock1, contestWinners)

#define MBV2_SB1_CONTEST_SIZE \
    sizeof(((struct SaveBlock1 *)0)->contestWinners)

#define MBV2_SB1_TAIL_OFFSET \
    sizeof(struct SaveBlock1)

#define MBV2_SB1_TAIL_SIZE \
    (4 * SECTOR_DATA_SIZE - sizeof(struct SaveBlock1))

#define MBV2_SB1_TOTAL_SIZE \
    (MBV2_SB1_POKEBLOCK_SIZE \
     + MBV2_SB1_SECRET_SIZE \
     + MBV2_SB1_CONTEST_SIZE \
     + MBV2_SB1_TAIL_SIZE)

// Existing Magic Box V1 physical flash capacity.
#define MBV2_V1_FLASH_CAPACITY \
    (PKMN_STORAGE_BASE_SIZE \
     + 2 * PKMN_STORAGE_EXT_SECTOR_SIZE \
     + PKMN_STORAGE_SB2_SIZE)

// Additional packed bytes required per new box:
// 30 Pokemon, box name including terminator, wallpaper.
#define MBV2_PACKED_BYTES_PER_BOX \
    (IN_BOX_COUNT * PACKED_BOX_MON_SIZE \
     + BOX_NAME_LENGTH + 2)

#define MBV2_PROJECTED_PACKED_SIZE \
    (1 + MBV2_TARGET_BOX_COUNT * IN_BOX_COUNT * PACKED_BOX_MON_SIZE \
     + MBV2_TARGET_BOX_COUNT * (BOX_NAME_LENGTH + 1) \
     + MBV2_TARGET_BOX_COUNT + PKMN_STORAGE_PACKED_FUSIONS_SIZE)

#define MBV2_TOTAL_FLASH_CAPACITY \
    (MBV2_V1_FLASH_CAPACITY + MBV2_SB1_TOTAL_SIZE)

// Verify the exact layout measured with the ARM compiler.
STATIC_ASSERT(
    MBV2_SB1_POKEBLOCK_OFFSET == 0x07F8,
    MagicBoxV2_PokeblockOffsetChanged
);

STATIC_ASSERT(
    MBV2_SB1_POKEBLOCK_SIZE == 320,
    MagicBoxV2_PokeblockSizeChanged
);

STATIC_ASSERT(
    MBV2_SB1_SECRET_OFFSET == 0x1AE0,
    MagicBoxV2_SecretBaseOffsetChanged
);

STATIC_ASSERT(
    MBV2_SB1_SECRET_SIZE == 3040,
    MagicBoxV2_SecretBaseSizeChanged
);

STATIC_ASSERT(
    MBV2_SB1_SECRET_OFFSET + MBV2_SB1_SECRET_SIZE
        == __builtin_offsetof(
            struct SaveBlock1,
            playerRoomDecorations
        ),
    MagicBoxV2_SecretBaseOverlapsRoom
);

STATIC_ASSERT(
    MBV2_SB1_CONTEST_OFFSET == 0x2E34,
    MagicBoxV2_ContestOffsetChanged
);

STATIC_ASSERT(
    MBV2_SB1_CONTEST_SIZE == 416,
    MagicBoxV2_ContestSizeChanged
);

STATIC_ASSERT(
    MBV2_SB1_TAIL_OFFSET == 0x3D3C,
    MagicBoxV2_TailOffsetChanged
);

STATIC_ASSERT(
    MBV2_SB1_TAIL_SIZE == 196,
    MagicBoxV2_TailSizeChanged
);

// Validate the existing serializer and proposed V2 capacity.
STATIC_ASSERT(
    PACKED_BOX_MON_SIZE == 66,
    MagicBoxV2_PackedMonFormatChanged
);

STATIC_ASSERT(
    MBV2_V1_FLASH_CAPACITY == 46292,
    MagicBoxV2_BaseCapacityChanged
);

STATIC_ASSERT(
    MBV2_PROJECTED_PACKED_SIZE == 50151,
    MagicBoxV2_ProjectedSizeChanged
);

STATIC_ASSERT(
    MBV2_TOTAL_FLASH_CAPACITY >= MBV2_PROJECTED_PACKED_SIZE,
    MagicBoxV2_NotEnoughFlash
);

// ------------------------------------------------------------
// End Magic Box V2 satellite layout.
// ------------------------------------------------------------


// MAGIC_BOX_V2_SATELLITE_IO
// ------------------------------------------------------------
// Physical SaveBlock1 satellite mapping for Magic Box V2.
//
// This code is not connected to the active save paths yet.
// V1 remains the only active on-flash format.
//
// Logical stream:
//   PC sectors 5-13
//   extension sectors 30-31
//   SB1 satellites
//   SB2 satellite
// ------------------------------------------------------------

#define MBV2_SB1_STREAM_START \
    PKMN_STORAGE_SB2_SOURCE_OFFSET

#define MBV2_SB1_USED_SIZE \
    (MBV2_PROJECTED_PACKED_SIZE - MBV2_V1_FLASH_CAPACITY)

#define MBV2_SB1_TAIL_USED \
    (MBV2_SB1_USED_SIZE \
     - MBV2_SB1_POKEBLOCK_SIZE \
     - MBV2_SB1_SECRET_SIZE \
     - MBV2_SB1_CONTEST_SIZE)

#define MBV2_SB2_STREAM_START \
    (MBV2_SB1_STREAM_START + MBV2_SB1_USED_SIZE)

#define MBV2_MARKER_SB1_OFFSET \
    (MBV2_SB1_TAIL_OFFSET + MBV2_SB1_TAIL_USED)

#define MBV2_MARKER_SECTOR_OFFSET \
    (MBV2_MARKER_SB1_OFFSET \
     - (SECTOR_ID_SAVEBLOCK1_END \
        - SECTOR_ID_SAVEBLOCK1_START) * SECTOR_DATA_SIZE)

static const u8 sMagicBoxV2Marker[] =
{
    'M', 'B', 'X', '2', 25, 66, 2, 0xA5
};

struct MagicBoxV2Satellite
{
    u32 saveBlock1Offset;
    u32 size;
    u32 streamOffset;
};

static const struct MagicBoxV2Satellite sMagicBoxV2Satellites[] =
{
    {
        MBV2_SB1_POKEBLOCK_OFFSET,
        MBV2_SB1_POKEBLOCK_SIZE,
        MBV2_SB1_STREAM_START
    },
    {
        MBV2_SB1_SECRET_OFFSET,
        MBV2_SB1_SECRET_SIZE,
        MBV2_SB1_STREAM_START
            + MBV2_SB1_POKEBLOCK_SIZE
    },
    {
        MBV2_SB1_CONTEST_OFFSET,
        MBV2_SB1_CONTEST_SIZE,
        MBV2_SB1_STREAM_START
            + MBV2_SB1_POKEBLOCK_SIZE
            + MBV2_SB1_SECRET_SIZE
    },
    {
        MBV2_SB1_TAIL_OFFSET,
        MBV2_SB1_TAIL_USED,
        MBV2_SB1_STREAM_START
            + MBV2_SB1_POKEBLOCK_SIZE
            + MBV2_SB1_SECRET_SIZE
            + MBV2_SB1_CONTEST_SIZE
    }
};

STATIC_ASSERT(
    MBV2_SB1_USED_SIZE == 3859,
    MagicBoxV2_UnexpectedSatelliteStreamSize
);

STATIC_ASSERT(
    MBV2_SB1_TAIL_USED == 83,
    MagicBoxV2_UnexpectedTailUsage
);

STATIC_ASSERT(
    MBV2_SB2_STREAM_START == 47755,
    MagicBoxV2_UnexpectedSB2StreamOffset
);

STATIC_ASSERT(
    MBV2_SB2_STREAM_START + PKMN_STORAGE_SB2_SIZE
        == MBV2_PROJECTED_PACKED_SIZE,
    MagicBoxV2_StreamDoesNotFit
);

STATIC_ASSERT(
    MBV2_SB1_TAIL_USED + sizeof(sMagicBoxV2Marker)
        <= MBV2_SB1_TAIL_SIZE,
    MagicBoxV2_MarkerDoesNotFit
);

#if IS_FRLG
// Use the bytes after the Magic Box marker and the unused end of SaveBlock3.
// Neither range moves existing save fields or reduces PC capacity.
#define JOHTO_DAYCARE_SB1_OFFSET (MBV2_MARKER_SECTOR_OFFSET + sizeof(sMagicBoxV2Marker))
#define JOHTO_DAYCARE_SB3_OFFSET (sizeof(struct SaveBlock3) - (NUM_SECTORS_PER_SLOT - 1) * SAVE_BLOCK_3_CHUNK_SIZE)
#define JOHTO_DAYCARE_SB3_SIZE (SAVE_BLOCK_3_CHUNK_SIZE - JOHTO_DAYCARE_SB3_OFFSET)
#define JOHTO_DAYCARE_SB1_SIZE (sizeof(struct JohtoDaycareSave) - JOHTO_DAYCARE_SB3_SIZE)
STATIC_ASSERT(sizeof(struct SaveBlock3) >= (NUM_SECTORS_PER_SLOT - 1) * SAVE_BLOCK_3_CHUNK_SIZE, JohtoDaycareSaveBlock3LastChunk);
STATIC_ASSERT(sizeof(struct JohtoDaycareSave) > JOHTO_DAYCARE_SB3_SIZE, JohtoDaycareNeedsTwoChunks);
STATIC_ASSERT(JOHTO_DAYCARE_SB1_OFFSET + JOHTO_DAYCARE_SB1_SIZE <= SECTOR_DATA_SIZE, JohtoDaycareSaveFits);

static void TransferJohtoDaycareSector(u16 sectorId, struct SaveSector *sector, struct JohtoDaycareSave *save, bool32 write)
{
    u8 *part = (u8 *)save;
    u8 *sectorPart;
    u32 size;

    if (sectorId == SECTOR_ID_SAVEBLOCK1_END)
    {
        sectorPart = sector->data + JOHTO_DAYCARE_SB1_OFFSET;
        size = JOHTO_DAYCARE_SB1_SIZE;
    }
    else if (sectorId == NUM_SECTORS_PER_SLOT - 1)
    {
        part += JOHTO_DAYCARE_SB1_SIZE;
        sectorPart = sector->saveBlock3Chunk + JOHTO_DAYCARE_SB3_OFFSET;
        size = JOHTO_DAYCARE_SB3_SIZE;
    }
    else
    {
        return;
    }

    if (write)
        memcpy(sectorPart, part, size);
    else
        memcpy(part, sectorPart, size);
}
#endif

// Marker is stored after the 83-byte SB1 tail satellite.
static bool8 __attribute__((unused))
MagicBoxV2SectorHasMarker(const u8 *sectorData)
{
    return memcmp(
        sectorData + MBV2_MARKER_SECTOR_OFFSET,
        sMagicBoxV2Marker,
        sizeof(sMagicBoxV2Marker)
    ) == 0;
}

// Copy the appropriate interval of the packed PC stream
// into a prepared physical SaveBlock1 flash sector.
static void __attribute__((unused))
MagicBoxV2WriteSaveBlock1Satellite(
    u16 sectorId,
    u8 *sectorData)
{
    u32 i;
    u32 sectorStart;
    u32 sectorEnd;

    if (sectorId < SECTOR_ID_SAVEBLOCK1_START
     || sectorId > SECTOR_ID_SAVEBLOCK1_END)
        return;

    sectorStart =
        (sectorId - SECTOR_ID_SAVEBLOCK1_START)
        * SECTOR_DATA_SIZE;

    sectorEnd = sectorStart + SECTOR_DATA_SIZE;

    // The final 196 bytes are outside struct SaveBlock1.
    // Initialize them before inserting PC bytes and marker.
    if (sectorId == SECTOR_ID_SAVEBLOCK1_END)
    {
        u32 tailStart =
            MBV2_SB1_TAIL_OFFSET - sectorStart;

        memset(
            sectorData + tailStart,
            0,
            MBV2_SB1_TAIL_SIZE
        );
    }

    for (i = 0; i < ARRAY_COUNT(sMagicBoxV2Satellites); i++)
    {
        const struct MagicBoxV2Satellite *part =
            &sMagicBoxV2Satellites[i];

        u32 start = max(
            sectorStart,
            part->saveBlock1Offset
        );

        u32 end = min(
            sectorEnd,
            part->saveBlock1Offset + part->size
        );

        if (start >= end)
            continue;

        PackPokemonStorageRange(
            sectorData + start - sectorStart,
            part->streamOffset
                + start - part->saveBlock1Offset,
            end - start
        );
    }

    if (sectorId == SECTOR_ID_SAVEBLOCK1_END)
    {
        memcpy(
            sectorData + MBV2_MARKER_SECTOR_OFFSET,
            sMagicBoxV2Marker,
            sizeof(sMagicBoxV2Marker)
        );
    }
}

// Restore the packed PC bytes from a physical SaveBlock1
// sector into PokemonStorage staging.
//
// The overlapping runtime SaveBlock1 fields are cleared
// after their flash payload has been extracted.
static void __attribute__((unused))
MagicBoxV2ReadSaveBlock1Satellite(
    u16 sectorId,
    const u8 *sectorData,
    const struct SaveSectorLocation *locations)
{
    u32 i;
    u32 sectorStart;
    u32 sectorEnd;

    if (sectorId < SECTOR_ID_SAVEBLOCK1_START
     || sectorId > SECTOR_ID_SAVEBLOCK1_END)
        return;

    sectorStart =
        (sectorId - SECTOR_ID_SAVEBLOCK1_START)
        * SECTOR_DATA_SIZE;

    sectorEnd = sectorStart + SECTOR_DATA_SIZE;

    for (i = 0; i < ARRAY_COUNT(sMagicBoxV2Satellites); i++)
    {
        const struct MagicBoxV2Satellite *part =
            &sMagicBoxV2Satellites[i];

        u32 start = max(
            sectorStart,
            part->saveBlock1Offset
        );

        u32 end = min(
            sectorEnd,
            part->saveBlock1Offset + part->size
        );

        if (start >= end)
            continue;

        memcpy(
            (u8 *)gPokemonStoragePtr
                + part->streamOffset
                + start - part->saveBlock1Offset,
            sectorData + start - sectorStart,
            end - start
        );

        // Never expose packed Pokemon bytes as runtime
        // SecretBase, Pokeblock or ContestWinner data.
        if (start < sizeof(struct SaveBlock1))
        {
            u32 clearEnd = min(
                end,
                (u32)sizeof(struct SaveBlock1)
            );

            memset(
                (u8 *)locations[sectorId].data
                    + start - sectorStart,
                0,
                clearEnd - start
            );
        }
    }
}

// ------------------------------------------------------------

// MAGIC_BOX_V2_ACTIVE
// A save slot is V2 only if its last SB1 sector has a valid
// full-sector checksum AND the V2 marker. Old slots use V1 checksums.
static bool8 sMagicBoxV2Loaded;

static bool8 MagicBoxV2IsSlot(u16 firstSector)
{
    u16 i;
    for (i = 0; i < NUM_SECTORS_PER_SLOT; i++)
    {
        ReadFlashSector(firstSector + i, gReadWriteSector);
        if (gReadWriteSector->id == SECTOR_ID_SAVEBLOCK1_END
         && gReadWriteSector->signature == SECTOR_SIGNATURE
         && MagicBoxV2SectorHasMarker(gReadWriteSector->data)
         && CalculateChecksum(gReadWriteSector->data, SECTOR_DATA_SIZE)
              == gReadWriteSector->checksum)
            return TRUE;
    }
    return FALSE;
}

// V1 metadata follows 690 packed mons. Move it from high to low
// so expanding to 750 mons never destroys the source metadata.
#define MBV1_NAMES_OFFSET (1 + 23 * IN_BOX_COUNT * PACKED_BOX_MON_SIZE)
#define MBV1_WALLPAPERS_OFFSET (MBV1_NAMES_OFFSET + 23 * (BOX_NAME_LENGTH + 1))
#define MBV1_FUSIONS_OFFSET (MBV1_WALLPAPERS_OFFSET + 23)
STATIC_ASSERT(MBV1_FUSIONS_OFFSET + PKMN_STORAGE_PACKED_FUSIONS_SIZE == 46171,
              MagicBoxV2_V1PackedLayoutChanged);

static const u8 sMagicBoxV2NewBoxNames[2][BOX_NAME_LENGTH + 1] =
{
    _("BOX 24"),
    _("BOX 25")
};

static void MagicBoxV2MigrateV1PackedData(void)
{
    u8 *data = (u8 *)gPokemonStoragePtr;

    memmove(data + PKMN_STORAGE_PACKED_FUSIONS_OFFSET,
            data + MBV1_FUSIONS_OFFSET,
            PKMN_STORAGE_PACKED_FUSIONS_SIZE);
    memmove(data + PKMN_STORAGE_PACKED_WALLPAPERS_OFFSET,
            data + MBV1_WALLPAPERS_OFFSET, 23);
    memmove(data + PKMN_STORAGE_PACKED_NAMES_OFFSET,
            data + MBV1_NAMES_OFFSET, 23 * (BOX_NAME_LENGTH + 1));

    memcpy(data + PKMN_STORAGE_PACKED_NAMES_OFFSET + 23 * (BOX_NAME_LENGTH + 1),
           sMagicBoxV2NewBoxNames, sizeof(sMagicBoxV2NewBoxNames));
    memset(data + PKMN_STORAGE_PACKED_WALLPAPERS_OFFSET + 23, 0, 2);
    memset(data + MBV1_NAMES_OFFSET, 0,
           (MBV2_TARGET_BOX_COUNT - 23) * IN_BOX_COUNT * PACKED_BOX_MON_SIZE);
}

// End Magic Box V2 satellite I/O.
// ------------------------------------------------------------

static void PrepareSaveSectorData(u16 sectorId, const struct SaveSectorLocation *locations)
{
    u8 *data = locations[sectorId].data;
    u16 size = locations[sectorId].size;
    u16 i;

    if (sectorId == SECTOR_ID_SAVEBLOCK2)
    {
        u32 storageOffset = MBV2_SB2_STREAM_START;
        u32 remaining = 0;

        // Only the persistent prefix of SaveBlock2 is written to flash.
        memcpy(gReadWriteSector->data, data, PKMN_STORAGE_SB2_ANCHOR);

        // The rest of logical sector 0 belongs to the packed Pokemon Storage satellite.
        memset(gReadWriteSector->data + PKMN_STORAGE_SB2_ANCHOR,
               0,
               PKMN_STORAGE_SB2_SIZE);

        if (PKMN_STORAGE_PACKED_SIZE > storageOffset)
            remaining = PKMN_STORAGE_PACKED_SIZE - storageOffset;

        if (remaining > PKMN_STORAGE_SB2_SIZE)
            remaining = PKMN_STORAGE_SB2_SIZE;

        if (remaining != 0)
        {
            PackPokemonStorageRange(
                gReadWriteSector->data + PKMN_STORAGE_SB2_ANCHOR,
                storageOffset,
                remaining);
        }
    }
    else if (sectorId >= SECTOR_ID_PKMN_STORAGE_START
          && sectorId <= SECTOR_ID_PKMN_STORAGE_END)
    {
        u32 storageOffset =
            (sectorId - SECTOR_ID_PKMN_STORAGE_START) * SECTOR_DATA_SIZE;
        u32 remaining = PKMN_STORAGE_PACKED_SIZE - storageOffset;
        u32 copySize = min(remaining, SECTOR_DATA_SIZE);

        memset(gReadWriteSector->data, 0, SECTOR_DATA_SIZE);
        PackPokemonStorageRange(gReadWriteSector->data, storageOffset, copySize);
    }
    else
    {
        for (i = 0; i < size; i++)
            gReadWriteSector->data[i] = data[i];

        if (sectorId >= SECTOR_ID_SAVEBLOCK1_START
         && sectorId <= SECTOR_ID_SAVEBLOCK1_END)
            MagicBoxV2WriteSaveBlock1Satellite(sectorId, gReadWriteSector->data);
    }
}

static u16 CalculateSaveSectorChecksum(u16 sectorId, const struct SaveSectorLocation *locations)
{
    if (sectorId == SECTOR_ID_SAVEBLOCK2
     || (sectorId >= SECTOR_ID_PKMN_STORAGE_START
      && sectorId <= SECTOR_ID_PKMN_STORAGE_END)
     || (sectorId >= SECTOR_ID_SAVEBLOCK1_START
      && sectorId <= SECTOR_ID_SAVEBLOCK1_END))
        return CalculateChecksum(gReadWriteSector->data, SECTOR_DATA_SIZE);

    if (sectorId >= NUM_SECTORS_PER_SLOT)
        return CalculateChecksum(gReadWriteSector->data, SECTOR_DATA_SIZE);

    return CalculateChecksum(locations[sectorId].data, locations[sectorId].size);
}

static u8 HandleWriteSector(u16 sectorId, const struct SaveSectorLocation *locations)
{
    u16 i;
    u16 sector;

    // Adjust sector id for current save slot
    sector = sectorId + gLastWrittenSector;
    sector %= NUM_SECTORS_PER_SLOT;
    sector += NUM_SECTORS_PER_SLOT * (gSaveCounter % NUM_SAVE_SLOTS);


    // Clear temp save sector
    for (i = 0; i < SECTOR_SIZE; i++)
        ((u8 *)gReadWriteSector)[i] = 0;

    // Set footer data
    gReadWriteSector->id = sectorId;
    gReadWriteSector->signature = SECTOR_SIGNATURE;
    gReadWriteSector->counter = gSaveCounter;

    // Prepare sector payload. SaveBlock2 contains the fixed PC satellite.
    PrepareSaveSectorData(sectorId, locations);

    CopyFromSaveBlock3(sectorId, gReadWriteSector);

    gReadWriteSector->checksum = CalculateSaveSectorChecksum(sectorId, locations);

    return TryWriteSector(sector, gReadWriteSector->data);
}

static u8 HandleWriteSectorNBytes(u8 sectorId, u8 *data, u16 size)
{
    u16 i;
    struct SaveSector *sector = &gSaveDataBuffer;

    // Clear temp save sector
    for (i = 0; i < SECTOR_SIZE; i++)
        ((u8 *)sector)[i] = 0;

    sector->signature = SECTOR_SIGNATURE;

    // Copy data to temp buffer for writing
    for (i = 0; i < size; i++)
        sector->data[i] = data[i];

    sector->id = CalculateChecksum(data, size); // though this appears to be incorrect, it might be some sector checksum instead of a whole save checksum and only appears to be relevent to HOF data, if used.
    return TryWriteSector(sectorId, sector->data);
}

static u8 TryWriteSector(u8 sector, u8 *data)
{
    if (ProgramFlashSectorAndVerify(sector, data)) // is damaged?
    {
        // Failed
        SetDamagedSectorBits(ENABLE, sector);
        return SAVE_STATUS_ERROR;
    }
    else
    {
        // Succeeded
        SetDamagedSectorBits(DISABLE, sector);
        return SAVE_STATUS_OK;
    }
}

static u32 RestoreSaveBackupVarsAndIncrement(const struct SaveSectorLocation *locations)
{
    gReadWriteSector = &gSaveDataBuffer;
    gLastKnownGoodSector = gLastWrittenSector;
    gLastSaveCounter = gSaveCounter;
    gLastWrittenSector++;
    gLastWrittenSector %= NUM_SECTORS_PER_SLOT;
    gSaveCounter++;
    gIncrementalSectorId = 0;
    gDamagedSaveSectors = 0;
    return 0;
}

static u32 RestoreSaveBackupVars(const struct SaveSectorLocation *locations)
{
    gReadWriteSector = &gSaveDataBuffer;
    gLastKnownGoodSector = gLastWrittenSector;
    gLastSaveCounter = gSaveCounter;
    gIncrementalSectorId = 0;
    gDamagedSaveSectors = 0;
    return 0;
}

static u8 HandleWriteIncrementalSector(u16 numSectors, const struct SaveSectorLocation *locations)
{
    u8 status;

    if (gIncrementalSectorId < numSectors - 1)
    {
        status = SAVE_STATUS_OK;
        HandleWriteSector(gIncrementalSectorId, locations);
        gIncrementalSectorId++;
        if (gDamagedSaveSectors)
        {
            status = SAVE_STATUS_ERROR;
            gLastWrittenSector = gLastKnownGoodSector;
            gSaveCounter = gLastSaveCounter;
        }
    }
    else
    {
        // Exceeded max sector, finished
        status = SAVE_STATUS_ERROR;
    }

    return status;
}

static u8 HandleReplaceSectorAndVerify(u16 sectorId, const struct SaveSectorLocation *locations)
{
    u8 status = SAVE_STATUS_OK;

    HandleReplaceSector(sectorId - 1, locations);

    if (gDamagedSaveSectors)
    {
        status = SAVE_STATUS_ERROR;
        gLastWrittenSector = gLastKnownGoodSector;
        gSaveCounter = gLastSaveCounter;
    }
    return status;
}

// Similar to HandleWriteSector, but fully erases the sector first, and skips writing the first signature byte
static u8 HandleReplaceSector(u16 sectorId, const struct SaveSectorLocation *locations)
{
    u16 i;
    u16 sector;
    u8 status;

    // Adjust sector id for current save slot
    sector = sectorId + gLastWrittenSector;
    sector %= NUM_SECTORS_PER_SLOT;
    sector += NUM_SECTORS_PER_SLOT * (gSaveCounter % NUM_SAVE_SLOTS);


    // Clear temp save sector.
    for (i = 0; i < SECTOR_SIZE; i++)
        ((u8 *)gReadWriteSector)[i] = 0;

    // Set footer data
    gReadWriteSector->id = sectorId;
    gReadWriteSector->signature = SECTOR_SIGNATURE;
    gReadWriteSector->counter = gSaveCounter;

    // Prepare sector payload. SaveBlock2 contains the fixed PC satellite.
    PrepareSaveSectorData(sectorId, locations);

    CopyFromSaveBlock3(sectorId, gReadWriteSector);

    gReadWriteSector->checksum = CalculateSaveSectorChecksum(sectorId, locations);

    // Erase old save data
    EraseFlashSector(sector);

    status = SAVE_STATUS_OK;

    // Write new save data up to signature field
    for (i = 0; i < SECTOR_SIGNATURE_OFFSET; i++)
    {
        if (ProgramFlashByte(sector, i, ((u8 *)gReadWriteSector)[i]))
        {
            status = SAVE_STATUS_ERROR;
            break;
        }
    }

    if (status == SAVE_STATUS_ERROR)
    {
        // Writing save data failed
        SetDamagedSectorBits(ENABLE, sector);
        return SAVE_STATUS_ERROR;
    }
    else
    {
        // Writing save data succeeded, write signature and counter
        status = SAVE_STATUS_OK;

        // Write signature (skipping the first byte) and counter fields.
        // The skipped signature byte is written by WriteSectorSignatureByte
        for (i = 0; i < SECTOR_SIZE - (SECTOR_SIGNATURE_OFFSET + 1); i++)
        {
            if (ProgramFlashByte(sector, SECTOR_SIGNATURE_OFFSET + 1 + i, ((u8 *)gReadWriteSector)[SECTOR_SIGNATURE_OFFSET + 1 + i]))
            {
                status = SAVE_STATUS_ERROR;
                break;
            }
        }

        if (status == SAVE_STATUS_ERROR)
        {
            // Writing signature/counter failed
            SetDamagedSectorBits(ENABLE, sector);
            return SAVE_STATUS_ERROR;
        }
        else
        {
            // Succeeded
            SetDamagedSectorBits(DISABLE, sector);
            return SAVE_STATUS_OK;
        }
    }
}



static u8 CopySectorSignatureByte(u16 sectorId, const struct SaveSectorLocation *locations)
{
    // Adjust sector id for current save slot
    u16 sector = sectorId + gLastWrittenSector - 1;
    sector %= NUM_SECTORS_PER_SLOT;
    sector += NUM_SECTORS_PER_SLOT * (gSaveCounter % NUM_SAVE_SLOTS);

    // Copy just the first byte of the signature field from the read/write buffer
    if (ProgramFlashByte(sector, SECTOR_SIGNATURE_OFFSET, ((u8 *)gReadWriteSector)[SECTOR_SIGNATURE_OFFSET]))
    {
        // Sector is damaged, so enable the bit in gDamagedSaveSectors and restore the last written sector and save counter.
        SetDamagedSectorBits(ENABLE, sector);
        gLastWrittenSector = gLastKnownGoodSector;
        gSaveCounter = gLastSaveCounter;
        return SAVE_STATUS_ERROR;
    }
    else
    {
        // Succeeded
        SetDamagedSectorBits(DISABLE, sector);
        return SAVE_STATUS_OK;
    }
}

static u8 WriteSectorSignatureByte(u16 sectorId, const struct SaveSectorLocation *locations)
{
    // Adjust sector id for current save slot
    u16 sector = sectorId + gLastWrittenSector - 1;
    sector %= NUM_SECTORS_PER_SLOT;
    sector += NUM_SECTORS_PER_SLOT * (gSaveCounter % NUM_SAVE_SLOTS);

    // Write just the first byte of the signature field, which was skipped by HandleReplaceSector
    if (ProgramFlashByte(sector, SECTOR_SIGNATURE_OFFSET, SECTOR_SIGNATURE & 0xFF))
    {
        // Sector is damaged, so enable the bit in gDamagedSaveSectors and restore the last written sector and save counter.
        SetDamagedSectorBits(ENABLE, sector);
        gLastWrittenSector = gLastKnownGoodSector;
        gSaveCounter = gLastSaveCounter;
        return SAVE_STATUS_ERROR;
    }
    else
    {
        // Succeeded
        SetDamagedSectorBits(DISABLE, sector);
        return SAVE_STATUS_OK;
    }
}

static u8 TryLoadSaveSlot(u16 sectorId, struct SaveSectorLocation *locations)
{
    u8 status;
    gReadWriteSector = &gSaveDataBuffer;
    if (sectorId != FULL_SAVE_SLOT)
    {
        // This function may not be used with a specific sector id
        status = SAVE_STATUS_ERROR;
    }
    else
    {
        status = GetSaveValidStatus(locations);
        CopySaveSlotData(FULL_SAVE_SLOT, locations);
    }

    return status;
}

// sectorId arg is ignored, this always reads the full save slot
static u8 CopySaveSlotData(u16 sectorId, struct SaveSectorLocation *locations)
{
    u16 i;
    u16 checksum;
    u16 slotOffset = NUM_SECTORS_PER_SLOT * (gSaveCounter % NUM_SAVE_SLOTS);
    u16 id;

#if IS_FRLG
    struct JohtoDaycareSave johtoDaycare = {0};
#endif
    sMagicBoxV2Loaded = MagicBoxV2IsSlot(slotOffset);

    for (i = 0; i < NUM_SECTORS_PER_SLOT; i++)
    {
        ReadFlashSector(i + slotOffset, gReadWriteSector);

        id = gReadWriteSector->id;
        if (id >= NUM_SECTORS_PER_SLOT)
            continue;
        if (id == 0)
            gLastWrittenSector = i;

        checksum = CalculateChecksum(
            gReadWriteSector->data,
            (id == SECTOR_ID_SAVEBLOCK2
              || (sMagicBoxV2Loaded
               && id >= SECTOR_ID_SAVEBLOCK1_START
               && id <= SECTOR_ID_SAVEBLOCK1_END))
                ? SECTOR_DATA_SIZE : locations[id].size);

        // Only copy data for sectors whose signature and checksum fields are correct
        if (gReadWriteSector->signature == SECTOR_SIGNATURE && gReadWriteSector->checksum == checksum)
        {
            u16 j;

            if (id == SECTOR_ID_SAVEBLOCK2)
            {
                u32 storageOffset = sMagicBoxV2Loaded
                    ? MBV2_SB2_STREAM_START : PKMN_STORAGE_SB2_SOURCE_OFFSET;
                u32 packedSize = sMagicBoxV2Loaded ? PKMN_STORAGE_PACKED_SIZE : 46171;
                u32 remaining = 0;

                // Runtime-only SaveBlock2 tail must never receive the PC satellite.
                memset((u8 *)locations[id].data + PKMN_STORAGE_SB2_ANCHOR,
                       0,
                       locations[id].size - PKMN_STORAGE_SB2_ANCHOR);

                memcpy(locations[id].data,
                       gReadWriteSector->data,
                       PKMN_STORAGE_SB2_ANCHOR);

                if (packedSize > storageOffset)
                    remaining = packedSize - storageOffset;

                if (remaining > PKMN_STORAGE_SB2_SIZE)
                    remaining = PKMN_STORAGE_SB2_SIZE;

                if (remaining != 0)
                {
                    memcpy((u8 *)gPokemonStoragePtr + storageOffset,
                           gReadWriteSector->data + PKMN_STORAGE_SB2_ANCHOR,
                           remaining);
                }
            }
            else
            {
                for (j = 0; j < locations[id].size; j++)
                    ((u8 *)locations[id].data)[j] = gReadWriteSector->data[j];

                if (sMagicBoxV2Loaded
                 && id >= SECTOR_ID_SAVEBLOCK1_START
                 && id <= SECTOR_ID_SAVEBLOCK1_END)
                    MagicBoxV2ReadSaveBlock1Satellite(id, gReadWriteSector->data, locations);
            }

            CopyToSaveBlock3(id, gReadWriteSector);
#if IS_FRLG
            TransferJohtoDaycareSector(id, gReadWriteSector, &johtoDaycare, FALSE);
#endif
        }
    }

#if IS_FRLG
    UnpackJohtoDaycare(&johtoDaycare);
#endif
    return SAVE_STATUS_OK;
}

static u8 GetSaveValidStatus(const struct SaveSectorLocation *locations)
{
    u16 i;
    u16 checksum;
    u32 saveSlot1Counter = 0;
    u32 saveSlot2Counter = 0;
    u32 validSectorFlags = 0;
    bool8 signatureValid = FALSE;
    u8 saveSlot1Status;
    u8 saveSlot2Status;

    bool8 slot1V2 = MagicBoxV2IsSlot(0);
    bool8 slot2V2 = MagicBoxV2IsSlot(NUM_SECTORS_PER_SLOT);
#if IS_FRLG
    struct JohtoDaycareSave johtoDaycare = {0};
#endif

    // Check save slot 1
    for (i = 0; i < NUM_SECTORS_PER_SLOT; i++)
    {
        ReadFlashSector(i, gReadWriteSector);
        if (gReadWriteSector->signature == SECTOR_SIGNATURE
         && gReadWriteSector->id < NUM_SECTORS_PER_SLOT)
        {
            signatureValid = TRUE;
            checksum = CalculateChecksum(
                gReadWriteSector->data,
                (gReadWriteSector->id == SECTOR_ID_SAVEBLOCK2
                  || (slot1V2
                   && gReadWriteSector->id >= SECTOR_ID_SAVEBLOCK1_START
                   && gReadWriteSector->id <= SECTOR_ID_SAVEBLOCK1_END))
                    ? SECTOR_DATA_SIZE
                    : locations[gReadWriteSector->id].size);
            if (gReadWriteSector->checksum == checksum)
            {
                saveSlot1Counter = gReadWriteSector->counter;
                validSectorFlags |= 1 << gReadWriteSector->id;
#if IS_FRLG
                if (slot1V2)
                    TransferJohtoDaycareSector(gReadWriteSector->id, gReadWriteSector, &johtoDaycare, FALSE);
#endif
            }
        }
    }

#if IS_FRLG
    if (IsJohtoDaycareSaveCorrupt(&johtoDaycare))
        validSectorFlags &= ~(1 << (NUM_SECTORS_PER_SLOT - 1));
    memset(&johtoDaycare, 0, sizeof(johtoDaycare));
#endif
    if (signatureValid)
    {
        if (validSectorFlags == (1 << NUM_SECTORS_PER_SLOT) - 1)
            saveSlot1Status = SAVE_STATUS_OK;
        else
            saveSlot1Status = SAVE_STATUS_ERROR;
    }
    else
    {
        // No sectors in slot 1 have the correct signature, treat it as empty
        saveSlot1Status = SAVE_STATUS_EMPTY;
    }

    validSectorFlags = 0;
    signatureValid = FALSE;

    // Check save slot 2
    for (i = 0; i < NUM_SECTORS_PER_SLOT; i++)
    {
        ReadFlashSector(i + NUM_SECTORS_PER_SLOT, gReadWriteSector);
        if (gReadWriteSector->signature == SECTOR_SIGNATURE
         && gReadWriteSector->id < NUM_SECTORS_PER_SLOT)
        {
            signatureValid = TRUE;
            checksum = CalculateChecksum(
                gReadWriteSector->data,
                (gReadWriteSector->id == SECTOR_ID_SAVEBLOCK2
                  || (slot2V2
                   && gReadWriteSector->id >= SECTOR_ID_SAVEBLOCK1_START
                   && gReadWriteSector->id <= SECTOR_ID_SAVEBLOCK1_END))
                    ? SECTOR_DATA_SIZE
                    : locations[gReadWriteSector->id].size);
            if (gReadWriteSector->checksum == checksum)
            {
                saveSlot2Counter = gReadWriteSector->counter;
                validSectorFlags |= 1 << gReadWriteSector->id;
#if IS_FRLG
                if (slot2V2)
                    TransferJohtoDaycareSector(gReadWriteSector->id, gReadWriteSector, &johtoDaycare, FALSE);
#endif
            }
        }
    }

#if IS_FRLG
    if (IsJohtoDaycareSaveCorrupt(&johtoDaycare))
        validSectorFlags &= ~(1 << (NUM_SECTORS_PER_SLOT - 1));
#endif
    if (signatureValid)
    {
        if (validSectorFlags == (1 << NUM_SECTORS_PER_SLOT) - 1)
            saveSlot2Status = SAVE_STATUS_OK;
        else
            saveSlot2Status = SAVE_STATUS_ERROR;
    }
    else
    {
        // No sectors in slot 2 have the correct signature, treat it as empty.
        saveSlot2Status = SAVE_STATUS_EMPTY;
    }

    if (saveSlot1Status == SAVE_STATUS_OK && saveSlot2Status == SAVE_STATUS_OK)
    {
        if ((saveSlot1Counter == -1 && saveSlot2Counter ==  0)
         || (saveSlot1Counter ==  0 && saveSlot2Counter == -1))
        {
            if ((unsigned)(saveSlot1Counter + 1) < (unsigned)(saveSlot2Counter + 1))
                gSaveCounter = saveSlot2Counter;
            else
                gSaveCounter = saveSlot1Counter;
        }
        else
        {
            if (saveSlot1Counter < saveSlot2Counter)
                gSaveCounter = saveSlot2Counter;
            else
                gSaveCounter = saveSlot1Counter;
        }
        return SAVE_STATUS_OK;
    }

    // One or both save slots are not OK

    if (saveSlot1Status == SAVE_STATUS_OK)
    {
        gSaveCounter = saveSlot1Counter;
        if (saveSlot2Status == SAVE_STATUS_ERROR)
            return SAVE_STATUS_ERROR; // Slot 2 errored
        return SAVE_STATUS_OK; // Slot 1 is OK, slot 2 is empty
    }

    if (saveSlot2Status == SAVE_STATUS_OK)
    {
        gSaveCounter = saveSlot2Counter;
        if (saveSlot1Status == SAVE_STATUS_ERROR)
            return SAVE_STATUS_ERROR; // Slot 1 errored
        return SAVE_STATUS_OK; // Slot 2 is OK, slot 1 is empty
    }

    // Neither slot is OK, check if both are empty
    if (saveSlot1Status == SAVE_STATUS_EMPTY
     && saveSlot2Status == SAVE_STATUS_EMPTY)
    {
        gSaveCounter = 0;
        gLastWrittenSector = 0;
        return SAVE_STATUS_EMPTY;
    }

    // Both slots errored
    gSaveCounter = 0;
    gLastWrittenSector = 0;
    return SAVE_STATUS_CORRUPT;
}

static u8 TryLoadSaveSector(u8 sectorId, u8 *data, u16 size)
{
    u16 i;
    struct SaveSector *sector = &gSaveDataBuffer;
    ReadFlashSector(sectorId, sector);
    if (sector->signature == SECTOR_SIGNATURE)
    {
        u16 checksum = CalculateChecksum(sector->data, size);
        if (sector->id == checksum)
        {
            // Signature and checksum are correct, copy data
            for (i = 0; i < size; i++)
                data[i] = sector->data[i];
            return SAVE_STATUS_OK;
        }
        else
        {
            // Incorrect checksum
            return SAVE_STATUS_CORRUPT;
        }
    }
    else
    {
        // Incorrect signature value
        return SAVE_STATUS_EMPTY;
    }
}

// Return value always ignored
static bool8 ReadFlashSector(u8 sectorId, struct SaveSector *sector)
{
    ReadFlash(sectorId, 0, sector->data, SECTOR_SIZE);
    return TRUE;
}

static u16 CalculateChecksum(void *data, u16 size)
{
    u16 i;
    u32 checksum = 0;

    for (i = 0; i < (size / 4); i++)
    {
        checksum += *((u32 *)data);
        data += sizeof(u32);
    }

    return ((checksum >> 16) + checksum);
}

static void UpdateSaveAddresses(void)
{
    int i = SECTOR_ID_SAVEBLOCK2;
    gRamSaveSectorLocations[i].data = (void *)(gSaveBlock2Ptr) + sSaveSlotLayout[i].offset;
    gRamSaveSectorLocations[i].size = sSaveSlotLayout[i].size;

    for (i = SECTOR_ID_SAVEBLOCK1_START; i <= SECTOR_ID_SAVEBLOCK1_END; i++)
    {
        gRamSaveSectorLocations[i].data = (void *)(gSaveBlock1Ptr) + sSaveSlotLayout[i].offset;
        gRamSaveSectorLocations[i].size = sSaveSlotLayout[i].size;
    }

    for (; i <= SECTOR_ID_PKMN_STORAGE_END; i++) //setting i to SECTOR_ID_PKMN_STORAGE_START does not match
    {
        gRamSaveSectorLocations[i].data = (void *)(gPokemonStoragePtr) + sSaveSlotLayout[i].offset;
        gRamSaveSectorLocations[i].size = sSaveSlotLayout[i].size;
    }
}

static u8 WritePokemonStorageExtensionSector(u8 sectorId, u32 storageOffset, u16 size)
{
    u8 *buffer = (u8 *)&gSaveDataBuffer;

    if (size > PKMN_STORAGE_EXT_SECTOR_SIZE)
        return SAVE_STATUS_ERROR;

    memset(buffer, 0, SECTOR_SIZE);
    *(u32 *)buffer = SPECIAL_SECTOR_SENTINEL;

    PackPokemonStorageRange(
        buffer + sizeof(u32),
        storageOffset,
        size);

    if (ProgramFlashSectorAndVerify(sectorId, buffer))
    {
        SetDamagedSectorBits(ENABLE, sectorId);
        return SAVE_STATUS_ERROR;
    }

    SetDamagedSectorBits(DISABLE, sectorId);
    return SAVE_STATUS_OK;
}

static u8 ReadPokemonStorageExtensionSector(u8 sectorId, u8 *dst, u16 size)
{
    u8 *buffer = (u8 *)&gSaveDataBuffer;

    if (size > PKMN_STORAGE_EXT_SECTOR_SIZE)
        return SAVE_STATUS_ERROR;

    ReadFlashSector(sectorId, &gSaveDataBuffer);

    if (*(u32 *)buffer != SPECIAL_SECTOR_SENTINEL)
        return SAVE_STATUS_ERROR;

    memcpy(dst, buffer + sizeof(u32), size);
    return SAVE_STATUS_OK;
}

static u8 SavePokemonStorageExtension(void)
{
    u32 storageOffset = PKMN_STORAGE_BASE_SIZE;
    u32 remaining = PKMN_STORAGE_PACKED_SIZE - storageOffset;
    u16 size;

    // Sector 30.
    size = min(remaining, PKMN_STORAGE_EXT_SECTOR_SIZE);
    if (WritePokemonStorageExtensionSector(
            SECTOR_ID_TRAINER_HILL,
            storageOffset,
            size) != SAVE_STATUS_OK)
        return SAVE_STATUS_ERROR;

    storageOffset += size;
    remaining -= size;

    // Sector 31. Anything beyond this belongs to the SaveBlock2 satellite.
    size = min(remaining, PKMN_STORAGE_EXT_SECTOR_SIZE);
    if (size != 0)
    {
        if (WritePokemonStorageExtensionSector(
                SECTOR_ID_RECORDED_BATTLE,
                storageOffset,
                size) != SAVE_STATUS_OK)
            return SAVE_STATUS_ERROR;
    }

    return SAVE_STATUS_OK;
}

static u8 LoadPokemonStorageExtension(void)
{
    u8 *dst = (u8 *)gPokemonStoragePtr + PKMN_STORAGE_BASE_SIZE;
    u32 remaining = PKMN_STORAGE_PACKED_SIZE - PKMN_STORAGE_BASE_SIZE;
    u16 size;

    // Sector 30.
    size = min(remaining, PKMN_STORAGE_EXT_SECTOR_SIZE);
    if (ReadPokemonStorageExtensionSector(
            SECTOR_ID_TRAINER_HILL,
            dst,
            size) != SAVE_STATUS_OK)
        return SAVE_STATUS_ERROR;

    dst += size;
    remaining -= size;

    // Sector 31. The remaining tail was already loaded
    // from the SaveBlock2 satellite by CopySaveSlotData().
    size = min(remaining, PKMN_STORAGE_EXT_SECTOR_SIZE);
    if (size != 0)
    {
        if (ReadPokemonStorageExtensionSector(
                SECTOR_ID_RECORDED_BATTLE,
                dst,
                size) != SAVE_STATUS_OK)
            return SAVE_STATUS_ERROR;
    }

    return SAVE_STATUS_OK;
}

u8 HandleSavingData(u8 saveType)
{
    u8 i;
    u32 *backupVar = gTrainerHillVBlankCounter;

    gTrainerHillVBlankCounter = NULL;
    UpdateSaveAddresses();
    switch (saveType)
    {
    case SAVE_HALL_OF_FAME_ERASE_BEFORE:
        // Unused. Erases the special save sectors (HOF, Trainer Hill, Recorded Battle)
        // before overwriting HOF.
        for (i = SECTOR_ID_HOF_1; i < SECTORS_COUNT; i++)
            EraseFlashSector(i);
        // fallthrough
    case SAVE_HALL_OF_FAME:
        if (GetGameStat(GAME_STAT_ENTERED_HOF) < 999)
            IncrementGameStat(GAME_STAT_ENTERED_HOF);

        // Write the full save slot first
        CopyPartyAndObjectsToSave();
        WriteSaveSectorOrSlot(FULL_SAVE_SLOT, gRamSaveSectorLocations);
        SavePokemonStorageExtension();

        // Save the Hall of Fame
        if (gHoFSaveBuffer != NULL)
        {
            u8 *tempAddr = (void *) gHoFSaveBuffer;
            HandleWriteSectorNBytes(SECTOR_ID_HOF_1, tempAddr, SECTOR_DATA_SIZE);
            HandleWriteSectorNBytes(SECTOR_ID_HOF_2, tempAddr + SECTOR_DATA_SIZE, SECTOR_DATA_SIZE);
        }
        break;
    case SAVE_NORMAL:
    default:
        CopyPartyAndObjectsToSave();
        WriteSaveSectorOrSlot(FULL_SAVE_SLOT, gRamSaveSectorLocations);
        SavePokemonStorageExtension();
        break;
    case SAVE_LINK:
    case SAVE_EREADER:
        // V2 satellites live in SB1: partial SB1-only saves are unsafe.
        CopyPartyAndObjectsToSave();
        WriteSaveSectorOrSlot(FULL_SAVE_SLOT, gRamSaveSectorLocations);
        SavePokemonStorageExtension();
        break;
    case SAVE_OVERWRITE_DIFFERENT_FILE:
        // Erase Hall of Fame
        for (i = SECTOR_ID_HOF_1; i < SECTORS_COUNT; i++)
            EraseFlashSector(i);

        // Overwrite save slot
        CopyPartyAndObjectsToSave();
        WriteSaveSectorOrSlot(FULL_SAVE_SLOT, gRamSaveSectorLocations);
        SavePokemonStorageExtension();
        break;
    }
    gTrainerHillVBlankCounter = backupVar;
    return 0;
}

u8 TrySavingData(u8 saveType)
{
    if (IsBugContestActive() || gFlashMemoryPresent != TRUE)
    {
        gSaveAttemptStatus = SAVE_STATUS_ERROR;
        return SAVE_STATUS_ERROR;
    }

    HandleSavingData(saveType);
    if (!gDamagedSaveSectors)
    {
        gSaveAttemptStatus = SAVE_STATUS_OK;
        return SAVE_STATUS_OK;
    }
    else
    {
        DoSaveFailedScreen(saveType);
        gSaveAttemptStatus = SAVE_STATUS_ERROR;
        return SAVE_STATUS_ERROR;
    }
}

bool8 LinkFullSave_Init(void)
{
    if (gFlashMemoryPresent != TRUE)
        return TRUE;
    UpdateSaveAddresses();
    CopyPartyAndObjectsToSave();
    RestoreSaveBackupVarsAndIncrement(gRamSaveSectorLocations);
    return FALSE;
}

bool8 LinkFullSave_WriteSector(void)
{
    u8 status = HandleWriteIncrementalSector(NUM_SECTORS_PER_SLOT, gRamSaveSectorLocations);
    if (gDamagedSaveSectors)
        DoSaveFailedScreen(SAVE_NORMAL);

    // In this case "error" either means that an actual error was encountered
    // or that the given max sector has been reached (meaning it has finished successfully).
    // If there was an actual error the save failed screen above will also be shown.
    if (status == SAVE_STATUS_ERROR)
        return TRUE;
    else
        return FALSE;
}

bool8 LinkFullSave_ReplaceLastSector(void)
{
    HandleReplaceSectorAndVerify(NUM_SECTORS_PER_SLOT, gRamSaveSectorLocations);
    if (gDamagedSaveSectors)
        DoSaveFailedScreen(SAVE_NORMAL);
    return FALSE;
}

bool8 LinkFullSave_SetLastSectorSignature(void)
{
    CopySectorSignatureByte(NUM_SECTORS_PER_SLOT, gRamSaveSectorLocations);
    if (gDamagedSaveSectors)
        DoSaveFailedScreen(SAVE_NORMAL);
    return FALSE;
}

bool8 WriteSaveBlock2(void)
{
    if (gFlashMemoryPresent != TRUE)
        return TRUE;

    UpdateSaveAddresses();
    CopyPartyAndObjectsToSave();
    RestoreSaveBackupVars(gRamSaveSectorLocations);

    // Because RestoreSaveBackupVars is called immediately prior, gIncrementalSectorId will always be 0 below,
    // so this function only saves the first sector (SECTOR_ID_SAVEBLOCK2)
    HandleReplaceSectorAndVerify(gIncrementalSectorId + 1, gRamSaveSectorLocations);
    return FALSE;
}

// Used in conjunction with WriteSaveBlock2 to write both for certain link saves.
// This will be called repeatedly in a task, writing each sector of SaveBlock1 incrementally.
// It returns TRUE when finished.
bool8 WriteSaveBlock1Sector(void)
{
    bool32 finished = FALSE;
    u16 sectorId = ++gIncrementalSectorId; // Because WriteSaveBlock2 will have been called prior, this will be SECTOR_ID_SAVEBLOCK1_START
    if (sectorId <= SECTOR_ID_SAVEBLOCK1_END)
    {
        // Write a single sector of SaveBlock1
        HandleReplaceSectorAndVerify(gIncrementalSectorId + 1, gRamSaveSectorLocations);
        WriteSectorSignatureByte(sectorId, gRamSaveSectorLocations);
    }
    else
    {
        // Beyond SaveBlock1, don't write the sector.
        // Does write 1 byte of the next sector's signature field, but as these
        // are the same for all valid sectors it doesn't matter.
        WriteSectorSignatureByte(sectorId, gRamSaveSectorLocations);
        finished = TRUE;
    }

    if (gDamagedSaveSectors)
        DoSaveFailedScreen(SAVE_LINK);

    return finished;
}

u8 LoadGameSave(u8 saveType)
{
    u8 status;

    if (gFlashMemoryPresent != TRUE)
    {
        gSaveFileStatus = SAVE_STATUS_NO_FLASH;
        return SAVE_STATUS_ERROR;
    }

    UpdateSaveAddresses();
    switch (saveType)
    {
    case SAVE_NORMAL:
    default:
        status = TryLoadSaveSlot(FULL_SAVE_SLOT, gRamSaveSectorLocations);

        if (status == SAVE_STATUS_OK)
        {
            if (LoadPokemonStorageExtension() != SAVE_STATUS_OK)
                status = SAVE_STATUS_ERROR;
            else
            {
                if (!sMagicBoxV2Loaded)
                    MagicBoxV2MigrateV1PackedData();
                UnpackPokemonStorageInPlace();
            }
        }

        CopyPartyAndObjectsFromSave();
        gSaveFileStatus = status;
        gGameContinueCallback = NULL;
        break;
    case SAVE_HALL_OF_FAME:
        if (gHoFSaveBuffer != NULL)
        {
            u8 *hofData = (u8 *) gHoFSaveBuffer;
            status = TryLoadSaveSector(SECTOR_ID_HOF_1, hofData, SECTOR_DATA_SIZE);
            if (status == SAVE_STATUS_OK)
                status = TryLoadSaveSector(SECTOR_ID_HOF_2, &hofData[SECTOR_DATA_SIZE], SECTOR_DATA_SIZE);
        }
        else
        {
            status = SAVE_STATUS_ERROR;
        }
        break;
    }

    return status;
}

u16 GetSaveBlocksPointersBaseOffset(void)
{
    u16 i, slotOffset;
    struct SaveSector *sector;

    sector = gReadWriteSector = &gSaveDataBuffer;
    if (gFlashMemoryPresent != TRUE)
        return 0;
    UpdateSaveAddresses();
    GetSaveValidStatus(gRamSaveSectorLocations);
    slotOffset = NUM_SECTORS_PER_SLOT * (gSaveCounter % NUM_SAVE_SLOTS);
    for (i = 0; i < NUM_SECTORS_PER_SLOT; i++)
    {
        ReadFlashSector(i + slotOffset, gReadWriteSector);

        // Base offset for SaveBlock2 is calculated using the trainer id
        if (gReadWriteSector->id == SECTOR_ID_SAVEBLOCK2)
            return sector->data[offsetof(struct SaveBlock2, playerTrainerId[0])] +
                   sector->data[offsetof(struct SaveBlock2, playerTrainerId[1])] +
                   sector->data[offsetof(struct SaveBlock2, playerTrainerId[2])] +
                   sector->data[offsetof(struct SaveBlock2, playerTrainerId[3])];
    }
    return 0;
}

u32 TryReadSpecialSaveSector(u8 sector, u8 *dst)
{
    s32 i;
    s32 size;
    u8 *savData;

    if (sector != SECTOR_ID_TRAINER_HILL && sector != SECTOR_ID_RECORDED_BATTLE)
        return SAVE_STATUS_ERROR;

    ReadFlash(sector, 0, (u8 *)&gSaveDataBuffer, SECTOR_SIZE);
    if (*(u32 *)(&gSaveDataBuffer.data[0]) != SPECIAL_SECTOR_SENTINEL)
        return SAVE_STATUS_ERROR;

    // Copies whole save sector except u32 counter
    i = 0;
    size = SECTOR_COUNTER_OFFSET - 1;
    savData = &gSaveDataBuffer.data[4]; // data[4] to skip past SPECIAL_SECTOR_SENTINEL
    for (; i <= size; i++)
        dst[i] = savData[i];
    return SAVE_STATUS_OK;
}

u32 TryWriteSpecialSaveSector(u8 sector, u8 *src)
{
    s32 i;
    s32 size;
    u8 *savData;
    void *savDataBuffer;

    if (sector != SECTOR_ID_TRAINER_HILL && sector != SECTOR_ID_RECORDED_BATTLE)
        return SAVE_STATUS_ERROR;

    savDataBuffer = &gSaveDataBuffer;
    *(u32 *)(savDataBuffer) = SPECIAL_SECTOR_SENTINEL;

    // Copies whole save sector except u32 counter
    i = 0;
    size = SECTOR_COUNTER_OFFSET - 1;
    savData = &gSaveDataBuffer.data[4]; // data[4] to skip past SPECIAL_SECTOR_SENTINEL
    for (; i <= size; i++)
        savData[i] = src[i];
    if (ProgramFlashSectorAndVerify(sector, savDataBuffer) != 0)
        return SAVE_STATUS_ERROR;
    return SAVE_STATUS_OK;
}

#define tState         data[0]
#define tTimer         data[1]
#define tInBattleTower data[2]

// Note that this is very different from TrySavingData(SAVE_LINK).
// Most notably it does save the PC data.
void Task_LinkFullSave(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    switch (tState)
    {
    case 0:
        gSoftResetDisabled = TRUE;
        tState = 1;
        break;
    case 1:
        SetLinkStandbyCallback();
        tState = 2;
        break;
    case 2:
        if (IsLinkTaskFinished())
        {
            if (!tInBattleTower)
                SaveMapView();
            tState = 3;
        }
        break;
    case 3:
        if (!tInBattleTower)
            SetContinueGameWarpStatusToDynamicWarp();
        LinkFullSave_Init();
        tState = 4;
        break;
    case 4:
        if (++tTimer == 5)
        {
            tTimer = 0;
            tState = 5;
        }
        break;
    case 5:
        if (LinkFullSave_WriteSector())
            tState = 6;
        else
            tState = 4; // Not finished, delay again
        break;
    case 6:
        LinkFullSave_ReplaceLastSector();
        tState = 7;
        break;
    case 7:
        if (!tInBattleTower)
            ClearContinueGameWarpStatus2();
        SetLinkStandbyCallback();
        tState = 8;
        break;
    case 8:
        if (IsLinkTaskFinished())
        {
            LinkFullSave_SetLastSectorSignature();
            tState = 9;
        }
        break;
    case 9:
        SetLinkStandbyCallback();
        tState = 10;
        break;
    case 10:
        if (IsLinkTaskFinished())
            tState++;
        break;
    case 11:
        if (++tTimer > 5)
        {
            gSoftResetDisabled = FALSE;
            DestroyTask(taskId);
        }
        break;
    }
}

static u32 SaveBlock3Size(u32 sectorId)
{
    s32 begin = sectorId * SAVE_BLOCK_3_CHUNK_SIZE;
    s32 end = (sectorId + 1) * SAVE_BLOCK_3_CHUNK_SIZE;
    return max(0, min(end, (s32)sizeof(gSaveblock3)) - begin);
}

static void CopyToSaveBlock3(u32 sectorId, struct SaveSector *sector)
{
    u32 size = SaveBlock3Size(sectorId);
    memcpy((u8 *)&gSaveblock3 + (sectorId * SAVE_BLOCK_3_CHUNK_SIZE), sector->saveBlock3Chunk, size);
}

static void CopyFromSaveBlock3(u32 sectorId, struct SaveSector *sector)
{
    u32 size = SaveBlock3Size(sectorId);
    memcpy(sector->saveBlock3Chunk, (u8 *)&gSaveblock3 + (sectorId * SAVE_BLOCK_3_CHUNK_SIZE), size);
#if IS_FRLG
    if (sectorId == SECTOR_ID_SAVEBLOCK1_END || sectorId == NUM_SECTORS_PER_SLOT - 1)
    {
        struct JohtoDaycareSave johtoDaycare;
        PackJohtoDaycare(&johtoDaycare);
        TransferJohtoDaycareSector(sectorId, sector, &johtoDaycare, TRUE);
    }
#endif
}
