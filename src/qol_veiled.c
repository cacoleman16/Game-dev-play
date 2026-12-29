// [QoL] Rift Dens, outbreaks and the Veiled Isles (docs/VEILED_ISLES.md).
// Scripts: data/scripts/qol_veiled.inc, dev_scripts/seika/veiled.py.
#include "global.h"
#include "battle_setup.h"
#include "data.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "item.h"
#include "main.h"
#include "overworld.h"
#include "pokeball.h"
#include "pokemon.h"
#include "qol_extras.h"
#include "qol_veiled.h"
#include "random.h"
#include "region_map.h"
#include "rtc.h"
#include "script_pokemon_util.h"
#include "sound.h"
#include "string_util.h"
#include "constants/characters.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/map_groups.h"
#include "constants/opponents.h"
#include "constants/pokemon.h"
#include "constants/songs.h"
#include "constants/species.h"
#include "constants/vars.h"

// ------------------------------------------------------------------- the time
// Dens refill and outbreaks move on when the day changes and also as you
// play, so they work even when an emulator has no working clock.

static u32 Cycle(u32 hours)
{
    RtcCalcLocalTime();
    return (u32)gLocalTime.days * 37 + gSaveBlock2Ptr->playTimeHours / hours;
}

static u32 Mix(u32 a, u32 b)
{
    u32 x = a * 0x9E3779B1u ^ (b + 0x7F4A7C15u + T1_READ_32(gSaveBlock2Ptr->playerTrainerId));

    x ^= x >> 15;
    x *= 0x85EBCA6Bu;
    x ^= x >> 13;
    x *= 0xC2B2AE35u;
    return x ^ (x >> 16);
}

static bool32 IsHere(u32 map)
{
    return gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(map) && gSaveBlock1Ptr->location.mapNum == MAP_NUM(map);
}

static u32 HighestPartyLevel(void)
{
    u32 i, best = 5;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];

        if (GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE && !GetMonData(mon, MON_DATA_IS_EGG))
            best = max(best, GetMonData(mon, MON_DATA_LEVEL));
    }
    return best;
}

// ------------------------------------------------------------------ outbreaks

struct Outbreak
{
    u16 map;
    u16 species;
};

// Kanto's are in the order you reach them; Hoenn's and Seika's join in once
// you have been there.
static const struct Outbreak sOutbreaksKanto[] =
{
    {MAP_ROUTE1, SPECIES_EEVEE}, {MAP_ROUTE2, SPECIES_SHINX}, {MAP_ROUTE22, SPECIES_RIOLU},
    {MAP_VIRIDIAN_FOREST, SPECIES_SCYTHER}, {MAP_ROUTE3, SPECIES_CLEFFA}, {MAP_ROUTE4, SPECIES_GIBLE},
    {MAP_ROUTE24, SPECIES_RALTS}, {MAP_ROUTE25, SPECIES_TOGEPI}, {MAP_ROUTE5, SPECIES_FLETCHLING},
    {MAP_ROUTE6, SPECIES_FLABEBE}, {MAP_ROUTE11, SPECIES_ELEKID}, {MAP_ROUTE9, SPECIES_MAGBY},
    {MAP_ROUTE10, SPECIES_PAWNIARD}, {MAP_ROUTE8, SPECIES_HOUNDOUR}, {MAP_ROUTE7, SPECIES_VULPIX_ALOLA},
    {MAP_ROUTE12, SPECIES_GOOMY}, {MAP_ROUTE13, SPECIES_LARVITAR}, {MAP_ROUTE14, SPECIES_HERACROSS},
    {MAP_ROUTE15, SPECIES_ZORUA}, {MAP_ROUTE16, SPECIES_SNORLAX}, {MAP_ROUTE17, SPECIES_TAUROS},
    {MAP_ROUTE18, SPECIES_DEINO}, {MAP_ROUTE21_NORTH, SPECIES_TANGELA}, {MAP_ROUTE23, SPECIES_DREEPY},
};

static const struct Outbreak sOutbreaksHoenn[] =
{
    {MAP_ROUTE101, SPECIES_ZIGZAGOON_GALAR}, {MAP_ROUTE102, SPECIES_FROAKIE}, {MAP_ROUTE104, SPECIES_BUDEW},
    {MAP_ROUTE110, SPECIES_ROTOM}, {MAP_ROUTE113, SPECIES_LARVESTA}, {MAP_ROUTE114, SPECIES_BAGON},
    {MAP_ROUTE117, SPECIES_CHANSEY}, {MAP_ROUTE119, SPECIES_FEEBAS}, {MAP_ROUTE120, SPECIES_ABSOL},
    {MAP_ROUTE121, SPECIES_MIMIKYU},
};

