// [QoL] Leveling help (HACK_NOTES.md, "Leveling"): the Level Coach in every
// Pokémon Center, the EXP speed, trainers that match your level, and the level
// caps after the Pokémon League. Scripts: data/scripts/qol_leveling.inc.
// Both settings live in VAR_QOL_LEVELING, which is 0 in older saves (all off).
#include "global.h"
#include "battle.h"
#include "caps.h"
#include "event_data.h"
#include "money.h"
#include "move.h"
#include "pokemon.h"
#include "qol_extras.h"
#include "qol_leveling.h"
#include "string_util.h"
#include "battle_util.h"
#include "constants/battle_move_effects.h"
#include "constants/opponents.h"
#include "constants/trainers.h"

#if IS_FRLG

#define EXP_SPEED_MASK      3 // bits 0-1: 0 normal, 1 x2, 2 x3
#define MATCH_SHIFT         2 // bits 2-3: 0 off, 1 bosses, 2 every trainer
#define MATCH_BOSSES        1
#define MATCH_ALL           2

#define COACH_BEHIND        5   // she trains Pokémon to this far below your strongest
#define COACH_PRICE         150 // per level

static u32 Setting(u32 which)
{
    return (VarGet(VAR_QOL_LEVELING) >> (which * MATCH_SHIFT)) & 3;
}

// Special. VAR_0x8004: 0 EXP speed, 1 matching trainers. VAR_RESULT: its value.
void QoL_LevelingGet(void)
{
    gSpecialVar_Result = Setting(gSpecialVar_0x8004);
}

// Special. Steps the setting in VAR_0x8004 through its three values.
void QoL_LevelingNext(void)
{
    u32 shift = gSpecialVar_0x8004 * MATCH_SHIFT;
    u32 next = (Setting(gSpecialVar_0x8004) + 1) % 3;

    VarSet(VAR_QOL_LEVELING, (VarGet(VAR_QOL_LEVELING) & ~(3 << shift)) | (next << shift));
    gSpecialVar_Result = next;
}

u32 QoL_ExpMultiplier(void)
{
    return 1 + min(Setting(0), 2);
}

// ------------------------------------------------------------ the Level Coach

static u32 StrongestLevel(void)
{
    u32 i, best = 0;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gPlayerParty[i];

        if (GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE && !GetMonData(mon, MON_DATA_IS_EGG))
            best = max(best, GetMonData(mon, MON_DATA_LEVEL));
    }
    return best;
}

static u32 CoachTarget(void)
{
    u32 best = StrongestLevel();
    u32 target = best > COACH_BEHIND ? best - COACH_BEHIND : 1;

    return min(target, GetCurrentLevelCap());
}

static u32 LevelsToTrain(u32 slot)
{
    struct Pokemon *mon = &gPlayerParty[slot];
    u32 target = CoachTarget(), level = GetMonData(mon, MON_DATA_LEVEL);

    if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE || GetMonData(mon, MON_DATA_IS_EGG) || level >= target)
        return 0;
    return target - level;
}

static u32 CoachLevels(void)
{
    u32 i, n = 0;

    if (gSpecialVar_0x8004 < PARTY_SIZE)
        return LevelsToTrain(gSpecialVar_0x8004);
    for (i = 0; i < PARTY_SIZE; i++)
        n += LevelsToTrain(i);
    return n;
}

// Special. VAR_0x8004: party slot, or PARTY_SIZE for everybody. Puts the target
// level in STR_VAR_2 and the price in STR_VAR_3. VAR_RESULT: is there anything to do?
void QoL_CoachCheck(void)
{
    ConvertIntToDecimalStringN(gStringVar2, CoachTarget(), STR_CONV_MODE_LEFT_ALIGN, 3);
    ConvertIntToDecimalStringN(gStringVar3, CoachLevels() * COACH_PRICE, STR_CONV_MODE_LEFT_ALIGN, 6);
    gSpecialVar_Result = CoachLevels() != 0;
}

static void TrainTo(struct Pokemon *mon, u32 target)
{
    enum Species species = GetMonData(mon, MON_DATA_SPECIES);
    u32 level = GetMonData(mon, MON_DATA_LEVEL);
    u32 exp = gExperienceTables[gSpeciesInfo[species].growthRate][target];

    SetMonData(mon, MON_DATA_EXP, &exp);
    CalculateMonStats(mon);
    while (++level <= target) // new moves only go into empty slots
    {
        enum Move move = MonTryLearningNewMoveAtLevel(mon, TRUE, level);

        while (move != MOVE_NONE && move != MON_HAS_MAX_MOVES)
            move = MonTryLearningNewMoveAtLevel(mon, FALSE, level);
    }
}

