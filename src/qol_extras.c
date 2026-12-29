// [QoL] The Tidal Isles and small helpers (docs/TIDAL_ISLES.md): the Box
// Link kit, the Egg helper, the Boss Tower and the Night Market's mystery
// box. Scripts: data/scripts/qol_extras.inc, dev_scripts/seika/tidal.py.
#include "global.h"
#include "battle_setup.h"
#include "data.h"
#include "event_data.h"
#include "item.h"
#include "party_menu.h"
#include "pokemon.h"
#include "qol_extras.h"
#include "qol_nuzlocke.h"
#include "qol_veiled.h"
#include "random.h"
#include "rtc.h"
#include "string_util.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/map_groups.h"
#include "constants/opponents.h"
#include "constants/region_map_sections.h"
#include "constants/species.h"

// ------------------------------------------------------------- the Box Link

// Saves from before the Box Link or Game Settings existed get them when they are loaded.
void QoL_GiveBoxLink(void)
{
    if (!CheckBagHasItem(ITEM_POKEMON_BOX_LINK, 1))
        AddBagItem(ITEM_POKEMON_BOX_LINK, 1);
    if (!CheckBagHasItem(ITEM_GAME_SETTINGS, 1))
        AddBagItem(ITEM_GAME_SETTINGS, 1);
}

// Special. VAR_RESULT: 0 fine, 1 Nuzlocke (no healing), 2 not here.
void QoL_BoxLinkCheck(void)
{
    if (gMapHeader.regionMapSectionId == MAPSEC_BATTLE_FRONTIER || gMapHeader.regionMapSectionId == MAPSEC_TRAINER_TOWER)
        gSpecialVar_Result = 2;
    else if (FlagGet(FLAG_QOL_NUZLOCKE))
        gSpecialVar_Result = 1;
    else
        gSpecialVar_Result = 0;
}

// ------------------------------------------------------------ the Egg helper

// Special. VAR_0x8004: party slot. VAR_RESULT: TRUE for an Egg, now ready
// for `special EggHatch`.
void QoL_ReadyEgg(void)
{
    u32 cycles = 0;
    struct Pokemon *mon;

    gSpecialVar_Result = FALSE;
    if (gSpecialVar_0x8004 >= PARTY_SIZE)
        return;
    mon = &gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004];
    if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE || !GetMonData(mon, MON_DATA_IS_EGG))
        return;
    SetMonData(mon, MON_DATA_FRIENDSHIP, &cycles);
    gSpecialVar_Result = TRUE;
}

// ------------------------------------------------------------ the Boss Tower

#define ROUNDS_PER_REGION 3

static const u16 sBosses[][8] =
{
    {TRAINER_LEADER_BROCK, TRAINER_LEADER_MISTY, TRAINER_LEADER_LT_SURGE, TRAINER_LEADER_ERIKA,
     TRAINER_LEADER_KOGA, TRAINER_LEADER_SABRINA, TRAINER_LEADER_BLAINE, TRAINER_LEADER_GIOVANNI},
    {TRAINER_ROXANNE_5, TRAINER_BRAWLY_5, TRAINER_WATTSON_5, TRAINER_FLANNERY_5,
     TRAINER_NORMAN_5, TRAINER_WINONA_5, TRAINER_JUAN_5, TRAINER_NONE},
    {TRAINER_SEIKA_LEADER_WICK, TRAINER_SEIKA_LEADER_SUMI, TRAINER_SEIKA_LEADER_KAYA, TRAINER_SEIKA_LEADER_TOBIN,
     TRAINER_SEIKA_LEADER_NAGI, TRAINER_SEIKA_LEADER_AYAME, TRAINER_SEIKA_LEADER_RIME, TRAINER_SEIKA_LEADER_TOMOE},
};

static EWRAM_DATA u8 sRushLevel = 0;      // 0: not in a Boss Tower battle
static EWRAM_DATA u8 sRushUsed = 0;       // leaders already met in this region
static EWRAM_DATA bool8 sRushWasBeaten = FALSE;