static const struct Outbreak sOutbreaksSeika[] =
{
    {MAP_SEIKA_LANTERN_ROAD, SPECIES_LITWICK}, {MAP_SEIKA_MOSSGROVE_WOODS, SPECIES_ROWLET},
    {MAP_SEIKA_KILN_ROAD, SPECIES_CHARCADET}, {MAP_SEIKA_TIDE_ROAD, SPECIES_FRIGIBAX},
    {MAP_SEIKA_HOLLOW_PATH, SPECIES_HONEDGE}, {MAP_SEIKA_WEAVERS_ROAD, SPECIES_FOMANTIS},
    {MAP_SEIKA_FROST_ROAD, SPECIES_SNEASEL_HISUI}, {MAP_SEIKA_SKYREACH_PASS, SPECIES_JANGMO_O},
};

static EWRAM_DATA bool8 sOutbreakMon = FALSE; // the wild Pokémon being made is a swarm Pokémon

static const struct Outbreak *FindOutbreak(void)
{
    u32 i, kanto = 4, total, pick;

    for (i = 0; i < 8; i++)
        kanto += FlagGet(FLAG_BADGE01_GET + i) ? 2 : 0;
    if (FlagGet(FLAG_SYS_GAME_CLEAR) || kanto > ARRAY_COUNT(sOutbreaksKanto))
        kanto = ARRAY_COUNT(sOutbreaksKanto);
    total = kanto;
    if (FlagGet(FLAG_VISITED_SLATEPORT_CITY))
        total += ARRAY_COUNT(sOutbreaksHoenn);
    if (FlagGet(FLAG_QOL_SEIKA_CHAMPION))
        total += ARRAY_COUNT(sOutbreaksSeika);
    pick = Mix(Cycle(2), 77) % total;
    if (pick < kanto)
        return &sOutbreaksKanto[pick];
    pick -= kanto;
    if (FlagGet(FLAG_VISITED_SLATEPORT_CITY))
    {
        if (pick < ARRAY_COUNT(sOutbreaksHoenn))
            return &sOutbreaksHoenn[pick];
        pick -= ARRAY_COUNT(sOutbreaksHoenn);
    }
    return &sOutbreaksSeika[pick];
}

// Asked for every frame, so the clock is only read now and then.
static const struct Outbreak *GetOutbreak(void)
{
    static EWRAM_DATA const struct Outbreak *sOutbreak = NULL;
    static EWRAM_DATA u32 sFoundAt = 0;

    if (sOutbreak == NULL || gMain.vblankCounter1 - sFoundAt > 600)
    {
        sOutbreak = FindOutbreak();
        sFoundAt = gMain.vblankCounter1;
    }
    return sOutbreak;
}

bool32 QoL_InOutbreakArea(void)
{
    return IsHere(GetOutbreak()->map);
}

// Special. STR_VAR_1: the species, STR_VAR_2: the place. VAR_0x8004: region,
// 0 Kanto, 1 Hoenn, 2 Seika. VAR_RESULT: TRUE if the player is there.
void QoL_OutbreakNews(void)
{
    const struct Outbreak *outbreak = GetOutbreak();
    const struct MapHeader *header = Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(outbreak->map), MAP_NUM(outbreak->map));

    StringCopy(gStringVar1, GetSpeciesName(outbreak->species));
    GetMapNameGeneric(gStringVar2, header->regionMapSectionId);
    if (outbreak >= sOutbreaksHoenn && outbreak < sOutbreaksHoenn + ARRAY_COUNT(sOutbreaksHoenn))
        gSpecialVar_0x8004 = 1;
    else if (outbreak >= sOutbreaksSeika && outbreak < sOutbreaksSeika + ARRAY_COUNT(sOutbreaksSeika))
        gSpecialVar_0x8004 = 2;
    else
        gSpecialVar_0x8004 = 0;
    gSpecialVar_Result = IsHere(outbreak->map);
}

u32 QoL_OutbreakShinyRolls(void)
{
    return sOutbreakMon ? 15 : 0;
}

void QoL_WildSpeciesDone(void)
{
    sOutbreakMon = FALSE;
}

// ------------------------------------------------------------- Mirage Dungeon
// VAR_QOL_MIRAGE_RUN: floor (low byte), shards carried (high byte).
// VAR_QOL_MIRAGE_BANK: shards kept (low 10 bits), deepest floor (high 6).

#define MIRAGE_FLOOR      (VarGet(VAR_QOL_MIRAGE_RUN) & 0xFF)
#define MIRAGE_LOOT       (VarGet(VAR_QOL_MIRAGE_RUN) >> 8)
#define MIRAGE_BANK       (VarGet(VAR_QOL_MIRAGE_BANK) & 0x3FF)
#define MIRAGE_BEST       (VarGet(VAR_QOL_MIRAGE_BANK) >> 10)
#define MIRAGE_LAST_FLOOR 50
#define MIRAGE_ROOMS      5

