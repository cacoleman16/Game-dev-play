// [QoL] The Evolution Expert (data/scripts/qol_evolution.inc): explains how a
// party Pokémon evolves, straight from the evolution tables, so it is always
// what the game really checks.
#include "global.h"
#include "battle_main.h"
#include "event_data.h"
#include "item.h"
#include "line_break.h"
#include "move.h"
#include "overworld.h"
#include "party_menu.h"
#include "pokemon.h"
#include "region_map.h"
#include "rtc.h"
#include "string_util.h"
#include "text.h"
#include "constants/characters.h"
#include "constants/moves.h"
#include "constants/regions.h"
#include "constants/weather.h"

#define TEXT(en, jp) COMPOUND_STRING(en "${JPN}{JPN}" jp)
#define EVO_TEXT_WIDTH 208

// Forms whose region isn't in this game can never evolve that way here.
static bool32 CanHappenHere(const struct Evolution *evo)
{
    if (evo->method == EVO_NONE || SanitizeSpeciesId(evo->targetSpecies) == SPECIES_NONE)
        return FALSE;
    if (evo->params == NULL)
        return TRUE;
    for (u32 i = 0; evo->params[i].condition != CONDITIONS_END; i++)
    {
        if (evo->params[i].condition == IF_REGION
         && evo->params[i].arg1 != REGION_KANTO && evo->params[i].arg1 != REGION_HOENN)
            return FALSE;
    }
    return TRUE;
}

static void Add(const u8 *text)
{
    StringAppend(gStringVar4, text);
}

static void AddNumber(u32 number)
{
    ConvertIntToDecimalStringN(gStringVar2, number, STR_CONV_MODE_LEFT_ALIGN, 4);
    Add(gStringVar2);
}

static void AddItem(enum Item item)
{
    CopyItemName(item, gStringVar2);
    Add(gStringVar2);
}

static void AddTime(u32 time)
{
    switch (time)
    {
    case TIME_MORNING: Add(TEXT("in the morning", "あさ")); break;
    case TIME_EVENING: Add(TEXT("in the evening", "ゆうがた")); break;
    case TIME_NIGHT:   Add(TEXT("at night", "よる")); break;
    default:           Add(TEXT("by day", "ひる")); break;
    }
}

static void AddMethod(const struct Evolution *evo)
{
    switch (evo->method)
    {
    case EVO_LEVEL:
    case EVO_LEVEL_BATTLE_ONLY:
        if (evo->param > 1)
        {
            Add(TEXT("reach Lv. ", "レベル"));
            AddNumber(evo->param);
        }
        else
        {
            Add(TEXT("level up", "レベルアップ"));
        }
        if (evo->method == EVO_LEVEL_BATTLE_ONLY)
            Add(TEXT(" in battle", "　せんとうちゅう"));
        break;
    case EVO_TRADE:
        Add(TEXT("trade it", "つうしんこうかん"));
        break;
    case EVO_ITEM:
        Add(TEXT("use the item ", "つかう　どうぐ:"));
        AddItem(evo->param);
        break;
    case EVO_SPLIT_FROM_EVO:
        Add(TEXT("appears when it evolves into ", "しんかの　とき　いっしょに:"));
        Add(GetSpeciesName(evo->param));
        break;
    case EVO_BATTLE_END:
        Add(TEXT("finish a battle", "せんとうの　あと"));
        break;
    case EVO_SCRIPT_TRIGGER:
        Add(TEXT("not possible in this game yet", "この　ゲームでは　まだ　できない"));
        break;
    case EVO_SPIN:
        Add(TEXT("hold any Sweet and spin on the spot. Time of day, direction and length pick its look",
                 "あめざいくを　もたせて　そのばで　くるくる　まわる"));
        break;
    }
}

