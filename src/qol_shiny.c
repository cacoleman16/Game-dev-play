// [QoL] Making shiny Pokémon obvious (HACK_NOTES.md, "Shiny hunting"): the
// floating star and sparkles in the field, the gold star drawn next to names
// in battle, the party and the Boxes, and the Star Collector.
#include "global.h"
#include "battle.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_effect.h"
#include "field_player_avatar.h"
#include "field_weather.h"
#include "palette.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "qol_shiny.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "wild_encounter_ow.h"
#include "window.h"
#include "constants/event_objects.h"
#include "constants/field_effects.h"
#include "constants/songs.h"

// ------------------------------------------------------------- in the field

#define TAG_QOL_STAR            0x1190

#define SPARKLE_FRAMES          48 // one sparkle per shiny Pokémon this often
#define CHIME_SPARKLES          10 // a chime with every 10th sparkle

static const u32 sStar_Gfx[] = INCGFX_U32("graphics/field_effects/pics/qol_star.png", ".4bpp");
static const u16 sStar_Pal[] = INCGFX_U16("graphics/field_effects/pics/qol_star.png", ".gbapal");
static const struct SpriteFrameImage sStarImages[] = {{sStar_Gfx, sizeof(sStar_Gfx)}};
static const union AnimCmd sStarAnim[] = {ANIMCMD_FRAME(0, 1), ANIMCMD_END};
static const union AnimCmd *const sStarAnims[] = {sStarAnim};
static const struct OamData sStarOam =
{
    .shape = SPRITE_SHAPE(16x16),
    .size = SPRITE_SIZE(16x16),
    .priority = 1,
};

static void SpriteCB_ShinyStar(struct Sprite *sprite);
static void SpriteCB_ShinySparkle(struct Sprite *sprite);

static const struct SpriteTemplate sStarTemplate =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_QOL_STAR,
    .oam = &sStarOam,
    .anims = sStarAnims,
    .images = sStarImages,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_ShinyStar,
};

static EWRAM_DATA u8 sStarSprites[OBJECT_EVENTS_COUNT] = {0};
static EWRAM_DATA u8 sSparkleTimer = 0;
static EWRAM_DATA u8 sChimeTimer = 0;

#define sObjId  data[0]
#define sTimer  data[1]
#define sDx     data[2]
#define sDy     data[3]

static bool32 IsShinyMonObject(u32 i)
{
    struct ObjectEvent *obj = &gObjectEvents[i];

    return obj->active && IS_OW_MON_OBJ(obj) && OW_SHINY(obj) && obj->spriteId < MAX_SPRITES;
}

static bool32 IsHidden(u32 i)
{
    return gObjectEvents[i].invisible || gObjectEvents[i].offScreen || gSprites[gObjectEvents[i].spriteId].invisible;
}

static bool32 LoadShinyPalette(const struct SpritePalette *palette)
{
    if (IndexOfSpritePaletteTag(palette->tag) != 0xFF)
        return TRUE;
    if (CountFreePaletteSlots() == 0)
        return FALSE;
    FieldEffect_LoadFadedPalette((struct SpritePalette *)palette, COLOR_MAP_NONE);
    return TRUE;
}

// Follows the Pokémon. FALSE: it is gone, and so is the sprite.
static bool32 FollowMon(struct Sprite *sprite)
{
    struct Sprite *mon;

    if (!IsShinyMonObject(sprite->sObjId))
    {
        FieldEffectFreeGraphicsResources(sprite);
        return FALSE;
    }
    mon = &gSprites[gObjectEvents[sprite->sObjId].spriteId];
    sprite->x = mon->x + sprite->sDx;
    sprite->y = mon->y + sprite->sDy;
    sprite->x2 = mon->x2;
    sprite->y2 = mon->y2;
    sprite->invisible = IsHidden(sprite->sObjId);
    return TRUE;
}