static const u16 sMirageMaps[] = {MAP_VEILED_MIRAGE_ICE, MAP_VEILED_MIRAGE_GRAVES, MAP_VEILED_MIRAGE_RUINS, MAP_VEILED_MIRAGE_LAB, MAP_VEILED_MIRAGE_GLADE};

// Six species a band, easier ones first; each band covers five floors.
static const u16 sMirageMons[][6] =
{
    {SPECIES_ZUBAT, SPECIES_GASTLY, SPECIES_ROGGENROLA, SPECIES_SNORUNT, SPECIES_SANDSHREW_ALOLA, SPECIES_NATU},
    {SPECIES_DUSKULL, SPECIES_BRONZOR, SPECIES_SNEASEL, SPECIES_GOLETT, SPECIES_MURKROW, SPECIES_JOLTIK},
    {SPECIES_DRILBUR, SPECIES_AXEW, SPECIES_NOIBAT, SPECIES_SINISTEA, SPECIES_SOLOSIS, SPECIES_GOTHITA},
    {SPECIES_HAUNTER, SPECIES_ABSOL, SPECIES_FALINKS, SPECIES_HATENNA, SPECIES_IMPIDIMP, SPECIES_ARON},
    {SPECIES_SPIRITOMB, SPECIES_DRUDDIGON, SPECIES_CRYOGONAL, SPECIES_SIGILYPH, SPECIES_TOGEDEMARU, SPECIES_BELDUM},
    {SPECIES_DREEPY, SPECIES_DEINO, SPECIES_LARVITAR, SPECIES_JANGMO_O, SPECIES_FRIGIBAX, SPECIES_GOOMY},
};

static const u16 sMirageBosses[] =
{
    SPECIES_GENGAR, SPECIES_STEELIX, SPECIES_WEAVILE, SPECIES_GALLADE, SPECIES_TYRANITAR, SPECIES_METAGROSS,
    SPECIES_HYDREIGON, SPECIES_VOLCARONA, SPECIES_DRAGAPULT, SPECIES_MARSHADOW,
};

bool32 QoL_InMirage(void)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sMirageMaps); i++)
    {
        if (IsHere(sMirageMaps[i]))
            return TRUE;
    }
    return FALSE;
}

static u32 MirageLevel(void)
{
    return min(28 + MIRAGE_FLOOR * 2 - MIRAGE_FLOOR / 2, 90);
}

// Special. Starts a new run: floor 0, nothing carried.
void QoL_MirageStart(void)
{
    VarSet(VAR_QOL_MIRAGE_RUN, 0);
}

// Special. Goes one floor down. VAR_RESULT: 0..4 the room to warp to (never
// the same twice), 5 when there is nothing below.
void QoL_MirageNext(void)
{
    u32 i, here = MIRAGE_ROOMS, floor = MIRAGE_FLOOR + 1;

    if (floor > MIRAGE_LAST_FLOOR)
    {
        gSpecialVar_Result = 5;
        return;
    }
    for (i = 0; i < MIRAGE_ROOMS; i++)
    {
        if (IsHere(sMirageMaps[i]))
            here = i;
    }
    VarSet(VAR_QOL_MIRAGE_RUN, floor | (MIRAGE_LOOT << 8));
    if (floor > MIRAGE_BEST)
        VarSet(VAR_QOL_MIRAGE_BANK, MIRAGE_BANK | (floor << 10));
    do
    {
        gSpecialVar_Result = Random() % MIRAGE_ROOMS;
    } while (gSpecialVar_Result == here);
}

// Special. For a floor's scripts: STR_VAR_1 the floor, STR_VAR_2 the shards
// carried, STR_VAR_3 the shards kept, VAR_0x8004 the floor, VAR_0x8005 the
// deepest floor, VAR_0x8006 the boss (0: none here), VAR_0x8007 its level,
// VAR_0x8008 the shards kept.
void QoL_MirageInfo(void)
{
    u32 floor = MIRAGE_FLOOR;

    ConvertIntToDecimalStringN(gStringVar1, floor, STR_CONV_MODE_LEFT_ALIGN, 2);
    ConvertIntToDecimalStringN(gStringVar2, MIRAGE_LOOT, STR_CONV_MODE_LEFT_ALIGN, 3);
    ConvertIntToDecimalStringN(gStringVar3, MIRAGE_BANK, STR_CONV_MODE_LEFT_ALIGN, 4);
    gSpecialVar_0x8004 = floor;
    gSpecialVar_0x8005 = MIRAGE_BEST;
    gSpecialVar_0x8006 = (floor && floor % 5 == 0) ? sMirageBosses[floor / 5 - 1] : SPECIES_NONE;
    gSpecialVar_0x8007 = MirageLevel() + 5;
    gSpecialVar_0x8008 = MIRAGE_BANK;
}

