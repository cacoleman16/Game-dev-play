#ifndef GUARD_QOL_SHINY_H
#define GUARD_QOL_SHINY_H

#define QOL_STAR_SIZE 9

void QoL_ShinyUpdate(void);
bool32 QoL_ShinyWildInBattle(void);
void QoL_DrawStarOnWindow(u32 windowId, u32 x, u32 y, u32 outline, u32 fill);
void QoL_DrawStarOnSprite(u32 spriteId, u32 x, u32 y, u32 outline, u32 fill);

#endif // GUARD_QOL_SHINY_H
