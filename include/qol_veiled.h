#ifndef GUARD_QOL_VEILED_H
#define GUARD_QOL_VEILED_H

// [QoL] Rift Dens, outbreaks and the Veiled Isles (docs/VEILED_ISLES.md)
enum Species QoL_PickWildSpecies(enum Species species, u32 *level, bool32 isLand);
u32 QoL_OutbreakShinyRolls(void);
void QoL_WildSpeciesDone(void);
bool32 QoL_InOutbreakArea(void);
bool32 QoL_InMirage(void);
bool32 QoL_CupIsDoubles(void);
bool32 QoL_InCupBattle(void);
void QoL_CupChangeParty(struct Pokemon *party);
void QoL_CupSetLevel(u32 level);
void QoL_SafariStep(void);

#endif // GUARD_QOL_VEILED_H