// Special. VAR_0x8004: 1 a treasure, 2 a boss. STR_VAR_1: shards found.
void QoL_MirageLoot(void)
{
    u32 found = gSpecialVar_0x8004 == 2 ? 5 + MIRAGE_FLOOR / 5 : 1 + Random() % 2 + MIRAGE_FLOOR / 8;

    ConvertIntToDecimalStringN(gStringVar1, found, STR_CONV_MODE_LEFT_ALIGN, 2);
    VarSet(VAR_QOL_MIRAGE_RUN, MIRAGE_FLOOR | (min(MIRAGE_LOOT + found, 255) << 8));
}

// Special. Leaving on your own feet: what you carry becomes yours.
void QoL_MirageLeave(void)
{
    u32 bank = min(MIRAGE_BANK + MIRAGE_LOOT, 0x3FF);

    ConvertIntToDecimalStringN(gStringVar2, MIRAGE_LOOT, STR_CONV_MODE_LEFT_ALIGN, 3);
    ConvertIntToDecimalStringN(gStringVar3, bank, STR_CONV_MODE_LEFT_ALIGN, 4);
    VarSet(VAR_QOL_MIRAGE_BANK, bank | (MIRAGE_BEST << 10));
    VarSet(VAR_QOL_MIRAGE_RUN, 0);
}

// Special. VAR_0x8004: price in shards. VAR_RESULT: could you pay?
void QoL_MiragePay(void)
{
    gSpecialVar_Result = MIRAGE_BANK >= gSpecialVar_0x8004;
    if (gSpecialVar_Result)
        VarSet(VAR_QOL_MIRAGE_BANK, (MIRAGE_BANK - gSpecialVar_0x8004) | (MIRAGE_BEST << 10));
}

// The wild Pokémon that is really there: the Mirage has its own, and an
// outbreak's species crowds out the locals six times in ten.
enum Species QoL_PickWildSpecies(enum Species species, u32 *level, bool32 isLand)
{
    sOutbreakMon = FALSE;
    if (!isLand)
        return species;
    if (QoL_InMirage())
    {
        u32 band = min((MIRAGE_FLOOR - 1) / 5, ARRAY_COUNT(sMirageMons) - 1);

        *level = MirageLevel() + Random() % 4;
        return sMirageMons[band][Random() % 6];
    }
    if (QoL_InOutbreakArea() && Random() % 10 < 6)
    {
        sOutbreakMon = TRUE;
        return GetOutbreak()->species;
    }
    return species;
}

// ------------------------------------------------------------------ Rift Dens
// VAR_QOL_RIFT_DENS: dens emptied (low byte) in cycle (high byte).

static const u16 sDenMons[][12] =
{
    {SPECIES_GROWLITHE, SPECIES_PONYTA_GALAR, SPECIES_LUXIO, SPECIES_KIRLIA, SPECIES_HOUNDOUR, SPECIES_ROSELIA,
     SPECIES_LOMBRE, SPECIES_GROTLE, SPECIES_STARAVIA, SPECIES_WOOLOO, SPECIES_YAMPER, SPECIES_TOXEL},
    {SPECIES_LUCARIO, SPECIES_ROSERADE, SPECIES_ZOROARK, SPECIES_LYCANROC, SPECIES_GLACEON, SPECIES_SCIZOR,
     SPECIES_MILOTIC, SPECIES_CENTISKORCH, SPECIES_GRIMMSNARL, SPECIES_CORVIKNIGHT, SPECIES_LAPRAS, SPECIES_BISHARP},
    {SPECIES_GARCHOMP, SPECIES_TYRANITAR, SPECIES_METAGROSS, SPECIES_DRAGAPULT, SPECIES_KOMMO_O, SPECIES_GOODRA,
     SPECIES_CHANDELURE, SPECIES_TOGEKISS, SPECIES_EXCADRILL, SPECIES_MAMOSWINE, SPECIES_HATTERENE, SPECIES_SNORLAX},
    {SPECIES_ROARING_MOON, SPECIES_IRON_VALIANT, SPECIES_GREAT_TUSK, SPECIES_IRON_TREADS, SPECIES_FLUTTER_MANE, SPECIES_IRON_BUNDLE,
     SPECIES_WALKING_WAKE, SPECIES_IRON_LEAVES, SPECIES_ZERAORA, SPECIES_BAXCALIBUR, SPECIES_CERULEDGE, SPECIES_ARMAROUGE},
};