static void AddCondition(const struct EvolutionParam *param)
{
    switch (param->condition)
    {
    case IF_NOT_REGION:
    case IF_REGION:
        return; // always true if we get here (see CanHappenHere)
    }

    Add(TEXT(", ", "　"));
    switch (param->condition)
    {
    case IF_GENDER:
        if (param->arg1 == MON_FEMALE)
            Add(TEXT("female only", "メスだけ"));
        else
            Add(TEXT("male only", "オスだけ"));
        break;
    case IF_TIME:
        AddTime(param->arg1);
        break;
    case IF_NOT_TIME:
        if (param->arg1 == TIME_NIGHT)
        {
            AddTime(TIME_DAY);
        }
        else
        {
            Add(TEXT("not ", "これいがい:"));
            AddTime(param->arg1);
        }
        break;
    case IF_MIN_FRIENDSHIP:
        Add(TEXT("very friendly with you", "とても　なついている"));
        break;
    case IF_ATK_GT_DEF:
        Add(TEXT("ATTACK above DEFENSE", "こうげきが　ぼうぎょより　たかい"));
        break;
    case IF_ATK_EQ_DEF:
        Add(TEXT("ATTACK equal to DEFENSE", "こうげきと　ぼうぎょが　おなじ"));
        break;
    case IF_ATK_LT_DEF:
        Add(TEXT("ATTACK below DEFENSE", "こうげきが　ぼうぎょより　ひくい"));
        break;
    case IF_HOLD_ITEM:
        Add(TEXT("holding ", "もちもの:"));
        AddItem(param->arg1);
        break;
    case IF_MIN_BEAUTY:
    case IF_MIN_COOLNESS:
    case IF_MIN_SMARTNESS:
    case IF_MIN_TOUGHNESS:
    case IF_MIN_CUTENESS:
        Add(TEXT("high contest condition from POKéBLOCKS", "ポロックで　コンディションを　あげる"));
        break;
    case IF_SPECIES_IN_PARTY:
        Add(TEXT("in your party: ", "てもちに:"));
        Add(GetSpeciesName(param->arg1));
        break;
    case IF_TYPE_IN_PARTY:
        Add(TEXT("a party POKéMON of type ", "てもちに　この　タイプ:"));
        Add(gTypesInfo[param->arg1].name);
        break;
    case IF_IN_MAP:
        Add(TEXT("at ", "ばしょ:"));
        GetMapName(gStringVar2, Overworld_GetMapHeaderByGroupAndId(param->arg1 >> 8, param->arg1 & 0xFF)->regionMapSectionId, 0);
        Add(gStringVar2);
        break;
    case IF_IN_MAPSEC:
        Add(TEXT("at ", "ばしょ:"));
        GetMapName(gStringVar2, param->arg1, 0);
        Add(gStringVar2);
        break;
    case IF_KNOWS_MOVE:
        Add(TEXT("knowing ", "おぼえている　わざ:"));
        Add(GetMoveName(param->arg1));
        break;
    case IF_KNOWS_MOVE_TYPE:
        Add(TEXT("knowing a move of type ", "おぼえている　わざの　タイプ:"));
        Add(gTypesInfo[param->arg1].name);
        break;
    case IF_TRADE_PARTNER_SPECIES:
        Add(TEXT("for ", "あいて:"));
        Add(GetSpeciesName(param->arg1));
        break;
    case IF_WEATHER:
        if (param->arg1 == WEATHER_RAIN || param->arg1 == WEATHER_RAIN_THUNDERSTORM)
            Add(TEXT("in the rain", "あめの　とき"));
        else
            Add(TEXT("in fog", "きりの　とき"));
        break;
    case IF_AMPED_NATURE:
        Add(TEXT("with a lively nature", "げんきな　せいかく"));
        break;
    case IF_LOW_KEY_NATURE:
        Add(TEXT("with a quiet nature", "おとなしい　せいかく"));
        break;
    case IF_RECOIL_DAMAGE_GE:
        Add(TEXT("recoil damage without fainting: ", "たおれずに　うけた　はんどう:"));
        AddNumber(param->arg1);
        break;
    case IF_CURRENT_DAMAGE_GE:
        Add(TEXT("HP lost: ", "へった　HP:"));
        AddNumber(param->arg1);
        break;
    case IF_CRITICAL_HITS_GE:
        Add(TEXT("critical hits in that battle: ", "その　せんとうの　きゅうしょ:"));
        AddNumber(param->arg1);
        break;
    case IF_USED_MOVE_X_TIMES:
        Add(TEXT("after using ", "つかった　わざ:"));
        Add(GetMoveName(param->arg1));
        Add(TEXT(" this many times: ", "　かいすう:"));
        AddNumber(param->arg2);
        break;
    case IF_DEFEAT_X_WITH_ITEMS:
        Add(TEXT("after beating ", "たおす　あいて:"));
        Add(GetSpeciesName(param->arg1));
        Add(TEXT(" that hold ", "　その　もちもの:"));
        AddItem(param->arg2);
        Add(TEXT(". Number: ", "　かず:"));
        AddNumber(param->arg3);
        break;
    case IF_MIN_OVERWORLD_STEPS:
        Add(TEXT("after leading your party for this many steps: ", "せんとうで　あるいた　ほすう:"));
        AddNumber(param->arg1);
        break;
    case IF_BAG_ITEM_COUNT:
        Add(TEXT("in your BAG: ", "バッグに:"));
        AddItem(param->arg1);
        Add(TEXT(" x", "×"));
        AddNumber(param->arg2);
        break;
    default: // the personality checks
        Add(TEXT("by chance", "うんしだい"));
        break;
    }
}

