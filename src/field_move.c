#include "global.h"
#include "braille_puzzles.h"
#include "event_data.h"
#include "event_scripts.h"
#include "field_move.h"
#include "field_weather.h"
#include "fldeff.h"
#include "fldeff_misc.h"
#include "item.h"
#include "item_use.h"
#include "link.h"
#include "menu_helpers.h"
#include "overworld.h"
#include "party_menu.h"
#include "script.h"
#include "strings.h"
#include "constants/field_move.h"
#include "constants/moves.h"
#include "constants/party_menu.h"
#include "constants/weather.h"

static u8 sFieldMoveSource = FIELD_MOVE_SOURCE_POKEMON;

static bool32 IsAlwaysFalse(enum FieldMove fieldMove)
{
    return FALSE;
}

static bool32 IsAlwaysTrue(enum FieldMove fieldMove)
{
    return TRUE;
}

static bool32 HasBadgeForFieldMove(enum FieldMove fieldMove)
{
    return FlagGet(gFieldMoveInfo[fieldMove].arg + FLAG_BADGE01_GET);
}

const struct FieldMoveUnlock gFieldMoveUnlocks[FIELD_MOVE_UNLOCK_COUNT] =
{
    [CANT_UNLOCK] =
    {
        .isUnlockedFunc = IsAlwaysFalse,
        .lockedMessage = gText_EmptyString2,
    },
    [ALWAYS_UNLOCKED] =
    {
        .isUnlockedFunc = IsAlwaysTrue,
        .lockedMessage = gText_EmptyString2,
    },
    [BADGE_UNLOCK] =
    {
        .isUnlockedFunc = HasBadgeForFieldMove,
        .lockedMessage = gText_CantUseUntilNewBadge,
    },
};

#define FLAG_TO_BADGE(flag) flag - FLAG_BADGE01_GET