// Special. VAR_0x8004: den. VAR_RESULT: is it glowing? Then VAR_0x8005 is
// its Pokémon, VAR_0x8006 the level and STR_VAR_1 the name.
void QoL_DenLook(void)
{
    u32 den = gSpecialVar_0x8004, cycle = Cycle(1) & 0xFF;
    u32 level, tier, roll;

    if (VarGet(VAR_QOL_RIFT_DENS) >> 8 != cycle || (VarGet(VAR_QOL_RIFT_DENS) & 0xFF) == 0xFF)
        VarSet(VAR_QOL_RIFT_DENS, cycle << 8);
    gSpecialVar_Result = !(VarGet(VAR_QOL_RIFT_DENS) & (1 << den));
    if (!gSpecialVar_Result)
        return;
    level = min(HighestPartyLevel() + 2, 85);
    tier = level < 28 ? 0 : level < 48 ? 1 : 2;
    roll = Mix(Cycle(1), den * 31 + 5);
    if (level >= 65 && roll % 6 == 0)
        tier = 3;
    gSpecialVar_0x8005 = sDenMons[tier][(roll >> 8) % 12];
    gSpecialVar_0x8006 = level;
    StringCopy(gStringVar1, GetSpeciesName(gSpecialVar_0x8005));
}

// Special. VAR_0x8005: species, VAR_0x8006: level. Readies a strong wild
// Pokémon for a scripted battle (dens and the Mirage's bosses).
void QoL_DenMon(void)
{
    ZeroEnemyPartyMons();
    CreateRandomMonWithIVs(&gParties[B_TRAINER_OPPONENT_A][0], gSpecialVar_0x8005, gSpecialVar_0x8006, 28);
    GiveMonInitialMoveset(&gParties[B_TRAINER_OPPONENT_A][0]);
    CalculateMonStats(&gParties[B_TRAINER_OPPONENT_A][0]);
}

// Special. VAR_0x8004: den, now empty until the next cycle.
void QoL_DenEmpty(void)
{
    VarSet(VAR_QOL_RIFT_DENS, VarGet(VAR_QOL_RIFT_DENS) | (1 << gSpecialVar_0x8004));
}

static const struct
{
    u16 item;
    u16 chance;
} sDenBalls[] = {{ITEM_POKE_BALL, 45}, {ITEM_GREAT_BALL, 60}, {ITEM_ULTRA_BALL, 75}, {ITEM_BEAST_BALL, 90}, {ITEM_MASTER_BALL, 100}};

static u32 GiveMon(enum Species species, u32 level, enum Item ball, u32 perfectIvs, bool32 shiny)
{
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];
    u32 i, iv = MAX_PER_STAT_IVS, ballId = ItemIdToBallId(ball);

    CreateRandomMonWithIVs(mon, species, level, USE_RANDOM_IVS);
    GiveMonInitialMoveset(mon);
    if (shiny)
        SetMonData(mon, MON_DATA_IS_SHINY, &shiny);
    for (i = Random() % 6; perfectIvs != 0; perfectIvs--, i = (i + 1) % 6)
        SetMonData(mon, MON_DATA_HP_IV + i, &iv);
    SetMonData(mon, MON_DATA_POKEBALL, &ballId);
    CalculateMonStats(mon);
    return GiveScriptedMonToPlayer(mon, PARTY_SIZE);
}

// Special. VAR_0x8004: ball (index in sDenBalls), VAR_0x8005/6: species and
// level. VAR_RESULT: 0 it got away, 1 caught, 2 caught and shiny, 3 no room.
void QoL_DenCatch(void)
{
    u32 ball = gSpecialVar_0x8004;
    bool32 shiny = Random() % 64 == 0;

    RemoveBagItem(sDenBalls[ball].item, 1);
    if (Random() % 100 >= sDenBalls[ball].chance)
        gSpecialVar_Result = 0;
    else if (GiveMon(gSpecialVar_0x8005, gSpecialVar_0x8006, sDenBalls[ball].item, 3, shiny) == MON_CANT_GIVE)
        gSpecialVar_Result = 3;
    else
        gSpecialVar_Result = shiny ? 2 : 1;
}

// ------------------------------------------------------------- Safari Reserve
// Twelve wild Pokémon, two a habitat, in VAR_OBJ_GFX_ID_0..B. No battles:
// bait calms them, sneaking up helps the throw, running scares them away.

#define SAFARI_MONS 12

static const u16 sSafariMons[][5] =
{
    {SPECIES_TAUROS, SPECIES_MILTANK, SPECIES_KANGASKHAN, SPECIES_DODUO, SPECIES_GIRAFARIG},    // meadow
    {SPECIES_PINSIR, SPECIES_SCYTHER, SPECIES_HERACROSS, SPECIES_PHANTUMP, SPECIES_KOMALA},     // forest
    {SPECIES_PSYDUCK, SPECIES_MARILL, SPECIES_DRATINI, SPECIES_LOTAD, SPECIES_BUIZEL},          // pond
    {SPECIES_KRABBY, SPECIES_CORSOLA, SPECIES_SANDYGAST, SPECIES_WINGULL, SPECIES_SKRELP},      // shore
    {SPECIES_RHYHORN, SPECIES_LARVITAR, SPECIES_AERODACTYL, SPECIES_SKARMORY, SPECIES_ROCKRUFF}, // rocks
    {SPECIES_CHANSEY, SPECIES_COMFEY, SPECIES_ROSELIA, SPECIES_CUTIEFLY, SPECIES_BULBASAUR},    // garden
};