bool32 QoL_InBossTowerBattle(void)
{
    return sRushLevel != 0;
}

// Special. VAR_0x8004: round, from 0. Picks the boss: VAR_0x8005 becomes
// region * 8 + leader (24 for the Champion), STR_VAR_1 the name and
// STR_VAR_2 the round number.
void QoL_BossTowerPick(void)
{
    u32 round = gSpecialVar_0x8004;
    u32 region = round / ROUNDS_PER_REGION;
    u32 pick, trainerId;

    if (region >= ARRAY_COUNT(sBosses))
    {
        gSpecialVar_0x8005 = 24;
        trainerId = TRAINER_SEIKA_CHAMPION_SEIJI;
    }
    else
    {
        if (round % ROUNDS_PER_REGION == 0)
            sRushUsed = 0;
        do
        {
            pick = Random() % 8;
        } while (sBosses[region][pick] == TRAINER_NONE || (sRushUsed & (1 << pick)));
        sRushUsed |= 1 << pick;
        trainerId = sBosses[region][pick];
        gSpecialVar_0x8005 = region * 8 + pick;
    }
    sRushLevel = 70 + round;
    sRushWasBeaten = HasTrainerBeenFought(trainerId);
    gSpecialVar_0x8006 = trainerId;
    StringCopy(gStringVar1, GetTrainerNameFromId(trainerId));
    ConvertIntToDecimalStringN(gStringVar2, round + 1, STR_CONV_MODE_LEFT_ALIGN, 2);
}

// Special, after each battle: normal levels again, and the leader's own Gym
// or rematch keeps whatever state it had.
void QoL_BossTowerAfter(void)
{
    sRushLevel = 0;
    if (!sRushWasBeaten)
        ClearTrainerFlag(gSpecialVar_0x8006);
}

// The Champions' Cup (src/qol_veiled.c) borrows the tower's levels.
void QoL_CupSetLevel(u32 level)
{
    sRushLevel = level;
}

bool32 QoL_BossTowerActive(void)
{
    return sRushLevel != 0;
}

void QoL_BossTowerScaleParty(struct Pokemon *party)
{
    u32 i;

    if (sRushLevel == 0)
        return;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        enum Species species = GetMonData(&party[i], MON_DATA_SPECIES);
        u32 exp;

        if (species == SPECIES_NONE)
            continue;
        exp = gExperienceTables[gSpeciesInfo[species].growthRate][sRushLevel];
        SetMonData(&party[i], MON_DATA_EXP, &exp);
        CalculateMonStats(&party[i]);
    }
}

// ---------------------------------------------------------- the Night Market

static const u16 sMysteryMons[] =
{
    SPECIES_RIOLU, SPECIES_ROTOM, SPECIES_SPIRITOMB, SPECIES_ZORUA, SPECIES_LARVESTA, SPECIES_HONEDGE,
    SPECIES_MIMIKYU, SPECIES_DREEPY, SPECIES_CHARCADET, SPECIES_GIMMIGHOUL, SPECIES_LITWICK, SPECIES_MISDREAVUS,
    SPECIES_ABSOL, SPECIES_FEEBAS, SPECIES_TINKATINK, SPECIES_GREAVARD,
};

// Special. VAR_0x8006: a random species for the mystery box.
void QoL_MysteryMon(void)
{
    gSpecialVar_0x8006 = sMysteryMons[Random() % ARRAY_COUNT(sMysteryMons)];
}

// Special. VAR_RESULT: is it dark out?
void QoL_IsNight(void)
{
    enum TimeOfDay time = GetTimeOfDay();

    gSpecialVar_Result = (time == TIME_NIGHT || time == TIME_EVENING);
}

// --------------------------------------------------------------- Shiny Meadow

bool32 QoL_InShinyMeadow(void)
{
    return gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_TIDAL_SHINY_MEADOW)
        && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_TIDAL_SHINY_MEADOW);
}
