// [QoL] The Long Night (docs/LONG_NIGHT.md): small script helpers. The chapter
// keeps its story stage in VAR_QOL_NIGHT and 16 yes/no facts in
// VAR_QOL_NIGHT_BITS, because the hack is nearly out of free flags.
// Scripts: dev_scripts/seika/night.py.
#include "global.h"
#include "event_data.h"
#include "field_screen_effect.h"
#include "overworld.h"
#include "constants/flags.h"
#include "constants/vars.h"

#if IS_FRLG

#define NIGHT_LAMPS 5 // bits 0-4: the lamplighters' LITWICK

static u32 CountLitLamps(void)
{
    u32 bits = VarGet(VAR_QOL_NIGHT_BITS), n = 0;

    for (u32 i = 0; i < NIGHT_LAMPS; i++)
        n += (bits >> i) & 1;
    return n;
}

static u32 FenFlashLevel(void)
{
    u32 n = CountLitLamps();

    return n >= NIGHT_LAMPS ? 0 : 7 - n;
}

// VAR_0x8004: bit
void QoL_NightSet(void)
{
    VarSet(VAR_QOL_NIGHT_BITS, VarGet(VAR_QOL_NIGHT_BITS) | (1 << gSpecialVar_0x8004));
}

u16 QoL_NightTest(void)
{
    return (VarGet(VAR_QOL_NIGHT_BITS) >> gSpecialVar_0x8004) & 1;
}

// Hides an object (its flag in VAR_0x8005) once bit VAR_0x8004 is set.
void QoL_NightHide(void)
{
    if (QoL_NightTest())
        FlagSet(gSpecialVar_0x8005);
}

// Shows an object (its flag in VAR_0x8006) only from stage VAR_0x8004 to VAR_0x8005.
void QoL_NightStage(void)
{
    u32 stage = VarGet(VAR_QOL_NIGHT);

    if (stage < gSpecialVar_0x8004 || stage > gSpecialVar_0x8005)
        FlagSet(gSpecialVar_0x8006);
}

// Gloamfen: every lit lamp lets you see further.
void QoL_NightFenDark(void)
{
    SetFlashLevel(FenFlashLevel());
}

void QoL_NightFenBrighten(void) // use waitstate
{
    u32 level = FenFlashLevel();

    AnimateFlash(level);
    SetFlashLevel(level);
}

u16 QoL_NightLampsLeft(void)
{
    return NIGHT_LAMPS - CountLitLamps();
}

#else

void QoL_NightSet(void) {}
u16 QoL_NightTest(void) { return 0; }
void QoL_NightHide(void) {}
void QoL_NightStage(void) {}
void QoL_NightFenDark(void) {}
void QoL_NightFenBrighten(void) {}
u16 QoL_NightLampsLeft(void) { return 0; }

#endif