static EWRAM_DATA struct
{
    u8 calm[SAFARI_MONS];      // 0..4
    u8 close[SAFARI_MONS];     // 0..3
    u8 balls;
    u8 bait;
} sSafari = {0};

// Special, on entering the reserve: new Pokémon in every habitat.
void QoL_SafariFill(void)
{
    u32 i;

    for (i = 0; i < SAFARI_MONS; i++)
    {
        u32 pick;

        do
        {
            pick = sSafariMons[i / 2][Random() % 5];
        } while ((i & 1) && pick == ((VarGet(VAR_OBJ_GFX_ID_0 + i - 1)) & 0x1FFF));
        if (Random() % 100 == 0)
            pick |= OBJ_EVENT_MON_SHINY;
        VarSet(VAR_OBJ_GFX_ID_0 + i, pick | OBJ_EVENT_MON);
        sSafari.calm[i] = 1;
        sSafari.close[i] = 0;
    }
}

// Special. A fresh bag: 15 balls, 10 bait.
void QoL_SafariSupplies(void)
{
    sSafari.balls = 15;
    sSafari.bait = 10;
}

// Special. VAR_0x8004: Pokémon. STR_VAR_1 its name, STR_VAR_2 balls and
// STR_VAR_3 bait left; VAR_0x8005 the species, VAR_0x8006 how calm it is.
void QoL_SafariLook(void)
{
    u32 i = gSpecialVar_0x8004;

    gSpecialVar_0x8005 = VarGet(VAR_OBJ_GFX_ID_0 + i) & 0x1FFF;
    gSpecialVar_0x8006 = sSafari.calm[i];
    StringCopy(gStringVar1, GetSpeciesName(gSpecialVar_0x8005));
    ConvertIntToDecimalStringN(gStringVar2, sSafari.balls, STR_CONV_MODE_LEFT_ALIGN, 2);
    ConvertIntToDecimalStringN(gStringVar3, sSafari.bait, STR_CONV_MODE_LEFT_ALIGN, 2);
}

// Special. VAR_0x8004: Pokémon, VAR_0x8005: 0 bait, 1 sneak, 2 ball.
// VAR_RESULT: 0 fine, 1 it's nervous, 2 it ran away, 3 none left, 4 caught,
// 5 no room, 6 broke free.
void QoL_SafariAct(void)
{
    u32 i = gSpecialVar_0x8004;
    u32 species = VarGet(VAR_OBJ_GFX_ID_0 + i) & 0x1FFF;
    bool32 shiny = (VarGet(VAR_OBJ_GFX_ID_0 + i) & OBJ_EVENT_MON_SHINY) != 0;
    u32 chance;

    switch (gSpecialVar_0x8005)
    {
    case 0:
        if (sSafari.bait == 0)
        {
            gSpecialVar_Result = 3;
            return;
        }
        sSafari.bait--;
        sSafari.calm[i] = min(sSafari.calm[i] + 2, 4);
        gSpecialVar_Result = 0;
        return;
    case 1:
        if (sSafari.calm[i] == 0 && Random() % 2)
        {
            gSpecialVar_Result = 2;
            return;
        }
        sSafari.close[i] = min(sSafari.close[i] + 1, 3);
        if (sSafari.calm[i] != 0)
            sSafari.calm[i]--;
        gSpecialVar_Result = sSafari.calm[i] == 0;
        return;
    default:
        if (sSafari.balls == 0)
        {
            gSpecialVar_Result = 3;
            return;
        }
        sSafari.balls--;
        chance = 35 + gSpeciesInfo[species].catchRate / 8 + sSafari.close[i] * 15 + sSafari.calm[i] * 5;
        if (Random() % 100 < chance)
        {
            gSpecialVar_Result = GiveMon(species, 30 + Random() % 11, ITEM_SAFARI_BALL, 0, shiny) == MON_CANT_GIVE ? 5 : 4;
        }
        else if ((sSafari.calm[i] == 0 && Random() % 2) || Random() % 8 == 0)
        {
            gSpecialVar_Result = 2;
        }
        else
        {
            if (sSafari.calm[i] != 0)
                sSafari.calm[i]--;
            gSpecialVar_Result = 6;
        }
        return;
    }
}