// Special. Same input. VAR_RESULT: FALSE if you can't pay.
void QoL_CoachTrain(void)
{
    u32 i, target = CoachTarget(), price = CoachLevels() * COACH_PRICE;

    gSpecialVar_Result = IsEnoughMoney(&gSaveBlock1Ptr->money, price);
    if (!gSpecialVar_Result)
        return;
    RemoveMoney(&gSaveBlock1Ptr->money, price);
    for (i = 0; i < PARTY_SIZE; i++)
    {
        if ((gSpecialVar_0x8004 >= PARTY_SIZE || i == gSpecialVar_0x8004) && LevelsToTrain(i) != 0)
            TrainTo(&gPlayerParty[i], target);
    }
}

// ------------------------------------------------ trainers that match your level

static bool32 IsBoss(u16 trainerId)
{
    switch (GetTrainerClassFromId(trainerId))
    {
    case TRAINER_CLASS_LEADER:
    case TRAINER_CLASS_ELITE_FOUR:
    case TRAINER_CLASS_CHAMPION:
    case TRAINER_CLASS_RIVAL:
    case TRAINER_CLASS_AQUA_ADMIN:
    case TRAINER_CLASS_AQUA_LEADER:
    case TRAINER_CLASS_MAGMA_ADMIN:
    case TRAINER_CLASS_MAGMA_LEADER:
    case TRAINER_CLASS_LEADER_FRLG:
    case TRAINER_CLASS_ELITE_FOUR_FRLG:
    case TRAINER_CLASS_CHAMPION_FRLG:
    case TRAINER_CLASS_RIVAL_EARLY_FRLG:
    case TRAINER_CLASS_RIVAL_LATE_FRLG:
    case TRAINER_CLASS_BOSS_FRLG:
    case TRAINER_CLASS_NOVA_ADMIN:
    case TRAINER_CLASS_NOVA_LEADER:
    case TRAINER_CLASS_UMBRA_ADMIN:
    case TRAINER_CLASS_UMBRA_BOSS:
        return TRUE;
    default:
        return trainerId == TRAINER_NIGHT_WREN;
    }
}

static enum Species EvolveForLevel(enum Species species, u32 level)
{
    u32 steps, i;

    for (steps = 0; steps < 2; steps++)
    {
        const struct Evolution *evos = GetSpeciesEvolutions(species);
        enum Species next = SPECIES_NONE;

        for (i = 0; evos != NULL && evos[i].method != EVOLUTIONS_END; i++)
        {
            if (evos[i].params != NULL || !IsSpeciesEnabled(evos[i].targetSpecies))
                continue;
            if ((evos[i].method == EVO_LEVEL && evos[i].param != 0 && evos[i].param <= level)
             || (evos[i].method == EVO_TRADE && level >= 40))
            {
                next = evos[i].targetSpecies;
                break;
            }
        }
        if (next == SPECIES_NONE)
            break;
        species = next;
    }
    return species;
}

static u32 MoveScore(struct Pokemon *mon, enum Species species, enum Move move)
{
    u32 score = GetMovePower(move);

    if (move == MOVE_NONE || GetMoveCategory(move) == DAMAGE_CATEGORY_STATUS || score <= 1)
        return 0;
    if (GetMoveAccuracy(move) != 0 && GetMoveAccuracy(move) < 75)
        return 0;
    if (MoveHasAdditionalEffectSelf(move, MOVE_EFFECT_RECHARGE) || IsExplosionMove(move))
        return 0;
    switch (GetMoveEffect(move))
    {
    case EFFECT_DREAM_EATER:
    case EFFECT_SNORE:
    case EFFECT_FOCUS_PUNCH:
    case EFFECT_LAST_RESORT:
    case EFFECT_BELCH:
    case EFFECT_SYNCHRONOISE:
    case EFFECT_FIRST_TURN_ONLY:
    case EFFECT_TWO_TURNS_ATTACK:
    case EFFECT_SEMI_INVULNERABLE:
    case EFFECT_SOLAR_BEAM:
    case EFFECT_MAX_HP_50_RECOIL:
    case EFFECT_CHLOROBLAST:
        return 0;
    default:
        break;
    }
    score *= GetMonData(mon, GetMoveCategory(move) == DAMAGE_CATEGORY_PHYSICAL ? MON_DATA_ATK : MON_DATA_SPATK);
    if (GetMoveType(move) == gSpeciesInfo[species].types[0] || GetMoveType(move) == gSpeciesInfo[species].types[1])
        score = score * 3 / 2;
    return score;
}

// The strongest move the Pokémon had or could know by now, of a type not picked yet.
static enum Move BestMove(struct Pokemon *mon, enum Species species, u32 level, const enum Move *old, u32 typesUsed)
{
    const struct LevelUpMove *learnset = GetSpeciesLevelUpLearnset(species);
    enum Move best = MOVE_NONE;
    u32 i, bestScore = 0;