// Special. VAR_0x8004: party slot. VAR_0x8005: which evolution, from 0.
// VAR_RESULT: TRUE with the explanation in gStringVar4, or FALSE if there are
// no more. Every way to reach the same Pokémon is one explanation.
void QoL_EvolutionInfo(void)
{
    const struct Evolution *evos;
    enum Species species;
    u32 i, j, found = 0;
    bool32 first = TRUE;
    enum Species target = SPECIES_NONE;

    gSpecialVar_Result = FALSE;
    if (gSpecialVar_0x8004 >= PARTY_SIZE)
        return;
    species = GetMonData(&gPlayerParty[gSpecialVar_0x8004], MON_DATA_SPECIES);
    evos = GetSpeciesEvolutions(species);
    if (evos == NULL)
        return;

    for (i = 0; evos[i].method != EVOLUTIONS_END && target == SPECIES_NONE; i++)
    {
        if (!CanHappenHere(&evos[i]))
            continue;
        if (evos[i].method == EVO_SPIN && found > 0) // Milcery's many looks count once
            break;
        for (j = 0; j < i; j++)
        {
            if (evos[j].targetSpecies == evos[i].targetSpecies && CanHappenHere(&evos[j]))
                break;
        }
        if (j < i)
            continue;
        if (found++ == gSpecialVar_0x8005)
            target = evos[i].targetSpecies;
    }
    if (target == SPECIES_NONE)
        return;

    StringCopy(gStringVar4, GetSpeciesName(species));
    Add(TEXT(" to ", "から　"));
    Add(GetSpeciesName(target));
    Add(TEXT(": ", "へ:　"));
    for (i = 0; evos[i].method != EVOLUTIONS_END; i++)
    {
        if (evos[i].targetSpecies != target || !CanHappenHere(&evos[i]))
            continue;
        if (!first)
            Add(TEXT("; or ", "　または　"));
        first = FALSE;
        AddMethod(&evos[i]);
        if (evos[i].method == EVO_SPIN)
            break;
        for (j = 0; evos[i].params != NULL && evos[i].params[j].condition != CONDITIONS_END; j++)
            AddCondition(&evos[i].params[j]);
    }
    Add(TEXT(".", ""));
    BreakStringAutomatic(gStringVar4, EVO_TEXT_WIDTH, 2, FONT_NORMAL, SHOW_SCROLL_PROMPT);
    // Text after the end must not look like a Japanese alternate (QoL_LangStr)
    gStringVar4[StringLength(gStringVar4) + 1] = EOS;
    gSpecialVar_Result = TRUE;
}