// After every step: wild Pokémon bolt if you run or ride right past them.
void QoL_SafariStep(void)
{
    u32 i;
    struct ObjectEvent *player;

    if (!IsHere(MAP_VEILED_SAFARI_RESERVE)
     || !TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_DASH | PLAYER_AVATAR_FLAG_MACH_BIKE | PLAYER_AVATAR_FLAG_ACRO_BIKE))
        return;
    player = &gObjectEvents[gPlayerAvatar.objectEventId];
    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        struct ObjectEvent *mon = &gObjectEvents[i];

        // the reserve's Pokémon are its first twelve objects
        if (mon->active && !mon->isPlayer && mon->localId >= 1 && mon->localId <= SAFARI_MONS
         && abs(mon->currentCoords.x - player->currentCoords.x) <= 2
         && abs(mon->currentCoords.y - player->currentCoords.y) <= 2)
        {
            PlaySE(SE_FLEE);
            FlagSet(FLAG_TEMP_1 + mon->localId - 1);
            RemoveObjectEventByLocalIdAndMap(mon->localId, mon->mapNum, mon->mapGroup);
            return;
        }
    }
}

// ------------------------------------------------------------ Champions' Cup

enum
{
    CUP_OPEN,       // anything goes
    CUP_LITTLE,     // Pokémon that can still evolve and haven't yet
    CUP_ONE_TYPE,   // the whole team shares a type
    CUP_DOUBLES,    // two at a time
    CUP_NO_LEGENDS, // no Legendary, Mythical, Ultra Beast or Paradox Pokémon
    CUP_RULES,
};

// Same order as CUP in dev_scripts/seika/veiled.py. One type only: Leaders.
static const u16 sCupTrainers[] =
{
    TRAINER_CHAMPION_REMATCH_SQUIRTLE, TRAINER_STEVEN, TRAINER_WALLACE, TRAINER_WALLY_VR_5,
    TRAINER_SEIKA_CHAMPION_SEIJI, TRAINER_SKYRIFT_VEGA, TRAINER_SKYRIFT_SIRIUS, TRAINER_NOVA_ALTAIR_BIRTH_ISLAND,
    TRAINER_NOVA_DENEB_BIRTH_ISLAND, TRAINER_VEILED_MIRA,
    TRAINER_LEADER_MISTY, TRAINER_LEADER_LT_SURGE, TRAINER_LEADER_ERIKA, TRAINER_LEADER_SABRINA,
    TRAINER_LEADER_BLAINE, TRAINER_BRAWLY_5, TRAINER_WINONA_5, TRAINER_FLANNERY_5,
};
#define CUP_LEADERS 10

static EWRAM_DATA u8 sCupEntrants[7] = {0};
static EWRAM_DATA u8 sCupRule = CUP_OPEN;
static EWRAM_DATA bool8 sInCupBattle = FALSE;
static EWRAM_DATA bool8 sCupWasBeaten = FALSE;

bool32 QoL_InCupBattle(void)
{
    return sInCupBattle;
}

bool32 QoL_CupIsDoubles(void)
{
    return sInCupBattle && sCupRule == CUP_DOUBLES;
}

static bool32 CanEnter(enum Species species)
{
    const struct SpeciesInfo *info = &gSpeciesInfo[species];

    if (sCupRule == CUP_LITTLE)
        return GetSpeciesEvolutions(species) != NULL && GetSpeciesPreEvolution(species) == SPECIES_NONE;
    if (sCupRule == CUP_NO_LEGENDS)
        return !(info->isRestrictedLegendary || info->isSubLegendary || info->isMythical || info->isUltraBeast || info->isParadox);
    return TRUE;
}

static bool32 HasType(enum Species species, enum Type type)
{
    return gSpeciesInfo[species].types[0] == type || gSpeciesInfo[species].types[1] == type;
}

// Special. VAR_RESULT: this Cup's rule (it changes after each win and as time
// passes); VAR_0x8005: may your team enter?
void QoL_CupRule(void)
{
    u32 i, count = 0;
    enum Species species, first = SPECIES_NONE;
    bool32 ok = TRUE, type0 = TRUE, type1 = TRUE;

    sCupRule = (Mix(Cycle(1), 1000) % CUP_RULES + VarGet(VAR_QOL_CUP_WINS)) % CUP_RULES;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];

        species = GetMonData(mon, MON_DATA_SPECIES);
        if (species == SPECIES_NONE || GetMonData(mon, MON_DATA_IS_EGG))
            continue;
        count++;
        if (first == SPECIES_NONE)
            first = species;
        if (!CanEnter(species))
            ok = FALSE;
        if (!HasType(species, gSpeciesInfo[first].types[0]))
            type0 = FALSE;
        if (!HasType(species, gSpeciesInfo[first].types[1]))
            type1 = FALSE;
    }
    if (sCupRule == CUP_ONE_TYPE && !type0 && !type1)
        ok = FALSE;
    if (count < (sCupRule == CUP_DOUBLES ? 2 : 1))
        ok = FALSE;
    gSpecialVar_Result = sCupRule;
    gSpecialVar_0x8005 = ok;
}