const struct FieldMoveInfo gFieldMoveInfo[FIELD_MOVES_COUNT] =
{
    [FIELD_MOVE_CUT] =
    {
        .fieldMoveFunc = SetUpFieldMove_Cut,
        .unlockType = BADGE_UNLOCK,
        .moveID = MOVE_CUT,
        .partyMsgID = PARTY_MSG_NOTHING_TO_CUT,
        .arg = IS_FRLG ? FLAG_TO_BADGE(FLAG_BADGE02_GET) : FLAG_TO_BADGE(FLAG_BADGE01_GET),
        .hm = ITEM_HM_CUT,
        .tool = ITEM_CUT_TOOL,
    },

    [FIELD_MOVE_FLASH] =
    {
        .fieldMoveFunc = SetUpFieldMove_Flash,
        .unlockType = BADGE_UNLOCK,
        .moveID = MOVE_FLASH,
        .partyMsgID = PARTY_MSG_CANT_USE_HERE,
        .arg = IS_FRLG ? FLAG_TO_BADGE(FLAG_BADGE01_GET) : FLAG_TO_BADGE(FLAG_BADGE02_GET),
        .hm = ITEM_HM_FLASH,
        .tool = ITEM_FLASH_TOOL,
    },

    [FIELD_MOVE_ROCK_SMASH] =
    {
        .fieldMoveFunc = SetUpFieldMove_RockSmash,
        .unlockType = BADGE_UNLOCK,
        .moveID = MOVE_ROCK_SMASH,
        .partyMsgID = PARTY_MSG_CANT_USE_HERE,
        .arg = IS_FRLG ? FLAG_TO_BADGE(FLAG_BADGE06_GET) : FLAG_TO_BADGE(FLAG_BADGE03_GET),
        .hm = ITEM_HM_ROCK_SMASH,
        .tool = ITEM_ROCK_SMASH_TOOL,
    },

    [FIELD_MOVE_STRENGTH] =
    {
        .fieldMoveFunc = SetUpFieldMove_Strength,
        .unlockType = BADGE_UNLOCK,
        .moveID = MOVE_STRENGTH,
        .partyMsgID = PARTY_MSG_CANT_USE_HERE,
        .arg = FLAG_TO_BADGE(FLAG_BADGE04_GET),
        .hm = ITEM_HM_STRENGTH,
        .tool = ITEM_STRENGTH_TOOL,
    },

    [FIELD_MOVE_SURF] =
    {
        .fieldMoveFunc = SetUpFieldMove_Surf,
        .unlockType = BADGE_UNLOCK,
        .moveID = MOVE_SURF,
        .partyMsgID = PARTY_MSG_CANT_SURF_HERE,
        .arg = FLAG_TO_BADGE(FLAG_BADGE05_GET),
        .hm = ITEM_HM_SURF,
        .tool = ITEM_SURF_TOOL,
    },

    [FIELD_MOVE_FLY] =
    {
        .fieldMoveFunc = SetUpFieldMove_Fly,
        .unlockType = BADGE_UNLOCK,
        .moveID = MOVE_FLY,
        .partyMsgID = PARTY_MSG_CANT_USE_HERE,
        .arg = IS_FRLG ? FLAG_TO_BADGE(FLAG_BADGE03_GET) : FLAG_TO_BADGE(FLAG_BADGE06_GET),
        .hm = ITEM_HM_FLY,
        .tool = ITEM_FLY_TOOL,
    },

    [FIELD_MOVE_DIVE] =
    {
        .fieldMoveFunc = SetUpFieldMove_Dive,
        .unlockType = BADGE_UNLOCK,
        .moveID = MOVE_DIVE,
        .partyMsgID = PARTY_MSG_CANT_USE_HERE,
        .arg = FLAG_TO_BADGE(FLAG_BADGE07_GET),
        .hm = ITEM_HM_DIVE,
        .tool = ITEM_DIVE_TOOL,
    },

    [FIELD_MOVE_WATERFALL] =
    {
        .fieldMoveFunc = SetUpFieldMove_Waterfall,
        .unlockType = BADGE_UNLOCK,
        .moveID = MOVE_WATERFALL,
        .partyMsgID = PARTY_MSG_CANT_USE_HERE,
        .arg = IS_FRLG ? FLAG_TO_BADGE(FLAG_BADGE07_GET) : FLAG_TO_BADGE(FLAG_BADGE08_GET),
        .hm = ITEM_HM_WATERFALL,
        .tool = ITEM_WATERFALL_TOOL,
    },

    [FIELD_MOVE_TELEPORT] =
    {
        .fieldMoveFunc = SetUpFieldMove_Teleport,
        .unlockType = ALWAYS_UNLOCKED,
        .moveID = MOVE_TELEPORT,
        .partyMsgID = PARTY_MSG_CANT_USE_HERE,
    },

    [FIELD_MOVE_DIG] =
    {
        .fieldMoveFunc = SetUpFieldMove_Dig,
        .unlockType = ALWAYS_UNLOCKED,
        .moveID = MOVE_DIG,
        .partyMsgID = PARTY_MSG_CANT_USE_HERE,
        .hm = ITEM_TM_DIG,
    #if I_KEY_ESCAPE_ROPE >= GEN_8
        .tool = ITEM_ESCAPE_ROPE,
    #endif
    },

    [FIELD_MOVE_SECRET_POWER] =
    {
        .fieldMoveFunc = SetUpFieldMove_SecretPower,
        .unlockType = ALWAYS_UNLOCKED,
        .moveID = MOVE_SECRET_POWER,
        .partyMsgID = PARTY_MSG_CANT_USE_HERE,
        .hm = ITEM_TM_SECRET_POWER,
    },

    [FIELD_MOVE_MILK_DRINK] =
    {
        .fieldMoveFunc = SetUpFieldMove_SoftBoiled,
        .unlockType = ALWAYS_UNLOCKED,
        .moveID = MOVE_MILK_DRINK,
        .partyMsgID = PARTY_MSG_NOT_ENOUGH_HP,
    },

    [FIELD_MOVE_SOFT_BOILED] =
    {
        .fieldMoveFunc = SetUpFieldMove_SoftBoiled,
        .unlockType = ALWAYS_UNLOCKED,
        .moveID = MOVE_SOFT_BOILED,
        .partyMsgID = PARTY_MSG_NOT_ENOUGH_HP,
    },

    [FIELD_MOVE_SWEET_SCENT] =
    {
        .fieldMoveFunc = SetUpFieldMove_SweetScent,
        .unlockType = ALWAYS_UNLOCKED,
        .moveID = MOVE_SWEET_SCENT,
        .partyMsgID = PARTY_MSG_CANT_USE_HERE,
    },
    [FIELD_MOVE_ROCK_CLIMB] =
    {
        .fieldMoveFunc = SetUpFieldMove_RockClimb,
#if OW_ROCK_CLIMB_FIELD_MOVE
        .unlockType = ALWAYS_UNLOCKED,
#else
        .unlockType = CANT_UNLOCK,
#endif
        .moveID = MOVE_ROCK_CLIMB,
        .partyMsgID = PARTY_MSG_CANT_USE_HERE,
        .hideIfLocked = TRUE,
    },
    [FIELD_MOVE_DEFOG] =
    {
        .fieldMoveFunc = SetUpFieldMove_Defog,
#if OW_DEFOG_FIELD_MOVE
        .unlockType = ALWAYS_UNLOCKED,
#else
        .unlockType = CANT_UNLOCK,
#endif
        .moveID = MOVE_DEFOG,
        .partyMsgID = PARTY_MSG_CANT_USE_HERE,
        .hideIfLocked = TRUE,
    },
};