static void SpriteCB_ShinyStar(struct Sprite *sprite)
{
    static const s8 sBob[] = {0, -1, -2, -3, -3, -2, -1, 0};

    if (FollowMon(sprite))
        sprite->y2 += sBob[(sprite->sTimer++ / 6) % ARRAY_COUNT(sBob)];
}

static void SpriteCB_ShinySparkle(struct Sprite *sprite)
{
    if (sprite->animEnded)
        FieldEffectFreeGraphicsResources(sprite);
    else
        FollowMon(sprite);
}

static void AddStar(u32 i)
{
    static const struct SpritePalette sPal = {sStar_Pal, TAG_QOL_STAR};
    struct Sprite *star = &gSprites[sStarSprites[i]];
    s32 top;
    u32 id;

    if (star->inUse && star->callback == SpriteCB_ShinyStar && star->sObjId == i)
        return;
    if (!LoadShinyPalette(&sPal))
        return;
    id = CreateSpriteAtEndUnchecked(&sStarTemplate, 0, 0, 0);
    if (id == MAX_SPRITES)
    {
        FieldEffectFreePaletteIfUnused(IndexOfSpritePaletteTag(TAG_QOL_STAR));
        return;
    }
    top = gSprites[gObjectEvents[i].spriteId].centerToCornerVecY;
    if (top < -16) // big sprites have more empty space above the Pokémon
        top += 8;
    star = &gSprites[id];
    star->coordOffsetEnabled = TRUE;
    star->sObjId = i;
    star->sDx = 0;
    star->sDy = top + 2;
    star->invisible = TRUE; // until the first callback
    sStarSprites[i] = id;
}

static void AddSparkle(u32 i)
{
    static const s8 sOffsets[][2] = {{-9, 2}, {9, -4}, {-4, -8}, {10, 5}, {0, 0}, {-11, -5}};
    static EWRAM_DATA u8 sNext = 0;
    const s8 *offset;
    struct Sprite *sprite;
    u32 id;

    if (!LoadShinyPalette(&gSpritePalette_GeneralFieldEffect0))
        return;
    id = CreateSpriteAtEndUnchecked(gFieldEffectObjectTemplatePointers[FLDEFFOBJ_SHINY_SPARKLE], 0, 0, 0);
    if (id == MAX_SPRITES)
    {
        FieldEffectFreePaletteIfUnused(IndexOfSpritePaletteTag(gSpritePalette_GeneralFieldEffect0.tag));
        return;
    }
    offset = sOffsets[sNext++ % ARRAY_COUNT(sOffsets)];
    sprite = &gSprites[id];
    sprite->callback = SpriteCB_ShinySparkle;
    sprite->coordOffsetEnabled = TRUE;
    sprite->oam.priority = 1;
    sprite->sObjId = i;
    sprite->sDx = offset[0];
    sprite->sDy = offset[1];
    sprite->invisible = TRUE;
}

// Every frame on the field. Shiny Pokémon keep sparkling; those that are not
// yours also have a gold star over them, and chime now and then.
void QoL_ShinyUpdate(void)
{
    u32 i;
    bool32 wild = FALSE;

    QoL_UpdateShinySpots();
    if (++sSparkleTimer < SPARKLE_FRAMES || gPaletteFade.active)
        return;
    sSparkleTimer = 0;
    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        if (!IsShinyMonObject(i))
            continue;
        if (gObjectEvents[i].localId != OBJ_EVENT_ID_FOLLOWER)
            AddStar(i);
        if (IsHidden(i))
            continue;
        AddSparkle(i);
        if (gObjectEvents[i].localId != OBJ_EVENT_ID_FOLLOWER)
            wild = TRUE;
    }
    if (!wild)
        sChimeTimer = 0;
    else if (++sChimeTimer >= CHIME_SPARKLES)
    {
        sChimeTimer = 0;
        if (!ArePlayerFieldControlsLocked() && !IsSEPlaying())
            PlaySE(SE_SHINY);
    }
}