static const u8 *CupName(u32 entrant)
{
    if (entrant == 0 && gSaveBlock1Ptr->rivalName[0] != EOS)
        return gSaveBlock1Ptr->rivalName;
    return GetTrainerNameFromId(sCupTrainers[entrant]);
}

// Special. Draws the bracket: seven other entrants. Your partner sits it out.
void QoL_CupDraw(void)
{
    u32 i, j, base = sCupRule == CUP_ONE_TYPE ? CUP_LEADERS : 0;
    u32 count = sCupRule == CUP_ONE_TYPE ? ARRAY_COUNT(sCupTrainers) - CUP_LEADERS : CUP_LEADERS;

    for (i = 0; i < ARRAY_COUNT(sCupEntrants); i++)
    {
        bool32 again;

        do
        {
            sCupEntrants[i] = base + Random() % count;
            again = (sCupEntrants[i] == 7 && FlagGet(FLAG_QOL_SKYRIFT_WITH_ALTAIR))
                 || (sCupEntrants[i] == 8 && FlagGet(FLAG_QOL_SKYRIFT_WITH_DENEB))
                 || (sCupEntrants[i] == 9 && FlagGet(FLAG_QOL_SKYRIFT_WITH_MIRA));
            for (j = 0; j < i; j++)
                again |= sCupEntrants[j] == sCupEntrants[i];
        } while (again);
    }
}

// Special. VAR_0x8004: round (0 to 2). VAR_0x8005 becomes the opponent
// (index in CUP), VAR_0x8006 the trainer; STR_VAR_1 the name, STR_VAR_2 and
// STR_VAR_3 who won and lost elsewhere in the bracket.
void QoL_CupPick(void)
{
    // the bracket: you-0, 1-2, 3-4, 5-6; then you-(1 or 2), (3 or 4)-(5 or 6)
    static const u8 sMeet[] = {0, 1, 3};
    u32 round = gSpecialVar_0x8004;
    u32 slot = sMeet[round], other;

    if (round == 1)
    {
        slot = 1 + Random() % 2;
        other = 3 - slot;
    }
    else if (round == 2)
    {
        slot = 3 + Random() % 4;
        other = slot < 5 ? 5 + Random() % 2 : 3 + Random() % 2;
    }
    else
    {
        other = 1;
    }
    gSpecialVar_0x8005 = sCupEntrants[slot];
    gSpecialVar_0x8006 = sCupTrainers[sCupEntrants[slot]];
    StringCopy(gStringVar1, CupName(sCupEntrants[slot]));
    StringCopy(gStringVar2, CupName(sCupEntrants[other]));
    sCupWasBeaten = HasTrainerBeenFought(gSpecialVar_0x8006);
    sInCupBattle = TRUE;
    QoL_CupSetLevel(min(HighestPartyLevel() + round, MAX_LEVEL));
}

// Special, after each Cup battle (VAR_0x8006: the trainer).
void QoL_CupAfter(void)
{
    sInCupBattle = FALSE;
    QoL_CupSetLevel(0);
    if (!sCupWasBeaten)
        ClearTrainerFlag(gSpecialVar_0x8006);
}

// Special. A Cup won. STR_VAR_1: how many so far.
void QoL_CupWon(void)
{
    if (VarGet(VAR_QOL_CUP_WINS) < 999)
        VarSet(VAR_QOL_CUP_WINS, VarGet(VAR_QOL_CUP_WINS) + 1);
    ConvertIntToDecimalStringN(gStringVar1, VarGet(VAR_QOL_CUP_WINS), STR_CONV_MODE_LEFT_ALIGN, 3);
    gSpecialVar_Result = VarGet(VAR_QOL_CUP_WINS);
}

// Little Cup: opponents bring their Pokémon as they were before evolving.
void QoL_CupChangeParty(struct Pokemon *party)
{
    static const u16 sStandIns[] = {SPECIES_EEVEE, SPECIES_DRATINI, SPECIES_MUNCHLAX, SPECIES_RIOLU, SPECIES_GASTLY, SPECIES_LARVITAR};
    u32 i, iv = 24;

    if (!sInCupBattle || sCupRule != CUP_LITTLE)
        return;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        enum Species species = GetMonData(&party[i], MON_DATA_SPECIES);
        u32 level = GetMonData(&party[i], MON_DATA_LEVEL), j;

        if (species == SPECIES_NONE)
            continue;
        while (GetSpeciesPreEvolution(species) != SPECIES_NONE)
            species = GetSpeciesPreEvolution(species);
        if (!CanEnter(species))
            species = sStandIns[i];
        CreateRandomMonWithIVs(&party[i], species, level, USE_RANDOM_IVS);
        GiveMonInitialMoveset(&party[i]);
        for (j = 0; j < 6; j++)
            SetMonData(&party[i], MON_DATA_HP_IV + j, &iv);
        CalculateMonStats(&party[i]);
    }
}