    for (i = 0; i < MAX_MON_MOVES || learnset[i - MAX_MON_MOVES].move != LEVEL_UP_MOVE_END; i++)
    {
        enum Move move = i < MAX_MON_MOVES ? old[i] : learnset[i - MAX_MON_MOVES].move;
        u32 score;

        if (i >= MAX_MON_MOVES && learnset[i - MAX_MON_MOVES].level > level)
            continue;
        if (typesUsed & (1 << GetMoveType(move)))
            continue;
        score = MoveScore(mon, species, move);
        if (score > bestScore)
        {
            bestScore = score;
            best = move;
        }
    }
    return best;
}

// Up to three attacks of different types; its old moves fill what is left, so a
// boss keeps a trick or two.
static void ModernizeMoves(struct Pokemon *mon, enum Species species, u32 level)
{
    enum Move old[MAX_MON_MOVES], new[MAX_MON_MOVES] = {MOVE_NONE};
    u32 i, j, n = 0, typesUsed = 0;

    for (i = 0; i < MAX_MON_MOVES; i++)
        old[i] = GetMonData(mon, MON_DATA_MOVE1 + i);
    while (n < MAX_MON_MOVES - 1)
    {
        enum Move move = BestMove(mon, species, level, old, typesUsed);

        if (move == MOVE_NONE)
            break;
        typesUsed |= 1 << GetMoveType(move);
        new[n++] = move;
    }
    for (j = 0; j < 2; j++) // status moves first, then anything
    {
        for (i = 0; i < MAX_MON_MOVES && n < MAX_MON_MOVES; i++)
        {
            u32 k;

            if (old[i] == MOVE_NONE || (j == 0 && GetMoveCategory(old[i]) != DAMAGE_CATEGORY_STATUS))
                continue;
            for (k = 0; k < n && new[k] != old[i]; k++)
                ;
            if (k == n)
                new[n++] = old[i];
        }
    }
    for (i = 0; i < MAX_MON_MOVES; i++)
        SetMonMoveSlot(mon, new[i], i);
}

// Called for every trainer's party. Only ever raises levels: the strongest one
// matches your strongest, the rest stay a little behind it as before.
void QoL_MatchTrainerLevels(struct Pokemon *party, u16 trainerId)
{
    u32 i, ace = 0, mode = Setting(1), target = StrongestLevel();
    bool32 boss;

    if (mode == 0 || target == 0 || QoL_BossTowerActive())
        return;
    boss = IsBoss(trainerId);
    if (!boss && mode != MATCH_ALL)
        return;
    if (!boss)
        target = target > 3 ? target - 3 : 1;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&party[i], MON_DATA_SPECIES) != SPECIES_NONE)
            ace = max(ace, GetMonData(&party[i], MON_DATA_LEVEL));
    }
    if (target <= ace)
        return;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        enum Species species = GetMonData(&party[i], MON_DATA_SPECIES), evolved;
        u32 old = GetMonData(&party[i], MON_DATA_LEVEL), level, exp, hp;

        if (species == SPECIES_NONE)
            continue;
        level = target - min(ace - old, 5);
        if ((s32)level <= (s32)old)
            continue;
        evolved = EvolveForLevel(species, level);
        if (evolved != species)
        {
            SetMonData(&party[i], MON_DATA_SPECIES, &evolved);
            SetMonData(&party[i], MON_DATA_NICKNAME, GetSpeciesName(evolved));
            species = evolved;
        }
        exp = gExperienceTables[gSpeciesInfo[species].growthRate][level];
        SetMonData(&party[i], MON_DATA_EXP, &exp);
        CalculateMonStats(&party[i]);
        if (level >= old + 10)
            ModernizeMoves(&party[i], species, level);
        hp = GetMonData(&party[i], MON_DATA_MAX_HP);
        SetMonData(&party[i], MON_DATA_HP, &hp);
    }
}

// ------------------------------------------------------------ later level caps

// LEVEL CAPS after a Champion title: Seika's Gyms and League, Skyrift, then the
// Long Night. No cap once those are done.
u32 QoL_PostgameLevelCap(void)
{
    if (!FlagGet(FLAG_QOL_SEIKA_BADGE07))
        return 65; // Rime (never lower than the Champion you just beat)
    if (!FlagGet(FLAG_QOL_SEIKA_BADGE08))
        return 68; // Tomoe
    if (!FlagGet(FLAG_QOL_SEIKA_CHAMPION))
        return 78; // Seiji
    if (!FlagGet(FLAG_QOL_SKYRIFT_CLIMAX))
        return 80; // Vega
    if (VarGet(VAR_QOL_NIGHT) < 6)
        return 82; // Wren
    return MAX_LEVEL;
}

#else

void QoL_LevelingGet(void) {}
void QoL_LevelingNext(void) {}
u32 QoL_ExpMultiplier(void) { return 1; }
void QoL_CoachCheck(void) {}
void QoL_CoachTrain(void) {}
void QoL_MatchTrainerLevels(struct Pokemon *party, u16 trainerId) {}
u32 QoL_PostgameLevelCap(void) { return MAX_LEVEL; }

#endif