#undef sObjId
#undef sTimer
#undef sDx
#undef sDy

// ------------------------------------------------------------ the gold star

static const char sStarRows[QOL_STAR_SIZE][QOL_STAR_SIZE + 1] =
{
    "....#....",
    "...#o#...",
    "...#o#...",
    "####o####",
    "#ooooooo#",
    ".#ooooo#.",
    ".#ooooo#.",
    "#oo###oo#",
    "###...###",
};

static void DrawStar(u32 id, u32 x, u32 y, u32 outline, u32 fill, bool32 onSprite)
{
    u32 row, col, end;

    for (row = 0; row < QOL_STAR_SIZE; row++)
    {
        for (col = 0; col < QOL_STAR_SIZE; col = end)
        {
            u32 color = sStarRows[row][col] == '#' ? outline : fill;

            for (end = col + 1; end < QOL_STAR_SIZE && sStarRows[row][end] == sStarRows[row][col]; end++)
                ;
            if (sStarRows[row][col] == '.')
                continue;
            if (onSprite)
                FillSpriteRectColor(id, x + col, y + row, end - col, 1, color);
            else
                FillWindowPixelRect(id, PIXEL_FILL(color), x + col, y + row, end - col, 1);
        }
    }
}

void QoL_DrawStarOnWindow(u32 windowId, u32 x, u32 y, u32 outline, u32 fill)
{
    DrawStar(windowId, x, y, outline, fill, FALSE);
}

void QoL_DrawStarOnSprite(u32 spriteId, u32 x, u32 y, u32 outline, u32 fill)
{
    DrawStar(spriteId, x, y, outline, fill, TRUE);
}

// ---------------------------------------------------------------- in battle

// A shiny wild Pokémon is out (and the player can see what it is).
bool32 QoL_ShinyWildInBattle(void)
{
    if ((gBattleTypeFlags & BATTLE_TYPE_TRAINER) || IsGhostBattleWithoutScope())
        return FALSE;
    for (enum BattlerId battler = 0; battler < gBattlersCount; battler++)
    {
        struct Pokemon *mon;

        if (IsOnPlayerSide(battler))
            continue;
        mon = GetBattlerMon(battler);
        if (GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE && GetMonData(mon, MON_DATA_HP) != 0 && GetMonData(mon, MON_DATA_IS_SHINY))
            return TRUE;
    }
    return FALSE;
}

// ------------------------------------------------------- the Star Collector

// Special. VAR_RESULT: how many kinds of shiny Pokémon the player has, in the
// party and the Boxes. STR_VAR_1: the same as text.
void QoL_CountShinyKinds(void)
{
    static EWRAM_DATA u8 sSeen[(NUM_SPECIES + 7) / 8] = {0};
    u32 i, box, count = 0;

    memset(sSeen, 0, sizeof(sSeen));
    for (box = 0; box <= TOTAL_BOXES_COUNT; box++)
    {
        for (i = 0; i < (box == TOTAL_BOXES_COUNT ? PARTY_SIZE : IN_BOX_COUNT); i++)
        {
            struct BoxPokemon *mon = box == TOTAL_BOXES_COUNT ? &gPlayerParty[i].box : GetBoxedMonPtr(box, i);
            enum Species species = GetBoxMonData(mon, MON_DATA_SPECIES);
            u32 dex;

            if (species == SPECIES_NONE || !GetBoxMonData(mon, MON_DATA_IS_SHINY) || GetBoxMonData(mon, MON_DATA_IS_EGG))
                continue;
            dex = SpeciesToNationalPokedexNum(species);
            if (!(sSeen[dex / 8] & (1 << (dex % 8))))
            {
                sSeen[dex / 8] |= 1 << (dex % 8);
                count++;
            }
        }
    }
    gSpecialVar_Result = count;
    ConvertIntToDecimalStringN(gStringVar1, count, STR_CONV_MODE_LEFT_ALIGN, 3);
}
