#ifndef GUARD_FIELD_MOVE_H
#define GUARD_FIELD_MOVE_H

#include "global.h"
#include "item.h"
#include "party_menu.h"
#include "constants/field_move.h"

struct FieldMoveUnlock
{
   bool32 (*isUnlockedFunc)(enum FieldMove);
   const u8 *lockedMessage;
};

enum FieldMoveUnlockType
{
    CANT_UNLOCK,
    ALWAYS_UNLOCKED,
    BADGE_UNLOCK,
    FIELD_MOVE_UNLOCK_COUNT
};

// Tracks whether a field move is being used via a Pokémon or an item
enum {
    FIELD_MOVE_SOURCE_POKEMON,  // Field move is used via a Pokémon that knows/can learn the move
    FIELD_MOVE_SOURCE_ITEM,     // Field move is used via a key item (e.g., FLY_TOOL, CUT_TOOL)
};

// Set the source of the current field move operation
void SetFieldMoveSource(u8 source);

// Get the source of the current field move operation
u8 GetFieldMoveSource(void);

bool32 CanUseFieldMove(enum FieldMove fieldMove, bool32 doUnlockedCheck, u16 *idxPtr, u16 *speciesPtr);

// Check if Fly can be used (either via Pokémon or FLY_TOOL item)
static inline bool32 CanUseFly() {
    u16 slotId;
    bool32 res = CanUseFieldMove(FIELD_MOVE_FLY, TRUE, &slotId, NULL);
    gPartyMenu.slotId = (s8)slotId;
    return res;
}

// Check if Flash can be used (either via Pokémon or FLASH_TOOL item)
static inline bool32 CanUseFlash() {
    return CanUseFieldMove(FIELD_MOVE_FLASH, TRUE, NULL, NULL);
}

struct FieldMoveInfo
{
    bool32 (*fieldMoveFunc)(void);
    enum FieldMoveUnlockType unlockType:3;
    enum Move moveID:11;
    u32 partyMsgID:7;
    u32 arg:8;
    u32 hideIfLocked:1;
    u32 padding:3;
    enum Item hm;
    enum Item tool;
};

extern const struct FieldMoveInfo gFieldMoveInfo[];
extern const struct FieldMoveUnlock gFieldMoveUnlocks[];

static inline bool32 SetUpFieldMove(enum FieldMove fieldMove)
{
    return gFieldMoveInfo[fieldMove].fieldMoveFunc();
}

static inline bool32 IsFieldMoveUnlocked(enum FieldMove fieldMove)
{
    return gFieldMoveUnlocks[gFieldMoveInfo[fieldMove].unlockType].isUnlockedFunc(fieldMove);
}

static inline const u8 *FieldMove_GetLockedMessage(enum FieldMove fieldMove)
{
    return gFieldMoveUnlocks[gFieldMoveInfo[fieldMove].unlockType].lockedMessage;
}

static inline enum Move FieldMove_GetMoveId(enum FieldMove fieldMove)
{
    return gFieldMoveInfo[fieldMove].moveID;
}

static inline u32 FieldMove_GetPartyMsgID(enum FieldMove fieldMove)
{
    return gFieldMoveInfo[fieldMove].partyMsgID;
}

bool32 FieldMove_IsVisible(struct Pokemon *mon, enum FieldMove fieldMove);

static inline bool32 FieldMove_HaveHM(enum FieldMove fieldMove)
{
    if (gFieldMoveInfo[fieldMove].hm == ITEM_NONE) return FALSE;
    return CheckBagHasItem(gFieldMoveInfo[fieldMove].hm, 1);
}

static inline bool32 FieldMove_HaveTool(enum FieldMove fieldMove)
{
    if (gFieldMoveInfo[fieldMove].tool == ITEM_NONE) return FALSE;
    return CheckBagHasItem(gFieldMoveInfo[fieldMove].tool, 1);
}

#endif //GUARD_FIELD_MOVE_H