u8 GetFieldMoveSource(void)
{
    return sFieldMoveSource;
}

void SetFieldMoveSource(u8 source)
{
    sFieldMoveSource = source;
}

bool32 CanUseFieldMove(enum FieldMove fieldMove, bool32 doUnlockedCheck, u16 *idxPtr, u16 *speciesPtr) {
    u32 i;
    enum Species party[PARTY_SIZE];
    enum Move move = FieldMove_GetMoveId(fieldMove);

    // Check if the player has the required badge.
    if (doUnlockedCheck && !IsFieldMoveUnlocked(fieldMove))
        return FALSE;

    // Filter for eligible mon
    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        enum Species species = GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES);
        if (species && !GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_IS_EGG)) {
            party[i] = species;
        } else {
            party[i] = SPECIES_NONE;
        }
    }

    // 1. Check for Pokémon that already knows the move
    for (u32 i = 0; i < gPartiesCount[B_TRAINER_PLAYER]; i++)
    {
        if (party[i] != SPECIES_NONE && MonKnowsMove(&gParties[B_TRAINER_PLAYER][i], move)) {
            if (idxPtr) *idxPtr = i;
            if (speciesPtr) *speciesPtr = party[i];
            sFieldMoveSource = FIELD_MOVE_SOURCE_POKEMON;
            return TRUE;
        }
    }

    // 2. Check for Pokémon that can learn and HM is obtained
    if (FieldMove_HaveHM(fieldMove)) {
        for (i = 0; i < gPartiesCount[B_TRAINER_PLAYER]; i++)
        {
            if (party[i] != SPECIES_NONE && CanLearnTeachableMove(party[i], move))
            {
                if (idxPtr) *idxPtr = i;
                if (speciesPtr) *speciesPtr = party[i];
                sFieldMoveSource = FIELD_MOVE_SOURCE_POKEMON;
                return TRUE;
            }
        }
    }

    // 3. Check for tool
    if (FieldMove_HaveTool(fieldMove))
    {
        if (idxPtr) *idxPtr = PARTY_SIZE + 1;
        if (speciesPtr) *speciesPtr = SPECIES_NONE;
        sFieldMoveSource = FIELD_MOVE_SOURCE_ITEM;
        return TRUE; // Found the item
    }

    // If all checks fail, return FALSE.
    if (idxPtr) *idxPtr = PARTY_SIZE;
    if (speciesPtr) *speciesPtr = SPECIES_NONE;
    return FALSE;
}

// Check if a field move should be excluded from the party menu (because it has an item alternative)
bool32 FieldMove_IsVisible(struct Pokemon *mon, enum FieldMove fieldMove)
{
    if (!IsFieldMoveUnlocked(fieldMove)) return FALSE;
    if (MenuHelpers_IsLinkActive() == TRUE || InUnionRoom() == TRUE) return FALSE;

    switch (fieldMove) {
        case FIELD_MOVE_DEFOG:
            if (gWeather.currWeather != WEATHER_FOG_HORIZONTAL && gWeather.currWeather != WEATHER_FOG_DIAGONAL) return FALSE;
            break;
        case FIELD_MOVE_ROCK_SMASH:
            if (!ShouldDoBrailleRegirockEffect()) return FALSE;
            break;
        case FIELD_MOVE_CUT:
            if (!CanCut(mon)) return FALSE;
            break;
        case FIELD_MOVE_SWEET_SCENT:
            if (!CanSweetScent()) return FALSE;
            break;
        case FIELD_MOVE_MILK_DRINK:
        case FIELD_MOVE_SOFT_BOILED:
            u16 maxHp = GetMonData(mon, MON_DATA_MAX_HP);
            u16 hp = GetMonData(mon, MON_DATA_HP);
            if (hp <= maxHp / 5) return FALSE;
            break;
        case FIELD_MOVE_FLASH:
            if ((!gMapHeader.cave || FlagGet(FLAG_SYS_USE_FLASH)) && !ShouldDoBrailleRegisteelEffect()) return FALSE;
            break;
        case FIELD_MOVE_DIG:
            if (!CanUseDigOrEscapeRopeOnCurMap()) return FALSE;
            break;
        case FIELD_MOVE_TELEPORT:
            if (!Overworld_MapTypeAllowsTeleportAndFly(gMapHeader.mapType)) return FALSE;
            break;
        default:
            return FALSE;
    }
    enum Move move = FieldMove_GetMoveId(fieldMove);
    enum Species species = GetMonData(mon, MON_DATA_SPECIES);

    if (MonKnowsMove(mon, move) || (FieldMove_HaveHM(fieldMove) && CanLearnTeachableMove(species, move))) {
        return TRUE;
    }
    return FALSE;
}

void FieldCallback_Surf(void)
{
    ScriptContext_SetupScript(EventScript_UseSurf);
}
