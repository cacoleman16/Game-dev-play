# The Long Night

A chapter that starts after Team Umbra is beaten (docs/VEILED_COAST.md). Written
in `dev_scripts/seika/night.py`; engine helpers in `src/qol_night.c`.

## Story

Umbra's ONYX used to talk to somebody in the dark. It was WREN, the brother of
LILAC, the little ghost of Veilhaven's manor. Sixty years ago they were playing
hide and seek when the snow took her. WREN was counting. He rowed to the
Moonless Spire to beg the moon for her, fell asleep, and has been counting ever
since. Lately he counts out loud, and everybody nearby falls asleep and counts
along. DARKRAI isn't the villain: it has held his nightmare shut for sixty years.

1. **Veilhaven beach** - SLATE and JET, done with crime, offer a boat ride.
2. **Lullwater** - a sleeping harbor. MARGO, LILAC's old friend, asks for help.
3. **Gloamfen** - pitch dark. Wake five LITWICK; each one widens your light.
4. **Pick a guide** - SLATE takes the Hushed Grotto, JET the Waking Ridge. Your
   guide meets their own nightmare at the end, you fight it, and they give you
   an Ability Patch. The other road stays open to explore.
5. **Moonless Spire** - touch four moon stones in the order the verse tells
   (new, crescent, half, full). A mistake wakes a DUSCLOPS.
6. **The dream** - Veilhaven in the snow. Find LILAC three times, then face WREN
   (six Pokemon, Lv. 79-82).
7. **Your words end it**:
   - *"Open your eyes."* WREN wakes as an old man and goes to MARGO. He gives you
     a shiny SMEARGLE. CRESSELIA is at the top of the spire.
   - *"She's behind you."* He leaves with LILAC. MARGO gives you a shiny
     FROSLASS. DARKRAI is at the top of the spire.

   Catch the first legendary and the other one appears in Gloamfen's ring of
   stones, so both endings give both (Lv. 75).

Afterwards the town wakes up, the sun shines and the manor's portrait changes.
The stone at the top of the spire lets you dream: rematches against ONYX, VEGA,
SEIJI, SIRIUS and WREN (those you have beaten once) for two Exp. Candy XL and a
Bottle Cap each time.

## Technical notes

- `VAR_QOL_NIGHT` (0x40DE) is the story stage, 0-6. `VAR_QOL_NIGHT_BITS`
  (0x40DF) holds yes/no facts (lamps, route, ending, item balls); see the top of
  `night.py`. Both were unused, so older saves start the chapter at 0.
- The maps are in a second map group, `gMapGroup_Night`: a group holds at most
  127 maps and the Seika one is nearly full. New maps can set `m.group`.
- Outdoors with weather, fade with `fadescreenswapbuffers`. A plain `fadescreen`
  back from black leaves shaded maps too dark.
