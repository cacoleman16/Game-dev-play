"""The Veiled Isles (docs/VEILED_ISLES.md): Veilhaven, the Safari Reserve, the
Haunted Manor, Frostveil Peak, the Mirage Dungeon, the Champions' Cup and Team
Umbra's story; also puts the Rift Dens and Swarm Rangers on older maps. Comes
last in build.py, so every flag, trainer and map before it keeps its number.
Engine side: src/qol_veiled.c.
"""
import json
import os
import random
import re
import textwrap

import common as c
import duskpeak
import silkhollow as silk
import skyrift as sky
import skyrift_story as story
import tidal
from common import g, add, door, wild, mapsec, trainer, flag, link

SEC_TOWN = mapsec('MAPSEC_VEILED_VEILHAVEN', 'VEILHAVEN')
SEC_SAFARI = mapsec('MAPSEC_VEILED_SAFARI_RESERVE', 'SAFARI RESERVE')
SEC_MANOR = mapsec('MAPSEC_VEILED_MANOR', 'HAUNTED MANOR')
SEC_FROST = mapsec('MAPSEC_VEILED_FROSTVEIL', 'FROSTVEIL PEAK')
SEC_MIRAGE = mapsec('MAPSEC_VEILED_MIRAGE', 'MIRAGE DUNGEON')
SEC_CUP = mapsec('MAPSEC_VEILED_CUP', 'CHAMPIONS\' CUP')
SEC_BASE = mapsec('MAPSEC_VEILED_UMBRA_BASE', 'UMBRA BASE')
GEO = [  # section, Fly map cell, kind, Japanese name
    (SEC_TOWN, 4, 12, 'town', 'ベールみなと'), (SEC_SAFARI, 5, 12, 'route', 'サファリほごく'),
    (SEC_MANOR, 3, 12, 'route', 'ゆうれいやしき'), (SEC_FROST, 4, 11, 'route', 'こおりベールやま'),
    (SEC_MIRAGE, 3, 13, 'route', 'まぼろしダンジョン'), (SEC_CUP, 5, 11, 'route', 'チャンピオンズカップ'),
    (SEC_BASE, 5, 13, 'route', 'アンブラだんアジト'),
]

FLY = flag('FLAG_QOL_VEILED_FLY', 'visited Veilhaven (Fly)')
KYUREM = flag('FLAG_QOL_VEILED_KYUREM', 'Kyurem left Frostveil Summit')
LILAC = flag('FLAG_QOL_VEILED_LILAC', 'said goodbye to Lilac')
SPA = flag('FLAG_QOL_VEILED_SPA', 'got the hot spring keeper\'s gift')
CUP1 = flag('FLAG_QOL_VEILED_CUP', 'won the first Champions\' Cup')
I_SAFARI = flag('FLAG_QOL_VEILED_ITEM_SAFARI', 'item ball')
I_MANOR = flag('FLAG_QOL_VEILED_ITEM_MANOR', 'item ball')
I_MANOR2 = flag('FLAG_QOL_VEILED_ITEM_MANOR_2F', 'item ball')
I_CAVE = flag('FLAG_QOL_VEILED_ITEM_CAVE', 'item ball')
I_SUMMIT = flag('FLAG_QOL_VEILED_ITEM_SUMMIT', 'item ball')
I_BASE = flag('FLAG_QOL_VEILED_ITEM_BASE', 'item ball')
STAR_PRIZES = [flag('FLAG_QOL_STAR_PRIZE_%d' % n, 'Star Collector: prize for %d kinds of shiny Pokémon' % n) for n in (1, 3, 6, 10, 15)]


def wrap(en):
    """Re-break pages that have a line too long for the text box."""
    pages = []
    for page in en.split('\f'):
        if max(len(re.sub(r'\{[A-Z_]+ ?\d*\}', '', line)) for line in page.split('\n')) > c.LINE_MAX:
            page = '\n'.join(textwrap.wrap(page.replace('\n', ' '), c.LINE_MAX, break_on_hyphens=False))
        pages.append(page)
    return '\f'.join(pages)


def text(m, label, en, ja):
    tidal.text(m, label, wrap(en), ja)


def npc(m, gfx, x, y, who, en, ja, move='MOVEMENT_TYPE_FACE_DOWN'):
    tidal.npc(m, gfx, x, y, who, wrap(en), ja, move)


def sign(m, x, y, who, en, ja):
    tidal.sign(m, x, y, who, wrap(en), ja)


M = 'MAP_VEILED_'
TOWN, SAFARI = M + 'VEILHAVEN', M + 'SAFARI_RESERVE'
MANOR1, MANOR2, CELLAR = M + 'MANOR_1F', M + 'MANOR_2F', M + 'MANOR_CELLAR'
VILLAGE, CAVE, SUMMIT = M + 'FROSTVEIL_VILLAGE', M + 'FROSTVEIL_CAVE', M + 'FROSTVEIL_SUMMIT'
MIRAGE = [M + 'MIRAGE_' + k for k in ('ICE', 'GRAVES', 'RUINS', 'LAB', 'GLADE')]     # as in src/qol_veiled.c
ARENA, BASE1, BASE2 = M + 'CUP_ARENA', M + 'UMBRA_BASE', M + 'UMBRA_THRONE'
P = 'QoL_Veiled'
CIN = 'LAYOUT_CINNABAR_ISLAND'
VERM = 'LAYOUT_VERMILION_CITY'
STAGE = 'VAR_QOL_UMBRA'     # 0 new, 1 reserve saved, 2 manor cleared, 3 summit cleared, 4 has the prism, 5 Umbra beaten

UMBRA_M = ('GRUNT', 'Team Umbra', 'Qol Umbra M', 'Male')
UMBRA_F = ('GRUNT', 'Team Umbra', 'Qol Umbra F', 'Female')
SLATE = ('SLATE', 'Umbra Admin', 'Qol Slate', 'Male')
JET = ('JET', 'Umbra Admin', 'Qol Jet', 'Female')
ONYX = ('ONYX', 'Umbra Boss', 'Qol Onyx', 'Female')


def umbra(const, who, *mons):
    name, cls, pic, gender = who
    items = 'Full Restore / Full Restore' if cls != 'Team Umbra' else None
    trainer(const, name, cls, pic, gender, sky.party(*mons), music='Intense', items=items)


def foe(m, gfx, x, y, who, move, sight, const, intro, defeat, post):
    """A trainer who spots you; each text is (English, Japanese)."""
    label = '%s_EventScript_%s' % (m.name, who)
    t = '%s_Text_%s' % (m.name, who)
    m.objects.append(g.obj(gfx, x, y, label, move=move, trainer='TRAINER_TYPE_NORMAL', sight=sight))
    m.scripts += ('%s::\n\ttrainerbattle_single %s, %sIntro, %sDefeat\n\tmsgbox %sPost, MSGBOX_AUTOCLOSE\n\tend\n\n'
                  % (label, const, t, t, t))
    for k, v in (('Intro', intro), ('Defeat', defeat), ('Post', post)):
        text(m, t + k, *v)


def ball(m, x, y, item, flg):
    n = '%s_EventScript_Item' % m.name
    m.objects.append(g.obj('OBJ_EVENT_GFX_ITEM_BALL', x, y, n, flag=flg))
    m.scripts += '%s::\n\tfinditem %s\n\tend\n\n' % (n, item)


def script(m, who, body):
    """A labelled script; %N is the map's name."""
    m.scripts += '%s_EventScript_%s::\n%s\n' % (m.name, who, body.replace('%N', m.name).strip('\n') + '\n')


def talk(m, gfx, x, y, who, body, move='MOVEMENT_TYPE_FACE_DOWN', **kw):
    m.objects.append(g.obj(gfx, x, y, '%s_EventScript_%s' % (m.name, who), move=move, **kw))
    script(m, who, body)


def tx(m, key, en, ja):
    text(m, '%s_Text_%s' % (m.name, key), en, ja)


def on_transition(m, body):
    m.map_scripts.append(('MAP_SCRIPT_ON_TRANSITION', m.name + '_OnTransition'))
    m.scripts += '%s_OnTransition::\n%s\tend\n\n' % (m.name, body.replace('%N', m.name).lstrip('\n'))


def cave_door(cv, x, y):
    cv.put(x, y, 0x0A9, 3 << 12)
    cv.cls[y][x] = 'fixed'


# --------------------------------------------------------------- Veilhaven

def town_canvas():
    cv = g.Canvas(44, 40, 'gTileset_CinnabarIsland', seed=301)
    cv.forest(0, 0, 4, 32)
    cv.forest(40, 0, 4, 24)
    cv.forest(40, 28, 4, 4)
    sky.rock(cv, 4, 0, 36, 6)
    cave_door(cv, 22, 5)
    cv.rect(0, 33, 44, 7, 'sea')
    cv.rect(4, 29, 36, 4, 'beach')
    cv.rect(21, 6, 3, 24, 'path')
    cv.rect(7, 13, 28, 2, 'path')
    cv.rect(24, 25, 20, 2, 'path')
    cv.stamp(CIN, 5, 0, 7, 5, 6, 8)            # the manor, door (9,11)
    cv.stamp(CIN, 5, 6, 7, 5, 29, 8)           # the Cup's dome, door (32,11)
    for x, y in ((6, 12), (7, 12), (29, 12), (30, 12), (31, 12)):
        cv.put(x, y, 0x001, 3 << 12)
    for x, y, w, h in ((13, 9, 3, 2), (25, 9, 3, 2), (17, 17, 3, 2), (25, 17, 3, 2), (33, 21, 4, 2), (6, 17, 4, 1)):
        cv.rect(x, y, w, h, 'flowers')
    for x, y in ((4, 14), (4, 20), (18, 8), (38, 14), (38, 18), (17, 26)):
        cv.tree(x, y)
    sky.boulders(cv, ((5, 23), (11, 23), (5, 27), (11, 27), (8, 22)))
    for x, y in ((13, 12), (28, 13), (20, 8), (25, 24)):
        cv.put(x, y, g.SIGN)
    g.pier(cv, 21, 31, 3, 6)
    return cv


def town(m):
    w_manor = door(m, 9, 11, MANOR1, 0)
    w_cup = door(m, 32, 11, ARENA, 0)
    door(m, 22, 5, VILLAGE, 0)
    w_pc = c.build_at(m.layout, m, c.PC, 12, 17, 'MAP_SEIKA_VEILHAVEN_POKEMON_CENTER_1F', 1)
    w_mart = c.build_at(m.layout, m, c.MART, 28, 18, 'MAP_SEIKA_VEILHAVEN_MART', 1)
    assert (w_manor, w_cup) == (0, 1)
    c.pokecenter('Veilhaven', SEC_TOWN, m, w_pc, 'HEAL_LOCATION_VEILED_VEILHAVEN')
    pc = c.MAPS[-2]
    pc.objects.append(g.obj('OBJ_EVENT_GFX_SCIENTIST', 0, 4, 'QoL_EventScript_EvolutionExpert', move='MOVEMENT_TYPE_FACE_RIGHT'))
    pc.objects.append(g.obj('OBJ_EVENT_GFX_DAISY', 0, 2, 'QoL_EventScript_EggHelper'))
    c.mart('Veilhaven', SEC_TOWN, m, w_mart,
           ['ITEM_ULTRA_BALL', 'ITEM_DUSK_BALL', 'ITEM_BEAST_BALL', 'ITEM_FULL_RESTORE', 'ITEM_MAX_POTION', 'ITEM_REVIVE',
            'ITEM_FULL_HEAL', 'ITEM_MAX_ELIXIR', 'ITEM_MAX_REPEL', 'ITEM_LURE'])
    sign(m, 13, 12, 'SignManor', 'THE OLD MANOR\nEmpty for sixty years. KEEP OUT!', 'ふるい　おやしき\\n60ねん　あきや。　たちいり　きんし！')
    sign(m, 28, 13, 'SignCup', 'CHAMPIONS\' CUP STADIUM\nProud sponsor: MADAM ONYX', 'チャンピオンズカップ　スタジアム\\nスポンサー:　マダム・オニキス')
    sign(m, 20, 8, 'SignPeak', 'NORTH: FROSTVEIL PEAK\nBeware of the ice!', 'きた:　こおりベールやま\\nこおりに　ちゅうい！')
    sign(m, 25, 24, 'SignTown', 'VEILHAVEN\nThe harbor behind the mist\fEAST: SAFARI RESERVE', 'ベールみなと\\nきりの　むこうの　みなとまち\\pひがし:　サファリほごく')
    npc(m, 'OBJ_EVENT_GFX_FISHER', 27, 30, 'Fisher',
        'The mist here hides a lot. Ghosts\nin the manor, ice on the peak...\fAnd people in violet coats who\nnever say hello.',
        'ここの　きりは　いろいろ　かくしてる。　やしきの　ゆうれい　やまの　こおり‥\\pそれに　あいさつも　しない　むらさきの　コートの　れんちゅう。')
    npc(m, 'OBJ_EVENT_GFX_LITTLE_BOY_FRLG', 18, 15, 'Boy',
        'My LILLIPUP went missing at the\nRESERVE. Lots of POKéMON have!', 'ぼくの　ヨーテリーが　ほごくで　いなくなった。　みんなの　ポケモンも　だよ！', 'MOVEMENT_TYPE_WANDER_AROUND')
    npc(m, 'OBJ_EVENT_GFX_OLD_WOMAN_FRLG', 35, 16, 'OldWoman',
        'Sixty years ago a little girl\nlived in the manor. She loved\nsnow. She loved it too much.',
        '60ねんまえ　あの　やしきに　ちいさな　おんなのこが　いた。　ゆきが　だいすきでね。　すきすぎたのよ。')
    # the manor stays shut until the reserve is safe
    m.objects.append(g.obj('OBJ_EVENT_GFX_POLICEMAN', 9, 12, m.name + '_EventScript_Guard', flag='FLAG_TEMP_1'))
    on_transition(m, '\tsetflag %s\n\tcall_if_ge %s, 1, %%N_ManorOpen\n' % (FLY, STAGE))
    m.scripts += '%s_ManorOpen::\n\tsetflag FLAG_TEMP_1\n\treturn\n\n' % m.name
    script(m, 'Guard', '\tmsgbox %N_Text_Guard, MSGBOX_NPC\n\tend\n')
    tx(m, 'Guard', 'The manor is off limits. People\nhear a ghost crying in there!\fIf you want to help, POKéMON are\nvanishing in the SAFARI RESERVE,\neast of town.',
       'やしきは　たちいり　きんしです。　ゆうれいの　なきごえが　するんです！\\pまちの　ひがしの　サファリほごくで　ポケモンが　きえています。　そちらを　たすけてください。')
    # ferry
    m.objects.append(g.obj('OBJ_EVENT_GFX_SAILOR_FRLG', 22, 36, P + '_EventScript_Sailor', move='MOVEMENT_TYPE_FACE_UP'))
    m.scripts += (
        P + '_EventScript_Sailor::\n\tlock\n\tfaceplayer\n\tmessage QoL_Skyrift_Ferry_Text_Where\n\twaitmessage\n'
        '\tdynmultipush QoL_Skyrift_Ferry_Text_Vermilion, 0\n\tcall_if_set FLAG_QOL_STARFALL_DONE, QoL_Tidal_PushLanternport\n'
        '\tdynmultipush QoL_Tidal_Text_Dest, 3\n\tcall QoL_Tidal_PushSkyrift\n\tdynmultipush QoL_Text_DestCancel, 9\n'
        '\tdynmultistack 0, 0, FALSE, 5, FALSE, 0, DYN_MULTICHOICE_CB_NONE\n'
        '\tswitch VAR_RESULT\n\tcase 0, QoL_EventScript_SailToKanto\n\tcase 1, QoL_EventScript_SailToSeika\n'
        '\tcase 2, QoL_EventScript_SailToSkyrift\n\tcase 3, QoL_EventScript_SailToTidal\n\tmsgbox QoL_Text_TidalComeBack, MSGBOX_DEFAULT\n\trelease\n\tend\n\n'
        'QoL_EventScript_PushVeiled::\n\tgoto_if_unset FLAG_SYS_GAME_CLEAR, Common_EventScript_NopReturn\n'
        '\tdynmultipush ' + P + '_Text_Dest, 10\n\treturn\n\n'
        'QoL_EventScript_SailToVeiled::\n\tcall QoL_EventScript_SetSail\n\twarp ' + TOWN + ', 22, 34\n\twaitstate\n\trelease\n\tend\n\n')
    text(m, P + '_Text_Dest', 'VEILED ISLES', 'ベールしょとう')
    m.objects.append(g.obj('OBJ_EVENT_GFX_SS_TIDAL', 22, 38, '0x0', move='MOVEMENT_TYPE_FACE_RIGHT', elevation=1))
    wild(TOWN, 'gVeiled_Veilhaven',
         water=[('TENTACRUEL', 50, 54), ('FRILLISH', 50, 54), ('PELIPPER', 50, 54), ('MANTINE', 52, 56), ('LAPRAS', 54, 58)],
         fishing=[('MAGIKARP', 40, 45), ('TENTACOOL', 40, 45), ('CARVANHA', 45, 50), ('SKRELP', 45, 50), ('CLAUNCHER', 45, 50),
                  ('SHARPEDO', 50, 55), ('SKRELP', 50, 55), ('DHELMISE', 50, 55), ('GYARADOS', 52, 56), ('DRAGALGE', 52, 56)])
    mirage_gate(m)


# ----------------------------------------------------------- Safari Reserve

#            x, y of the two Pokémon in each habitat, same order as sSafariMons
SPOTS = [(9, 9), (15, 13), (27, 9), (35, 13), (44, 13), (55, 12), (10, 38), (24, 38), (30, 28), (37, 31), (47, 28), (54, 31)]


def safari_canvas():
    cv = g.Canvas(62, 46, 'gTileset_SeviiIslands67', seed=311)
    cv.forest(0, 0, 62, 4)
    cv.forest(0, 4, 4, 14)
    cv.forest(0, 24, 4, 14)
    cv.forest(58, 4, 4, 34)
    cv.rect(0, 40, 62, 6, 'sea')
    cv.rect(4, 36, 24, 4, 'beach')             # shore, south-west
    cv.rect(0, 20, 56, 2, 'path')
    for x, y, h in ((12, 14, 6), (31, 14, 6), (49, 14, 6), (12, 22, 14), (33, 22, 7), (50, 22, 4)):
        cv.rect(x, y, 2, h, 'path')
    # meadow
    cv.rect(6, 6, 12, 3, 'tall'); cv.rect(6, 14, 4, 3, 'tall'); cv.rect(16, 14, 3, 3, 'flowers')
    # forest
    for x, y in ((22, 6), (24, 6), (30, 6), (36, 6), (22, 12), (28, 10), (32, 8), (36, 10), (24, 14), (38, 14)):
        cv.tree(x, y)
    cv.rect(26, 12, 3, 3, 'tall'); cv.rect(34, 15, 4, 3, 'tall')
    # pond
    cv.pond(46, 6, 9, 5)
    cv.rect(42, 14, 4, 3, 'tall'); cv.rect(52, 14, 4, 2, 'flowers')
    # hedges of trees between the habitats
    for y in range(4, 16, 2):
        cv.tree(20, y); cv.tree(40, y)
    for y in range(24, 40, 2):
        cv.tree(28, y); cv.tree(42, y)
    # shore dunes
    cv.rect(5, 26, 6, 3, 'tall'); cv.rect(17, 27, 8, 4, 'tall')
    # rocks
    sky.rock(cv, 31, 32, 4, 3); sky.rock(cv, 37, 25, 4, 3)
    sky.boulders(cv, ((32, 26), (35, 29), (39, 34), (31, 36), (36, 36), (40, 30)))
    # garden
    for x, y, w, h in ((45, 25, 4, 2), (53, 25, 4, 3), (45, 30, 5, 2), (52, 33, 5, 2), (46, 34, 4, 2)):
        cv.rect(x, y, w, h, 'flowers')
    for x, y in ((6, 19), (14, 19), (30, 19), (48, 19), (14, 22), (35, 22), (52, 22)):
        cv.put(x, y, g.SIGN)
    return cv


def safari(m):
    n = m.name
    for i, (x, y) in enumerate(SPOTS):
        m.objects.append(g.obj('OBJ_EVENT_GFX_VAR_%X' % i, x, y, '%s_EventScript_Mon%d' % (n, i), move='MOVEMENT_TYPE_WANDER_AROUND',
                               rx=2, ry=2, flag='FLAG_TEMP_%X' % (i + 1)))
        script(m, 'Mon%d' % i, '\tsetvar VAR_TEMP_1, %d\n\tsetvar VAR_TEMP_3, %d\n\tgoto %%N_Mon\n' % (i, i + 1))
    on_transition(m, '\tspecial QoL_SafariFill\n\tcall_if_ge %s, 1, %%N_Safe\n' % STAGE)
    m.scripts += '%s_Safe::\n\tsetflag FLAG_TEMP_E\n\treturn\n\n' % n
    m.scripts += '''%N_Mon::
	lock
	copyvar VAR_0x8004, VAR_TEMP_1
	special QoL_SafariLook
	playmoncry VAR_0x8005, CRY_MODE_NORMAL
%N_MonAsk::
	copyvar VAR_0x8004, VAR_TEMP_1
	special QoL_SafariLook
	switch VAR_0x8006
	case 0, %N_MonNervous
	case 1, %N_MonWary
	message %N_Text_MonCalm
	goto %N_MonMenu
%N_MonNervous::
	message %N_Text_MonNervous
	goto %N_MonMenu
%N_MonWary::
	message %N_Text_MonWary
%N_MonMenu::
	waitmessage
	dynmultipush %N_Text_ThrowBall, 2
	dynmultipush %N_Text_Bait, 0
	dynmultipush %N_Text_Sneak, 1
	dynmultipush %N_Text_BackOff, 9
	dynmultistack 0, 0, FALSE, 4, FALSE, 2, DYN_MULTICHOICE_CB_NONE
	goto_if_gt VAR_RESULT, 2, %N_MonLeave
	copyvar VAR_TEMP_2, VAR_RESULT
	copyvar VAR_0x8004, VAR_TEMP_1
	copyvar VAR_0x8005, VAR_TEMP_2
	special QoL_SafariAct
	copyvar VAR_TEMP_4, VAR_RESULT
	copyvar VAR_0x8004, VAR_TEMP_1
	special QoL_SafariLook
	goto_if_eq VAR_TEMP_4, 3, %N_MonNone
	call_if_eq VAR_TEMP_2, 2, %N_MonThrow
	switch VAR_TEMP_4
	case 2, %N_MonRan
	case 4, %N_MonCaught
	case 5, %N_MonNoRoom
	case 6, %N_MonFree
	goto_if_eq VAR_TEMP_2, 1, %N_MonSneaked
	msgbox %N_Text_Ate, MSGBOX_DEFAULT
	goto %N_MonAsk

%N_MonSneaked::
	msgbox %N_Text_Sneaked, MSGBOX_DEFAULT
	goto %N_MonAsk

%N_MonThrow::
	closemessage
	playse SE_BALL_THROW
	delay 30
	playse SE_BALL
	delay 40
	playse SE_BALL
	delay 40
	return

%N_MonFree::
	msgbox %N_Text_Free, MSGBOX_DEFAULT
	goto %N_MonAsk

%N_MonRan::
	playse SE_FLEE
	msgbox %N_Text_Ran, MSGBOX_DEFAULT
	goto %N_MonGone

%N_MonCaught::
	playfanfare MUS_RG_CAUGHT_INTRO
	message %N_Text_Caught
	waitmessage
	waitfanfare
	waitbuttonpress
%N_MonGone::
	closemessage
	removeobject VAR_TEMP_3
	release
	end

%N_MonNone::
	msgbox %N_Text_None, MSGBOX_DEFAULT
	release
	end

%N_MonNoRoom::
	msgbox %N_Text_NoRoom, MSGBOX_DEFAULT
%N_MonLeave::
	closemessage
	release
	end

'''.replace('%N', n)
    tx(m, 'MonCalm', '{STR_VAR_1} is relaxed.\nBALLS {STR_VAR_2}  BAIT {STR_VAR_3}', '{STR_VAR_1}は　のんびりしている。\\nボール{STR_VAR_2}　エサ{STR_VAR_3}')
    tx(m, 'MonWary', '{STR_VAR_1} is watching you.\nBALLS {STR_VAR_2}  BAIT {STR_VAR_3}', '{STR_VAR_1}が　こちらを　みている。\\nボール{STR_VAR_2}　エサ{STR_VAR_3}')
    tx(m, 'MonNervous', '{STR_VAR_1} is about to bolt!\nBALLS {STR_VAR_2}  BAIT {STR_VAR_3}', '{STR_VAR_1}は　いまにも　にげそうだ！\\nボール{STR_VAR_2}　エサ{STR_VAR_3}')
    tx(m, 'ThrowBall', 'SAFARI BALL', 'サファリボール')
    tx(m, 'Bait', 'TOSS BAIT', 'エサを　なげる')
    tx(m, 'Sneak', 'SNEAK CLOSER', 'しのびよる')
    tx(m, 'BackOff', 'BACK OFF', 'はなれる')
    tx(m, 'Ate', '{STR_VAR_1} munched the bait\nand calmed down.', '{STR_VAR_1}は　エサを　たべて　おちついた。')
    tx(m, 'Sneaked', 'You crept closer to {STR_VAR_1}.\nEasy does it...', '{STR_VAR_1}に　そっと　ちかづいた‥')
    tx(m, 'Free', '{STR_VAR_1} broke free!', '{STR_VAR_1}が　ボールから　でてしまった！')
    tx(m, 'Ran', '{STR_VAR_1} ran away!', '{STR_VAR_1}は　にげだした！')
    tx(m, 'Caught', 'Gotcha! {STR_VAR_1} was caught!', 'やったー！\\n{STR_VAR_1}を　つかまえた！')
    tx(m, 'None', 'You\'re out of those! The RANGER by\nthe entrance has more.', 'もう　のこっていない！　いりぐちの　レンジャーから　もらおう。')
    tx(m, 'NoRoom', 'You have no room for it!', 'もう　もてない！')
    talk(m, 'OBJ_EVENT_GFX_COOLTRAINER_M', 5, 18, 'Ranger', '''
	lock
	faceplayer
	showmoneybox 0, 0
	msgbox %N_Text_Ranger, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, %N_RangerTips
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, %N_RangerPoor
	removemoney 3000
	updatemoneybox
	playse SE_SHOP
	special QoL_SafariSupplies
	msgbox %N_Text_RangerDone, MSGBOX_DEFAULT
%N_RangerTips::
	hidemoneybox
	msgbox %N_Text_RangerTips, MSGBOX_DEFAULT
	release
	end

%N_RangerPoor::
	hidemoneybox
	msgbox %N_Text_RangerPoor, MSGBOX_DEFAULT
	release
	end
''')
    tx(m, 'Ranger', 'Welcome to the SAFARI RESERVE! No\nbattles here, just patience.\f15 SAFARI BALLS and 10 BAIT for\n¥3,000?',
       'サファリほごくへ　ようこそ！　ここでは　たたかわずに　つかまえます。\\pボール15こと　エサ10こで　3000えん。　いかがですか？')
    tx(m, 'RangerDone', 'Here you are. This fills your bag\nback up to 15 and 10.', 'どうぞ！　ボール15こ　エサ10こに　なりました。')
    tx(m, 'RangerTips', 'Never run near them! Sneak close,\ntoss BAIT if they get nervous,\nthen throw.\fSix habitats, and new POKéMON each\ntime you come in.',
       'ちかくで　はしっては　だめ！　しのびよって　こわがったら　エサを　あげて　それから　ボールです。\\p6つの　すみかが　あり　くるたびに　ちがう　ポケモンに　あえますよ。')
    tx(m, 'RangerPoor', 'You\'re a little short, I\'m afraid.', 'おかねが　たりないようです。')
    for x, y, who, en, ja in ((6, 19, 'SignGate', 'SAFARI RESERVE\nWalk softly.', 'サファリほごく\\nしずかに　あるこう'),
                              (14, 19, 'SignMeadow', 'NORTH: MEADOW', 'きた:　そうげん'), (30, 19, 'SignForest', 'NORTH: FOREST', 'きた:　もり'),
                              (48, 19, 'SignPond', 'NORTH: POND', 'きた:　いけ'), (14, 22, 'SignShore', 'SOUTH: SHORE', 'みなみ:　はまべ'),
                              (35, 22, 'SignRocks', 'SOUTH: ROCKS', 'みなみ:　いわば'), (52, 22, 'SignGarden', 'SOUTH: GARDEN', 'みなみ:　はなぞの')):
        sign(m, x, y, who, en, ja)
    ball(m, 56, 36, 'ITEM_LEAF_STONE', I_SAFARI)
    # Team Umbra's poachers and their lure engine
    hide = 'FLAG_TEMP_E'
    umbra('TRAINER_VEILED_SAFARI_GRUNT_1', UMBRA_M, ('Liepard', 64, ['Knock Off', 'Play Rough', 'Fake Out', 'U-turn']),
          ('Mightyena', 64, ['Crunch', 'Play Rough', 'Sucker Punch', 'Fire Fang']))
    umbra('TRAINER_VEILED_SAFARI_GRUNT_2', UMBRA_F, ('Arbok', 64, ['Gunk Shot', 'Earthquake', 'Glare', 'Sucker Punch']),
          ('Honchkrow', 65, ['Brave Bird', 'Night Slash', 'Heat Wave', 'Roost']))
    foe(m, 'OBJ_EVENT_GFX_UMBRA_M', 33, 24, 'Grunt1', 'MOVEMENT_TYPE_FACE_UP', 3, 'TRAINER_VEILED_SAFARI_GRUNT_1',
        ('Hey! This patch of the RESERVE\nbelongs to TEAM UMBRA now!', 'おい！　ここは　アンブラだんの　ばしょだ！'),
        ('The shadows were on my side...', 'かげは　みかたの　はずなのに‥'),
        ('We don\'t catch POKéMON. We call\nthem, and they come. All of them.', 'つかまえるんじゃない。　よべば　くるんだよ。　ぜんぶな。'))
    foe(m, 'OBJ_EVENT_GFX_UMBRA_F', 34, 30, 'Grunt2', 'MOVEMENT_TYPE_FACE_UP', 3, 'TRAINER_VEILED_SAFARI_GRUNT_2',
        ('Hands off the LURE ENGINE! Do you\nknow what it cost?', 'ルアーエンジンに　さわらないで！　いくらしたと　おもってるの？'),
        ('My bonus!', 'ボーナスが！'),
        ('SLATE has a second one running in\nthe old manor. Oh. Forget that.', 'スレートさまが　ふるい　やしきで　もうひとつ‥　あっ　わすれて。'))
    m.objects[-1]['flag'] = m.objects[-2]['flag'] = hide
    talk(m, 'OBJ_EVENT_GFX_METEORITE', 35, 32, 'Engine', '''
	lock
	goto_if_not_defeated TRAINER_VEILED_SAFARI_GRUNT_1, %N_EngineBusy
	goto_if_not_defeated TRAINER_VEILED_SAFARI_GRUNT_2, %N_EngineBusy
	msgbox %N_Text_Engine, MSGBOX_DEFAULT
	closemessage
	playse SE_PC_OFF
	fadescreen FADE_TO_BLACK
	setvar VAR_QOL_UMBRA, 1
	setflag FLAG_TEMP_E
	removeobject LOCALID_VEILED_ENGINE
	removeobject LOCALID_VEILED_GRUNT_1
	removeobject LOCALID_VEILED_GRUNT_2
	fadescreen FADE_FROM_BLACK
	msgbox %N_Text_EngineOff, MSGBOX_DEFAULT
	release
	end

%N_EngineBusy::
	msgbox %N_Text_EngineBusy, MSGBOX_DEFAULT
	release
	end
''', local_id='LOCALID_VEILED_ENGINE', flag=hide)
    m.objects[-2]['local_id'], m.objects[-3]['local_id'] = 'LOCALID_VEILED_GRUNT_2', 'LOCALID_VEILED_GRUNT_1'
    tx(m, 'EngineBusy', 'A machine hums with violet light.\nThe people guarding it glare at\nyou.', 'きかいが　むらさきに　ひかっている。　みはりが　にらんでいる。')
    tx(m, 'Engine', 'The LURE ENGINE hums. A label says\n"SWARM CALLER, MARK II. FUEL: RIFT\nDEN CRYSTAL."\fSo this is what makes POKéMON\nswarm! You pull out its crystal.',
       'ルアーエンジンの　ラベル:\\n「たいりょうはっせい　2ごうき。　ねんりょう:　さけめの　けっしょう」\\pこれが　たいりょうはっせいの　げんいんだ！　けっしょうを　ひきぬいた。')
    tx(m, 'EngineOff', 'The humming stopped. The grunts\nran off toward town.\fA page on the ground reads: "CRY\nMACHINE SET UP IN MANOR. NOBODY\nWILL COME LOOKING. - SLATE"',
       'おとが　とまった。　したっぱは　まちへ　にげていった。\\pおちていた　メモ:\\n「やしきに　なきごえ　マシンを　せっち。　だれも　こない。　スレート」')


# ------------------------------------------------------------ Haunted Manor

PM = 'LAYOUT_POKEMON_MANSION_'


def manor_room(W, H, divs, stairs_up=None, wood=False):
    """A big hall: windows along the back wall, stub walls dividing it.
    divs: (x, first row, last row). stairs_up: x of a divider with stairs on
    its left, warp (x - 3, 3)."""
    r = g.Room(W, H, 'gTileset_BuildingFrlg', 'gTileset_PokemonMansion', source=PM + '1F')
    b1 = g.Room(1, 1, 'gTileset_BuildingFrlg', 'gTileset_PokemonMansion', source=PM + 'B1F')
    src = b1 if wood else r
    r.fill(0, 0, W, H, r.at(0, 34))
    for y in range(3):                                   # back wall
        for x in range(1, W - 1):
            r.set(x, y, src.src[y][11] if wood else r.at(7, y))
        r.set(0, y, r.at(0, y)); r.set(W - 1, y, r.at(37, y))
        r.set(1, y, r.at(1, y)); r.set(W - 2, y, r.at(36, y))
    for y in range(3, H - 1):
        for x in range(1, W - 1):
            if wood:
                r.set(x, y, src.src[3 if y == 3 else 10][20 if y == 3 else 20])
            else:
                r.set(x, y, r.at(14 + (x & 1) * 1, 3) if y == 3 else r.at(20 + (x & 1), 13 + (y & 1)))
        r.set(0, y, r.at(0, 14)); r.set(W - 1, y, r.at(37, 14))
    if not wood:
        for x in range(4, W - 4, 6):
            if all(abs(x - d[0]) > 2 and abs(x + 1 - d[0]) > 2 for d in divs) and (stairs_up is None or not stairs_up - 4 <= x <= stairs_up + 1):
                for y in range(3):
                    r.set(x, y, r.at(3, y)); r.set(x + 1, y, r.at(4, y))
    for x, y0, y1 in divs:
        r.set(x, y0, r.at(13, 4))
        for y in range(y0 + 1, y1 - 2):
            r.set(x, y, r.at(13, 6))
        for i in range(3):
            r.set(x, y1 - 2 + i, r.at(13, 12 + i))
    if stairs_up is not None:
        r.copy(10, 10, 4, 5, stairs_up - 3, 0)
    return r


def table(r, x, y):
    r.copy(7, 5, 3, 3, x, y)


def pillar(r, x, y):
    r.copy(5, 19, 1, 4, x, y)


def plants(r, x, y, n):
    for i in range(n):
        r.copy(19, 19 + 6, 1, 2, x + i, y)


def rubble(r, x, y):
    r.copy(2, 4, 3, 3, x, y)


def manor1_room():
    W, H = 34, 19
    r = manor_room(W, H, [(9, 6, 17), (24, 6, 17)], stairs_up=22)
    for y in range(4, H - 1):                            # the red carpet
        for i in range(3):
            r.set(15 + i, y, r.at(7 + i, 16))
    r.set(15, H - 2, r.at(7, 33)); r.set(16, H - 2, r.at(8, 33)); r.set(17, H - 2, r.at(9, 33))
    for x in (12, 20):
        pillar(r, x, 6); pillar(r, x, 11)
    table(r, 3, 6); rubble(r, 2, 13); plants(r, 4, 15, 4)
    for x in (27, 29, 31):
        r.copy(19, 4, 1, 3, x, 6); r.copy(19, 4, 1, 3, x, 11)
    r.copy(5, 4, 1, 2, 6, 11)                            # a statue
    r.copy(23, 26, 3, 3, 28, 15)                         # stairs down, warp (30,16)
    return r


def manor2_room():
    W, H = 26, 16
    r = manor_room(W, H, [(12, 6, 14)])
    r.copy(23, 26, 3, 3, 1, 4)                           # stairs down, warp (3,5)
    table(r, 5, 8); plants(r, 2, 11, 3); rubble(r, 8, 11)
    table(r, 17, 6); r.copy(5, 4, 1, 2, 22, 5); pillar(r, 14, 9)
    plants(r, 18, 12, 5)
    return r


def cellar_room():
    W, H = 26, 16
    r = manor_room(W, H, [(13, 6, 14)], wood=True)
    b1 = g.Room(1, 1, 'gTileset_BuildingFrlg', 'gTileset_PokemonMansion', source=PM + 'B1F')

    def cp(sx, sy, w, h, x, y):
        for yy in range(h):
            for xx in range(w):
                r.set(x + xx, y + yy, b1.src[sy + yy][sx + xx])
    cp(14, 2, 3, 1, 16, 2); cp(19, 1, 6, 2, 19, 1); cp(3, 2, 3, 1, 6, 2)
    cp(34, 28, 3, 3, W - 4, 12)                          # stairs up, warp (W-4, 13)
    cp(5, 6, 4, 4, 4, 7)
    return r


def manor(a, b, cel):
    n = P + '_Manor'
    for x in (15, 16, 17):
        door(a, x, 17, TOWN, 0)
    door(a, 19, 3, MANOR2, 0)
    door(a, 30, 16, CELLAR, 0)
    door(b, 3, 5, MANOR1, 3)
    door(cel, 22, 13, MANOR1, 4)
    # Lilac
    on_transition(a, '\tgetplayerxy VAR_TEMP_1, VAR_TEMP_2\n\tcall_if_eq VAR_TEMP_1, 30, %%N_FromCellar\n\tcall_if_ge %s, 2, %%N_Cleared\n\tcall_if_set %s, %%N_Gone\n' % (STAGE, LILAC))
    a.scripts += ('%(m)s_Cleared::\n\tsetflag FLAG_TEMP_2\n\tsetflag FLAG_TEMP_1\n\treturn\n\n'
                  '%(m)s_FromCellar::\n\tsetflag FLAG_TEMP_2\n\treturn\n\n'
                  '%(m)s_Gone::\n\tsetflag FLAG_TEMP_1\n\treturn\n\n' % dict(m=a.name))
    talk(a, 'OBJ_EVENT_GFX_LITTLE_GIRL_FRLG', 14, 10, 'Lilac', '\tmsgbox %N_Text_Lilac, MSGBOX_NPC\n\tend\n', flag='FLAG_TEMP_1')
    tx(a, 'Lilac', 'You can see me? Oh, good!\fI\'m LILAC. There\'s a bad noise\nunder the house. It makes MORSEL\ncry.\f'
       'A ghost blocks the cellar stairs.\nHe only lets family by. He asks\nthree questions about us!\fLook around both floors. You\'ll\nfind the answers.',
       'わたしが　みえるの？　よかった！\\pわたし　ライラ。　おうちの　したから　いやな　おとが　するの。　モルセルが　ないちゃう。\\p'
       'ちかの　かいだんに　ゆうれいが　いて　かぞくしか　とおさないの。　3つ　しつもん　するのよ！\\p1かいと　2かいを　さがしてみて。　こたえが　あるから。')
    sign(a, 4, 8, 'Clock', 'The table is still laid for dinner.\nA pocket watch among the plates\nstopped at a quarter past NINE.', 'テーブルに　しょくじの　したく。　かいちゅうどけいは　　9じ15ふんで　とまっている。')
    sign(a, 6, 11, 'Statue', 'A small stone MEOWTH.\n"MORSEL, who guards our kitchen."', 'ちいさな　ニャースの　せきぞう。\\n「だいどころの　ばんにん　モルセル」')
    for i, (x, y, en, ja) in enumerate(((27, 6, 'Old atlases. Every page about\nsnow has been folded over.', 'ふるい　ちずちょう。　ゆきの　ページだけ　おってある。'),
                                        (29, 6, 'A cookbook. "MORSEL stole the fish\nagain!" is written inside.', 'りょうりの　ほん。　「モルセルが　また　さかなを　とった！」と　かいてある。'),
                                        (31, 11, 'Ledgers. The last entry is dated\nsixty years ago.', 'ちょうぼ。　さいごの　ひづけは　60ねんまえだ。'))):
        sign(a, x, y, 'Shelf%d' % i, en, ja)
    talk(a, 'OBJ_EVENT_GFX_QOL_HAUNTER', 31, 16, 'Ghost', '''
	lock
	faceplayer
	playmoncry SPECIES_HAUNTER, CRY_MODE_NORMAL
	msgbox %N_Text_Ghost, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, %N_GhostNo
	message %N_Text_Q1
	waitmessage
	dynmultipush %N_Text_Q1A, 0
	dynmultipush %N_Text_Q1B, 1
	dynmultipush %N_Text_Q1C, 2
	dynmultistack 0, 0, TRUE, 3, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_ne VAR_RESULT, 1, %N_GhostWrong
	message %N_Text_Q2
	waitmessage
	dynmultipush %N_Text_Q2A, 0
	dynmultipush %N_Text_Q2B, 1
	dynmultipush %N_Text_Q2C, 2
	dynmultistack 0, 0, TRUE, 3, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_ne VAR_RESULT, 2, %N_GhostWrong
	message %N_Text_Q3
	waitmessage
	dynmultipush %N_Text_Q3A, 0
	dynmultipush %N_Text_Q3B, 1
	dynmultipush %N_Text_Q3C, 2
	dynmultistack 0, 0, TRUE, 3, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_ne VAR_RESULT, 0, %N_GhostWrong
	msgbox %N_Text_GhostRight, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_HAUNTER, CRY_MODE_NORMAL
	fadescreen FADE_TO_BLACK
	setflag FLAG_TEMP_2
	removeobject LOCALID_VEILED_GHOST
	fadescreen FADE_FROM_BLACK
	release
	end

%N_GhostWrong::
	playse SE_BOO
	msgbox %N_Text_GhostWrong, MSGBOX_DEFAULT
	closemessage
	setwildbattle SPECIES_HAUNTER, 62
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
%N_GhostNo::
	closemessage
	release
	end
''', local_id='LOCALID_VEILED_GHOST', flag='FLAG_TEMP_2')
    tx(a, 'Ghost', 'A cold voice in your head:\n"Only family may pass. Answer me.\nAre you ready?"', 'つめたい　こえが　ひびく。\\n「かぞくだけ　とおす。　こたえよ。　よいか？」')
    tx(a, 'Q1', '"When did time stop here?"', '「ときが　とまったのは　いつだ？」')
    tx(a, 'Q1A', 'A quarter past SIX', '6じ15ふん'); tx(a, 'Q1B', 'A quarter past NINE', '9じ15ふん'); tx(a, 'Q1C', 'MIDNIGHT', 'まよなか')
    tx(a, 'Q2', '"Who guards the kitchen?"', '「だいどころの　ばんにんは？」')
    tx(a, 'Q2A', 'LILAC', 'ライラ'); tx(a, 'Q2B', 'BISCUIT', 'ビスケット'); tx(a, 'Q2C', 'MORSEL', 'モルセル')
    tx(a, 'Q3', '"What did she love the most?"', '「あのこが　いちばん　すきだった　ものは？」')
    tx(a, 'Q3A', 'SNOW', 'ゆき'); tx(a, 'Q3B', 'FLOWERS', 'はな'); tx(a, 'Q3C', 'MUSIC', 'おんがく')
    tx(a, 'GhostRight', '"You know us. Then help us. The\ncrying below is not ours."', '「われらを　しる　ものよ。　たすけて　くれ。　したの　なきごえは　われらの　ものでは　ない。」')
    tx(a, 'GhostWrong', '"LIAR!"', '「うそつきめ！」')
    ball(a, 2, 5, 'ITEM_SPELL_TAG', I_MANOR)
    # the portrait: the twist
    for y in (8, 9):
        a.bgs.append(g.sign(12, y, a.name + '_EventScript_Portrait', 'BG_EVENT_PLAYER_FACING_ANY'))
    script(a, 'Portrait', '''
	lockall
	goto_if_lt VAR_QOL_UMBRA, 2, %%N_PortraitDust
	goto_if_set %(l)s, %%N_PortraitDone
	msgbox %%N_Text_PortraitClean, MSGBOX_DEFAULT
	closemessage
	playse SE_WARP_IN
	clearflag FLAG_TEMP_1
	addobject LOCALID_VEILED_LILAC
	applymovement LOCALID_VEILED_LILAC, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox %%N_Text_LilacBye, MSGBOX_DEFAULT
	givemon SPECIES_MISDREAVUS, 50, ITEM_REAPER_CLOTH
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, %%N_LilacNoRoom
	setflag %(l)s
	playfanfare MUS_RG_OBTAIN_KEY_ITEM
	message %%N_Text_LilacGift
	waitmessage
	waitfanfare
	waitbuttonpress
	msgbox %%N_Text_LilacLast, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setflag FLAG_TEMP_1
	removeobject LOCALID_VEILED_LILAC
	fadescreen FADE_FROM_BLACK
	releaseall
	end

%%N_LilacNoRoom::
	msgbox %%N_Text_LilacNoRoom, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_TEMP_1
	removeobject LOCALID_VEILED_LILAC
	releaseall
	end

%%N_PortraitDust::
	msgbox %%N_Text_PortraitDust, MSGBOX_DEFAULT
	releaseall
	end

%%N_PortraitDone::
	msgbox %%N_Text_PortraitDone, MSGBOX_DEFAULT
	releaseall
	end
''' % dict(l=LILAC))
    for o in a.objects:
        if o['script'].endswith('_Lilac'):
            o['local_id'] = 'LOCALID_VEILED_LILAC'
    tx(a, 'PortraitDust', 'A family portrait hangs here, black\nwith dust. You can\'t make out the faces.', 'かぞくの　しょうぞうが。　ほこりで　かおが　みえない。')
    tx(a, 'PortraitClean', 'The noise shook the dust loose. A\nfather, a mother, a MEOWTH and...\f"LILAC, aged nine. Lost in the snow\non FROSTVEIL PEAK, sixty years ago\ntoday."',
       'ほこりが　おちた。　おとうさん　おかあさん　ニャース‥　そして‥\\p「ライラ　9さい。　60ねんまえの　きょう　こおりベールやまの　ゆきに　きえる」')
    tx(a, 'LilacBye', 'LILAC: You found me!\fI heard the machine crying and I\nthought it was Mama. So I stayed.\nBut it\'s quiet now. I can go.\fMORSEL\'s friend is shy. Will you\ntake care of her?',
       'ライラ「みつかっちゃった！\\pきかいの　なきごえを　ママだと　おもって　ずっと　まってたの。　でも　もう　しずかに　なったから　いけるわ。\\pモルセルの　おともだちを　おねがい　できる？')
    tx(a, 'LilacGift', '{PLAYER} received MISDREAVUS!', '{PLAYER}は　ムウマを　もらった！')
    tx(a, 'LilacLast', 'LILAC: The bad lady\'s friend went\nup my mountain. She\'s hurting\nsomeone old and cold up there.\fPlease help him. Bye-bye!',
       'ライラ「わるい　ひとの　なかまが　わたしの　やまに　のぼったの。　うえに　いる　つめたくて　ふるい　こを　いじめてる。\\pたすけて　あげて。　ばいばい！')
    tx(a, 'LilacNoRoom', 'LILAC: You have no room for her...\nCome back, okay?', 'ライラ「もう　もてないのね‥　また　きてね？')
    tx(a, 'PortraitDone', 'The family in the portrait seems to\nbe smiling.', 'しょうぞうがの　かぞくは　わらっているように　みえる。')
    # upstairs
    sign(b, 6, 9, 'Diary', 'LILAC\'S DIARY\f"Papa says music is best. Mama says\nflowers. They are WRONG! SNOW is\nbest! I want to live in it."',
         'ライラの　にっき\\p「パパは　おんがく　ママは　おはなが　いちばんって。　ちがうもん！　いちばんは　ゆき！　ゆきの　なかに　すみたい！」')
    sign(b, 18, 7, 'Letter', 'A fresh letter, still smelling of\nperfume:\f"SLATE, scare them all you like,\nbut finish before the CUP. - O."',
         'あたらしい　てがみ。　こうすいの　においが　する。\\p「スレート　おどかすのは　かまわないが　カップまでに　おわらせなさい。　O」')
    sign(b, 22, 5, 'Statue2', 'A stone MEOWTH chasing a stone\nbutterfly.', 'ちょうを　おいかける　ニャースの　せきぞう。')
    ball(b, 23, 13, 'ITEM_DUSK_STONE', I_MANOR2)
    wild(MANOR1, 'gVeiled_Manor1F', rate=6, land=GHOSTS)
    wild(MANOR2, 'gVeiled_Manor2F', rate=6, land=GHOSTS)
    # the cellar
    on_transition(cel, '\tcall_if_ge %s, 2, %%N_Cleared\n' % STAGE)
    cel.scripts += '%s_Cleared::\n\tsetflag FLAG_TEMP_1\n\treturn\n\n' % cel.name
    umbra('TRAINER_VEILED_MANOR_GRUNT_1', UMBRA_F, ('Drifblim', 65, ['Shadow Ball', 'Thunderbolt', 'Will-O-Wisp', 'Acrobatics']),
          ('Houndoom', 66, ['Dark Pulse', 'Flamethrower', 'Nasty Plot', 'Sludge Bomb']))
    umbra('TRAINER_VEILED_MANOR_GRUNT_2', UMBRA_M, ('Muk', 65, ['Gunk Shot', 'Shadow Sneak', 'Ice Punch', 'Drain Punch']),
          ('Sableye', 66, ['Foul Play', 'Will-O-Wisp', 'Recover', 'Shadow Claw']))
    umbra('TRAINER_VEILED_SLATE_MANOR', SLATE, ('Banette', 67, ['Shadow Claw', 'Knock Off', 'Will-O-Wisp', 'Shadow Sneak']),
          ('Krookodile', 67, ['Earthquake', 'Crunch', 'Stone Edge', 'Taunt']), ('Toxicroak', 67, ['Drain Punch', 'Gunk Shot', 'Sucker Punch', 'Swords Dance']),
          ('Dusknoir @ Leftovers', 68, ['Poltergeist', 'Earthquake', 'Ice Punch', 'Pain Split']))
    foe(cel, 'OBJ_EVENT_GFX_UMBRA_F', 19, 8, 'Grunt1', 'MOVEMENT_TYPE_FACE_RIGHT', 4, 'TRAINER_VEILED_MANOR_GRUNT_1',
        ('Eek! A gho... Oh. Only a kid.', 'きゃあ　ゆうれ‥　なんだ　こどもか。'), ('I want to go home!', 'おうちに　かえりたい！'),
        ('The crying is a recording. But who\nturned my lamp off last night?', 'なきごえは　ろくおんよ。　でも　ゆうべ　ランプを　けしたのは　だれ？'))
    foe(cel, 'OBJ_EVENT_GFX_UMBRA_M', 11, 8, 'Grunt2', 'MOVEMENT_TYPE_FACE_UP', 4, 'TRAINER_VEILED_MANOR_GRUNT_2',
        ('Nobody\'s supposed to get past the\nghost! ...We have a ghost?', 'ゆうれいを　とおりぬけたのか！‥　え　ゆうれい　いるの？'),
        ('This job\'s haunted.', 'この　しごと　のろわれてる。'),
        ('SLATE never sleeps. He says shadows\ndon\'t have to.', 'スレートさまは　ねむらない。　かげに　ねむりは　いらないって。'))
    talk(cel, 'OBJ_EVENT_GFX_SLATE', 6, 5, 'Slate', '''
	lock
	faceplayer
	playbgm MUS_ENCOUNTER_MAGMA, FALSE
	msgbox %N_Text_SlateIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_VEILED_SLATE_MANOR, %N_Text_SlateDefeat
	msgbox %N_Text_SlateAfter, MSGBOX_DEFAULT
	closemessage
	setvar VAR_QOL_UMBRA, 2
	fadescreen FADE_TO_BLACK
	setflag FLAG_TEMP_1
	removeobject LOCALID_VEILED_SLATE
	removeobject LOCALID_VEILED_MANOR_1
	removeobject LOCALID_VEILED_MANOR_2
	playse SE_PC_OFF
	fadedefaultbgm
	fadescreen FADE_FROM_BLACK
	msgbox %N_Text_Freed, MSGBOX_DEFAULT
	release
	end
''', local_id='LOCALID_VEILED_SLATE', flag='FLAG_TEMP_1')
    for o, lid in zip(cel.objects[-3:-1], ('LOCALID_VEILED_MANOR_1', 'LOCALID_VEILED_MANOR_2')):
        o['local_id'], o['flag'] = lid, 'FLAG_TEMP_1'
    tx(cel, 'SlateIntro', 'SLATE: A ghost story is cheaper than\na lock, and it works better.\fI am SLATE of TEAM UMBRA. We take\nPOKéMON from people too scared to\nlook for them.\fYou looked. A pity.',
       'スレート「かいだんは　かぎより　やすくて　よく　きく。\\pおれは　アンブラだんの　スレート。　こわがって　さがしにも　こない　やつらから　ポケモンを　いただく。\\pおまえは　きた。　ざんねんだ。')
    tx(cel, 'SlateDefeat', 'Hm. You don\'t frighten.', 'ふん。　こわがらないのか。')
    tx(cel, 'SlateAfter', 'SLATE: Keep these ones. JET is on\nFROSTVEIL PEAK, and what she\'s\ntaking is worth a thousand cages.',
       'スレート「こいつらは　くれてやる。　ジェットが　こおりベールやまに　いる。　あいつの　えものは　おり　せんこぶんの　かちだ。')
    tx(cel, 'Freed', 'You smash the CRY MACHINE and open\nthe cages. A LILLIPUP licks your\nhand!\fUpstairs, something fell with a\nsoft thump.',
       'なきごえマシンを　こわして　おりを　あけた。　ヨーテリーが　てを　なめた！\\pうえの　かいで　なにかが　おちる　おとが　した。')


GHOSTS = [('GASTLY', 58, 60), ('DUSKULL', 58, 60), ('SHUPPET', 58, 60), ('LITWICK', 58, 60), ('HAUNTER', 60, 62), ('BANETTE', 60, 62),
          ('LAMPENT', 60, 62), ('MISDREAVUS', 60, 62), ('PHANTUMP', 58, 62), ('PUMPKABOO', 58, 62), ('SINISTEA', 58, 62), ('SPIRITOMB', 62, 64)]


# ----------------------------------------------------------- Frostveil Peak

def village_canvas():
    cv = g.Canvas(36, 32, 'gTileset_VermilionCity', seed=321)
    cv.primary = 'gTileset_General_Snow'
    cv.forest(0, 0, 4, 32)
    cv.forest(32, 0, 4, 32)
    cv.forest(4, 28, 28, 4)
    sky.rock(cv, 4, 0, 28, 6)
    sky.rock(cv, 13, 21, 7, 4)
    cave_door(cv, 24, 5)                       # up to the ice cave
    cave_door(cv, 16, 24)                      # the tunnel down to Veilhaven
    cv.rect(24, 6, 2, 14, 'path')
    cv.rect(8, 18, 18, 2, 'path')
    cv.rect(22, 20, 2, 7, 'path')
    cv.rect(15, 25, 7, 2, 'path')
    cv.stamp(VERM, 27, 21, 4, 4, 8, 13)
    cv.stamp(VERM, 27, 21, 4, 4, 14, 13)
    cv.pond(6, 7, 5, 3)                        # the hot springs
    cv.pond(13, 7, 6, 3)
    sky.boulders(cv, ((5, 10), (11, 7), (12, 10), (19, 8), (20, 10), (28, 12), (29, 17), (6, 23), (27, 23)))
    for x, y in ((28, 7), (28, 20), (6, 25), (10, 22), (26, 25), (20, 13)):
        cv.tree(x, y)
    for x, y in ((23, 7), (12, 17)):
        cv.put(x, y, g.SIGN)
    return cv


def vil_doors(cv):
    """Door cells of the stamped houses (the metatile that acts as a door)."""
    import qol_maptools as mt
    pair = mt.TilesetPair('gTileset_General_Frlg', cv.secondary)
    return sorted((x, y) for (x, y), b in cv.fixed.items() if pair.behavior(b & 0x3FF) == 0x69)


def village(m):
    n = m.name
    door(m, 16, 24, TOWN, 2)
    door(m, 24, 5, CAVE, 1)
    d = vil_doors(m.layout)
    w1 = door(m, d[0][0], d[0][1], 'MAP_SEIKA_FROSTVEIL_HOUSE1', 1)
    w2 = door(m, d[1][0], d[1][1], 'MAP_SEIKA_FROSTVEIL_HOUSE2', 1)
    sign(m, 23, 7, 'SignCave', 'FROSTVEIL CAVE\nOn ice you slide until something\nstops you.', 'こおりベールの　どうくつ\\nこおりの　うえでは　なにかに　ぶつかるまで　すべります。')
    sign(m, 12, 17, 'SignVillage', 'FROSTVEIL VILLAGE\nHot springs and cold noses', 'こおりベールむら\\nあったかい　おんせん　つめたい　はな')
    talk(m, 'OBJ_EVENT_GFX_OLD_WOMAN_FRLG', 11, 11, 'Keeper', '''
	lock
	faceplayer
	msgbox %%N_Text_Spa, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	goto_if_set %(f)s, %%N_SpaDone
	msgbox %%N_Text_SpaGift, MSGBOX_DEFAULT
	giveitem ITEM_NEVER_MELT_ICE
	setflag %(f)s
%%N_SpaDone::
	msgbox %%N_Text_SpaDone, MSGBOX_DEFAULT
	release
	end
''' % dict(f=SPA))
    tx(m, 'Spa', 'Come, dip your feet! These springs\ncure anything.', 'さあ　あしを　つけて！　この　おんせんは　なんにでも　きくのよ。')
    tx(m, 'SpaGift', 'You\'re the first guest in weeks.\nThe mountain has been screaming.\nTake this for luck.', 'なんしゅうかんぶりの　おきゃくさんよ。　やまが　ずっと　さけんでいるの。　おまもりに　どうぞ。')
    tx(m, 'SpaDone', 'Warm all the way through? Good.', 'しんまで　あったまった？　よかった。')
    npc(m, 'OBJ_EVENT_GFX_HIKER_FRLG', 21, 9, 'Hiker', 'A woman in violet went up with\nsteel cables. For what, I wonder?', 'むらさきの　ふくの　おんなが　はがねの　ロープを　もって　のぼっていった。　なにに　つかうんだ？')
    npc(m, 'OBJ_EVENT_GFX_LITTLE_BOY_FRLG', 21, 21, 'Boy', 'I made a snow SPHEAL! It rolled\naway.', 'ゆきで　タマザラシを　つくったら　ころがって　いっちゃった。', 'MOVEMENT_TYPE_WANDER_AROUND')
    c.house('Frostveil', 1, SEC_FROST, m, w1, 'MUS_RG_SEVII_45', [
        ('OBJ_EVENT_GFX_OLD_MAN_1', 4, 3, 'A dragon fell from the sky and\nfroze the mountain where it lay.\fWe leave it be. It is not evil. It\nis only empty, and very cold.')])
    c.house('Frostveil', 2, SEC_FROST, m, w2, 'MUS_RG_SEVII_45', [
        ('OBJ_EVENT_GFX_WOMAN_1_FRLG', 4, 3, 'My grandmother searched the peak\nfor a lost girl named LILAC.\fShe never found her. She lit a lamp\nin this window every night after.')])
    tidal.JA['Seika_Frostveil_House1'] = {'Seika_Frostveil_House1_Text_Npc0': 'りゅうが　そらから　おちて　この　やまを　こおらせたのじゃ。\\pそっと　しておる。　わるい　やつではない。　ただ　からっぽで　とても　さむいのじゃ。'}
    tidal.JA['Seika_Frostveil_House2'] = {'Seika_Frostveil_House2_Text_Npc0': 'おばあちゃんは　ライラという　まいごを　やまで　さがしたの。\\pみつからなかったけど　それから　まいばん　この　まどに　ランプを　ともしたのよ。'}


# ------- the ice cave: two sheets of ice, solved by the generator

def slide(rows, x, y, dx, dy):
    """Slide from ice cell (x, y). Returns where you stop."""
    W, H = len(rows[0]), len(rows)
    while True:
        nx, ny = x + dx, y + dy
        if not 0 <= nx < W or ny >= H and rows[y][x] != 'S' or rows[min(max(ny, 0), H - 1)][nx] == '#' and 0 <= ny < H:
            return x, y
        if ny < 0:
            return 'top'
        if ny >= H:
            return 'bottom'
        x, y = nx, ny


def solve(rows, start, goal):
    """Fewest slides from the bottom gap to the top gap, and whether every
    place you can stop still leads back out. rows hold '~' ice and '#' rock."""
    W, H = len(rows[0]), len(rows)
    moves = ((0, -1), (0, 1), (-1, 0), (1, 0))

    def go(x, y, dx, dy):
        while True:
            nx, ny = x + dx, y + dy
            if ny < 0:
                return 'goal' if x == goal else (x, y)
            if ny >= H:
                return 'exit' if x == start else (x, y)
            if not 0 <= nx < W or rows[ny][nx] == '#':
                return x, y
            x, y = nx, ny
    first = go(start, H, 0, -1)
    dist, todo, edges = {first: 1}, [first], {}
    while todo:
        p = todo.pop(0)
        if isinstance(p, str):
            continue
        for d in moves:
            q = go(p[0], p[1], *d)
            edges.setdefault(p, set()).add(q)
            if q not in dist:
                dist[q] = dist[p] + 1
                todo.append(q)
    ok = {'exit', 'goal'}
    while True:
        more = {p for p, qs in edges.items() if p not in ok and qs & ok}
        if not more:
            break
        ok |= more
    return dist.get('goal'), all(p in ok for p in dist)


def ice_plan(W, H, start, goal, least, rocks, seed):
    rng = random.Random(seed)
    best = None
    for _ in range(4000):
        rows = [['~'] * W for _ in range(H)]
        for _ in range(rocks):
            rows[rng.randrange(H)][rng.randrange(W)] = '#'
        rows[H - 1][start] = '~'
        rows[0][goal] = '~'
        n, safe = solve(rows, start, goal)
        if n and safe and (best is None or n > best[0]):
            best = (n, rows)
            if n >= least:
                break
    assert best and best[0] >= least, best and best[0]
    return best


def ice_frame(W, H, exit_x=None):
    """An ice cave hall (Rime's Gym in silkhollow.py), with a way out at the bottom."""
    r = g.Room(W, H, 'gTileset_General_Frlg', 'gTileset_SeafoamIslands', source=silk.ICE_B1F)
    B = silk.ice_block
    r.fill(0, 0, W, H, B('floor'))
    r.set(0, 0, B('wall_l')); r.fill(1, 0, W - 2, 1, B('wall')); r.set(W - 1, 0, B('wall_r'))
    r.set(0, 1, B('ridge_l')); r.set(1, 1, B('wall_l')); r.fill(2, 1, W - 4, 1, B('wall')); r.set(W - 2, 1, B('wall_r')); r.set(W - 1, 1, B('ridge_r'))
    for y in range(2, H - 1):
        r.set(0, y, B('ridge_l')); r.set(1, y, B('side_l')); r.set(W - 2, y, B('side_r')); r.set(W - 1, y, B('ridge_r'))
    r.set(0, H - 1, B('ridge_l')); r.set(1, H - 1, B('bottom_l')); r.fill(2, H - 1, W - 4, 1, B('bottom'))
    r.set(W - 2, H - 1, B('bottom_r')); r.set(W - 1, H - 1, B('ridge_r'))
    if exit_x is not None:
        for i, k in enumerate(('exit_l', 'exit_c', 'exit_r')):
            r.set(exit_x - 1 + i, H - 1, B(k))
            r.set(exit_x - 1 + i, H - 2, B('exit_mat'))
    return r


CW, CH = 21, 38
UP_X = 10


def ladder():
    import qol_maptools as mt
    L = mt.layouts()['LAYOUT_SEAFOAM_ISLANDS_B1F']
    b = mt.read_blocks(L['blockdata_filepath'], L['width'], L['height'])
    return b[3][31], b[4][31]


def cave_room():
    r = ice_frame(CW, CH, 10)
    B = silk.ice_block
    W = CW - 4
    # upper sheet y 7..15, lower sheet y 21..28; walls of rock above and below each
    for y0, h, start, goal, least, rocks, seed in ((22, 8, 8, 3, 6, 14, 5), (8, 10, 13, 6, 9, 19, 8)):
        n, rows = ice_plan(W, h, start, goal, least, rocks, seed)
        full = [['#' if x != goal else '~' for x in range(W)]] + rows + [['#' if x != start else '~' for x in range(W)]]
        cells = [(2 + x, y0 - 1 + y) for y in range(len(full)) for x in range(W)]
        silk.ice_sheet(r, cells)
        for y, row in enumerate(full):
            for x, ch in enumerate(row):
                if ch == '#':
                    r.set(2 + x, y0 - 1 + y, B('ice_rock'))
    top, bottom = ladder()
    r.set(UP_X, 3, bottom)
    r.set(UP_X, 2, top)
    for x, y in ((4, 3), (16, 4), (3, 19), (17, 20), (3, 34), (17, 33)):
        r.set(x, y, B('rock'))
    return r


ICE_MONS = [('SNEASEL', 60, 63), ('SWINUB', 58, 60), ('SNORUNT', 58, 61), ('PILOSWINE', 61, 64), ('CRYOGONAL', 61, 64), ('BERGMITE', 58, 61),
            ('CUBCHOO', 58, 61), ('VANILLISH', 60, 62), ('SANDSHREW_ALOLA', 60, 62), ('VULPIX_ALOLA', 60, 62), ('FROSMOTH', 63, 65), ('EISCUE', 63, 65)]


def cave(m):
    for x in (9, 10, 11):
        door(m, x, CH - 2, VILLAGE, 1)
    door(m, UP_X, 3, SUMMIT, 0)
    trainer('TRAINER_VEILED_SKIER_FJORD', 'FJORD', 'Hiker Frlg', 'Hiker Frlg', 'Male', sky.party(
        ('Avalugg', 65, ['Avalanche', 'Body Press', 'Recover', 'Earthquake']), ('Beartic', 66, ['Icicle Crash', 'Superpower', 'Aqua Jet', 'Swords Dance'])))
    trainer('TRAINER_VEILED_SKIER_NEVE', 'NEVE', 'Cooltrainer Frlg', 'Cooltrainer F Frlg', 'Female', sky.party(
        ('Froslass', 66, ['Ice Beam', 'Shadow Ball', 'Thunderbolt', 'Destiny Bond']), ('Ninetales-Alola @ Light Clay', 66, ['Blizzard', 'Moonblast', 'Aurora Veil', 'Freeze-Dry']),
        ('Baxcalibur', 67, ['Glaive Rush', 'Icicle Crash', 'Earthquake', 'Dragon Dance'])), music='Female')
    foe(m, 'OBJ_EVENT_GFX_HIKER_FRLG', 6, 33, 'Fjord', 'MOVEMENT_TYPE_FACE_RIGHT', 5, 'TRAINER_VEILED_SKIER_FJORD',
        ('Ho there! Warm up before you slide!', 'おーい！　すべるまえに　からだを　あっためろ！'), ('Now I\'m warm.', 'あったまったぜ。'),
        ('Stuck? Slide back to where you\nstarted and look again.', 'こまったら　もとの　ばしょに　もどって　よく　みるんだ。'))
    foe(m, 'OBJ_EVENT_GFX_COOLTRAINER_F', 14, 19, 'Neve', 'MOVEMENT_TYPE_FACE_LEFT', 5, 'TRAINER_VEILED_SKIER_NEVE',
        ('Someone took cables to the summit.\nAre you with them?', 'だれかが　ロープを　もって　ちょうじょうへ　いった。　あなたも　なかま？'),
        ('No. You\'re far too kind.', 'ちがうわね。　やさしすぎるもの。'), ('Hurry. The mountain is crying.', 'いそいで。　やまが　ないてる。'))
    ball(m, 4, 19, 'ITEM_ICE_STONE', I_CAVE)
    wild(CAVE, 'gVeiled_FrostveilCave', rate=7, land=ICE_MONS)


def summit_canvas():
    cv = g.Canvas(28, 26, 'gTileset_VermilionCity', seed=331)
    cv.primary = 'gTileset_General_Snow'
    sky.rock(cv, 0, 0, 28, 4)
    sky.rock(cv, 0, 4, 6, 18)
    sky.rock(cv, 22, 4, 6, 18)
    sky.rock(cv, 0, 21, 28, 5)
    sky.rock(cv, 8, 14, 5, 4)
    sky.rock(cv, 15, 14, 5, 4)
    cave_door(cv, 10, 17)
    cv.rect(12, 6, 4, 4, 'plain')
    sky.boulders(cv, ((8, 5), (19, 5), (7, 10), (20, 11), (9, 12), (18, 12), (7, 18), (20, 19)))
    return cv


def summit(m):
    n = m.name
    door(m, 10, 17, CAVE, 3)
    on_transition(m, '\tcall_if_ge %s, 3, %%N_Cleared\n' % STAGE)
    m.scripts += '%s_Cleared::\n\tsetflag FLAG_TEMP_1\n\treturn\n\n' % n
    umbra('TRAINER_VEILED_SUMMIT_GRUNT', UMBRA_M, ('Weavile', 67, ['Knock Off', 'Icicle Crash', 'Ice Shard', 'Low Kick']),
          ('Scrafty', 67, ['Drain Punch', 'Crunch', 'Dragon Dance', 'Ice Punch']))
    umbra('TRAINER_VEILED_JET_SUMMIT', JET, ('Crobat', 69, ['Brave Bird', 'Cross Poison', 'Hypnosis', 'Roost']),
          ('Mandibuzz', 69, ['Foul Play', 'Toxic', 'Roost', 'Brave Bird']), ('Magnezone', 69, ['Thunderbolt', 'Flash Cannon', 'Tri Attack', 'Thunder Wave']),
          ('Hydreigon @ Life Orb', 70, ['Dark Pulse', 'Draco Meteor', 'Flamethrower', 'Earth Power']))
    foe(m, 'OBJ_EVENT_GFX_UMBRA_M', 13, 15, 'Grunt', 'MOVEMENT_TYPE_FACE_DOWN', 3, 'TRAINER_VEILED_SUMMIT_GRUNT',
        ('It\'s f-f-freezing up here! Go b-back\ndown!', 'さ　さ　さむい！　か　かえれ！'), ('C-c-cold...', 'さ　さむい‥'),
        ('JET doesn\'t even wear gloves.', 'ジェットさまは　てぶくろも　してない。'))
    m.objects[-1].update(flag='FLAG_TEMP_1', local_id='LOCALID_VEILED_SUMMIT_GRUNT')
    m.objects.append(g.obj('OBJ_EVENT_GFX_QOL_KYUREM', 14, 6, n + '_EventScript_Kyurem', local_id='LOCALID_VEILED_KYUREM', flag=KYUREM))
    talk(m, 'OBJ_EVENT_GFX_JET', 14, 10, 'Jet', '''
	lock
	faceplayer
	playbgm MUS_ENCOUNTER_MAGMA, FALSE
	msgbox %N_Text_JetIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_VEILED_JET_SUMMIT, %N_Text_JetDefeat
	msgbox %N_Text_JetAfter, MSGBOX_DEFAULT
	closemessage
	setvar VAR_QOL_UMBRA, 3
	fadescreen FADE_TO_BLACK
	setflag FLAG_TEMP_1
	removeobject LOCALID_VEILED_JET
	removeobject LOCALID_VEILED_SUMMIT_GRUNT
	fadedefaultbgm
	fadescreen FADE_FROM_BLACK
	msgbox %N_Text_Seal, MSGBOX_DEFAULT
	release
	end
''', local_id='LOCALID_VEILED_JET', flag='FLAG_TEMP_1')
    tx(m, 'JetIntro', 'JET: Look at it. A dragon the whole\nworld forgot, leaking power into\nthe snow.\fOur lures run on den crystal. With\nthis, we could call every POKéMON\non the planet at once!\fYou\'re standing in my light.',
       'ジェット「みてよ。　せかいが　わすれた　ドラゴン。　ちからが　ゆきに　もれてるわ。\\pこいつが　あれば　せかいじゅうの　ポケモンを　いちどに　よべるの！\\pじゃまよ　どいて。')
    tx(m, 'JetDefeat', 'My cables! You cut my cables!', 'ロープが！　きられた！')
    tx(m, 'JetAfter', 'JET: Enjoy the view. MADAM has all\nshe needs for opening night.', 'ジェット「けしきでも　たのしんで。　マダムは　もう　カップの　しょにちの　じゅんびが　できてるわ。')
    tx(m, 'Seal', 'JET dropped an invitation. It bears\nthe seal of the CHAMPIONS\' CUP...\f"Every CHAMPION\'s team, in one room.\nLock the doors. - MADAM ONYX"',
       'ジェットが　しょうたいじょうを　おとした。　チャンピオンズカップの　しるし‥\\p「チャンピオンの　ポケモンが　いちどに　そろう。　ドアに　かぎを。　マダム・オニキス」')
    script(m, 'Kyurem', '''
	lock
	faceplayer
	goto_if_lt VAR_QOL_UMBRA, 3, %%N_KyuremBound
	msgbox %%N_Text_Kyurem, MSGBOX_DEFAULT
	playmoncry SPECIES_KYUREM, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_KYUREM, 75
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, %%N_KyuremCaught
	msgbox %%N_Text_KyuremStays, MSGBOX_DEFAULT
	release
	end

%%N_KyuremCaught::
	setflag %(f)s
	removeobject LOCALID_VEILED_KYUREM
	msgbox %%N_Text_KyuremGone, MSGBOX_DEFAULT
	release
	end

%%N_KyuremBound::
	msgbox %%N_Text_KyuremBound, MSGBOX_DEFAULT
	release
	end
''' % dict(f=KYUREM))
    tx(m, 'KyuremBound', 'A great ice dragon strains against\nsteel cables.', 'こおりの　ドラゴンが　はがねの　ロープに　しばられている。')
    tx(m, 'Kyurem', 'The dragon lifts its head. Its eyes\nare like two empty rooms.\fIt wants to see how warm you burn!', 'ドラゴンが　あたまを　あげた。　からっぽの　へやの　ような　めだ。\\pあなたの　ねつを　ためしたい　ようだ！')
    tx(m, 'KyuremStays', 'It lay back down in the snow. It\nwill be here.', 'また　ゆきの　うえに　ふせた。　まだ　ここに　いる。')
    tx(m, 'KyuremGone', 'The wind dropped. For the first time\nin ages, the peak is quiet.', 'かぜが　やんだ。　やまに　しずけさが　もどった。')
    ball(m, 20, 17, 'ITEM_ICICLE_PLATE', I_SUMMIT)


# ----------------------------------------------------------- Mirage Dungeon

def lab(W, H, up=None, down=None, machines=(), desks=(), benches=(), plants_=()):
    """Olive-tiled lab hall (Skyrift's observatory floor, any size)."""
    r = g.Room(W, H, 'gTileset_BuildingFrlg', 'gTileset_SilphCo', source=sky.B4F)
    b3 = g.Room(1, 1, 'gTileset_BuildingFrlg', 'gTileset_SilphCo', source=sky.B3F)
    r.fill(0, 0, W, H, r.at(8, 0))
    r.fill(0, 2, W, 1, r.at(1, 0)); r.fill(0, 3, W, 1, r.at(1, 1)); r.fill(0, 4, W, H - 6, r.at(2, 3)); r.fill(1, 4, W - 2, 1, r.at(3, 2))
    for y in range(4, H - 2):
        r.set(1, y, r.at(1, 6))
    for y in range(3, H - 2):
        r.set(0, y, r.at(0, 1)); r.set(W - 1, y, r.at(23, 1))
    r.set(0, 2, r.at(0, 0)); r.set(W - 1, 2, r.at(23, 0))
    r.fill(1, H - 2, W - 2, 1, r.at(2, 8)); r.set(0, H - 2, r.at(0, 8)); r.set(W - 1, H - 2, r.at(7, 8))
    for yy in range(4):
        for xx in range(3):
            if down is not None:                         # stairs down, warp (down + 2, 4)
                r.set(down + xx, 2 + yy, b3.src[16 + yy][13 + xx])
            if up is not None:                           # stairs up, warp (up, 4)
                r.set(up + xx, 2 + yy, b3.src[yy][18 + xx])
    if down is not None:
        r.set(down, 2, r.at(1, 0))
    for x in machines:
        for yy in range(3):
            for xx in range(3):
                r.set(x + xx, 2 + yy, r.at(17 + xx, yy))
    for x, y in desks:
        for yy in range(3):
            for xx in range(3):
                r.set(x + xx, y + yy, r.at(18 + xx, 5 + yy))
    for x, y in benches:
        for xx in range(3):
            r.set(x + xx, y, r.at(2 + xx, 4)); r.set(x + xx, y + 1, r.at(2 + xx, 5)); r.set(x + xx, y + 2, (r.at(2 + xx, 6) & 0xF3FF) | (1 << 10))
    for x, y in plants_:
        r.set(x, y, r.at(1, 2)); r.set(x, y + 1, r.at(1, 3))
    return r


def mirage_ice():
    r = ice_frame(19, 17)
    B = silk.ice_block
    for x, y in ((5, 5), (6, 5), (12, 5), (13, 5), (5, 10), (9, 9), (13, 10), (6, 12), (12, 12), (9, 6)):
        r.set(x, y, B('rock'))
    return r


def mirage_glade():
    cv = g.Canvas(24, 22, 'gTileset_SeviiIslands67', seed=341)
    cv.forest(0, 0, 24, 4); cv.forest(0, 18, 24, 4); cv.forest(0, 4, 4, 14); cv.forest(20, 4, 4, 14)
    cv.rect(5, 6, 4, 4, 'tall'); cv.rect(15, 11, 4, 5, 'tall')
    cv.rect(10, 5, 4, 2, 'flowers'); cv.rect(6, 14, 3, 2, 'flowers')
    for x, y in ((10, 9), (16, 6), (6, 11)):
        cv.tree(x, y)
    return cv


# map, layout, entry (x, y), portal, three treasures, boss, map type, weather
MIRAGE_SPOTS = {
    'ICE': ((9, 14), (9, 3), ((3, 4), (15, 8), (4, 13))),
    'GRAVES': ((7, 16), (7, 4), ((1, 5), (13, 11), (2, 12))),
    'RUINS': ((11, 14), (11, 8), ((2, 2), (20, 2), (4, 11))),
    'LAB': ((11, 13), (10, 5), ((2, 6), (19, 6), (2, 12))),
    'GLADE': ((12, 16), (12, 4), ((5, 5), (18, 9), (5, 17))),
}


def mirage(ms):
    n = P + '_Mirage'
    warps = ''
    for i, (key, m) in enumerate(ms.items()):
        entry, portal, loot = MIRAGE_SPOTS[key]
        warps += '%s_Go%d::\n\twarp %s, %d, %d\n\twaitstate\n\tend\n\n' % (n, i, m.id, entry[0], entry[1])
        m.objects.append(g.obj('OBJ_EVENT_GFX_RIFT_DEN', portal[0], portal[1], n + '_EventScript_Portal'))
        m.objects.append(g.obj('OBJ_EVENT_GFX_VAR_0', portal[0], portal[1] + 1, n + '_EventScript_Boss', flag='FLAG_TEMP_4',
                               local_id='LOCALID_VEILED_MIRAGE_%s_BOSS' % key))
        for j, (x, y) in enumerate(loot):
            m.objects.append(g.obj('OBJ_EVENT_GFX_ITEM_BALL', x, y, '%s_EventScript_Loot%d' % (n, j), flag='FLAG_TEMP_%d' % (j + 1)))
        m.map_scripts = [('MAP_SCRIPT_ON_TRANSITION', n + '_OnTransition'), ('MAP_SCRIPT_ON_FRAME_TABLE', n + '_OnFrame')]
        wild(m.id, 'gVeiled_Mirage' + key.title(), rate=9, land=[('GASTLY', 30, 32)] * 12)
    m = ms['ICE']
    s = '''%N_OnTransition::
	special QoL_MirageInfo
	setflag FLAG_TEMP_4
	call_if_ne VAR_0x8006, 0, %N_SetBoss
	random 4
	call_if_eq VAR_RESULT, 0, %N_Hide1
	random 3
	call_if_eq VAR_RESULT, 0, %N_Hide2
	random 2
	call_if_eq VAR_RESULT, 0, %N_Hide3
	end

%N_SetBoss::
	clearflag FLAG_TEMP_4
	copyvar VAR_OBJ_GFX_ID_0, VAR_0x8006
	addvar VAR_OBJ_GFX_ID_0, 0x4000
	return

%N_Hide1::
	setflag FLAG_TEMP_1
	return

%N_Hide2::
	setflag FLAG_TEMP_2
	return

%N_Hide3::
	setflag FLAG_TEMP_3
	return

	.align 2
%N_OnFrame::
	map_script_2 VAR_TEMP_1, 0, %N_Arrive
	.2byte 0

%N_Arrive::
	lockall
	setvar VAR_TEMP_1, 1
	special QoL_MirageInfo
	goto_if_ne VAR_0x8006, 0, %N_ArriveBoss
	msgbox %N_Text_Floor, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

%N_ArriveBoss::
	msgbox %N_Text_FloorBoss, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

%N_EventScript_Loot0::
	setvar VAR_TEMP_2, 1
	goto %N_Loot
%N_EventScript_Loot1::
	setvar VAR_TEMP_2, 2
	goto %N_Loot
%N_EventScript_Loot2::
	setvar VAR_TEMP_2, 3
%N_Loot::
	lock
	setvar VAR_0x8004, 1
	special QoL_MirageLoot
	playfanfare MUS_OBTAIN_ITEM
	message %N_Text_Loot
	waitmessage
	waitfanfare
	waitbuttonpress
	closemessage
	removeobject VAR_LAST_TALKED
	release
	end

%N_EventScript_Boss::
	lock
	faceplayer
	special QoL_MirageInfo
	copyvar VAR_TEMP_3, VAR_0x8006
	copyvar VAR_TEMP_4, VAR_0x8007
	bufferspeciesname STR_VAR_1, VAR_TEMP_3
	msgbox %N_Text_Boss, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, %N_Stay
	playmoncry VAR_TEMP_3, CRY_MODE_ENCOUNTER
	waitmoncry
	copyvar VAR_0x8005, VAR_TEMP_3
	copyvar VAR_0x8006, VAR_TEMP_4
	special QoL_DenMon
	settotemboost B_POSITION_OPPONENT_LEFT, 1, 1, 1, 1, 1
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, %N_BossDown
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, %N_BossDown
%N_Stay::
	closemessage
	release
	end

%N_BossDown::
	setflag FLAG_TEMP_4
	removeobject VAR_LAST_TALKED
	setvar VAR_0x8004, 2
	special QoL_MirageLoot
	playfanfare MUS_OBTAIN_ITEM
	message %N_Text_BossLoot
	waitmessage
	waitfanfare
	waitbuttonpress
	closemessage
	release
	end

%N_EventScript_Portal::
	lock
	goto_if_unset FLAG_TEMP_4, %N_PortalShut
	special QoL_MirageInfo
	message %N_Text_Portal
	waitmessage
	dynmultipush %N_Text_Deeper, 0
	dynmultipush %N_Text_Leave, 1
	dynmultipush %N_Text_StayHere, 2
	dynmultistack 0, 0, FALSE, 3, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, 0, %N_Deeper
	goto_if_eq VAR_RESULT, 1, %N_Out
	goto %N_Stay

%N_PortalShut::
	msgbox %N_Text_PortalShut, MSGBOX_DEFAULT
	release
	end

%N_Deeper::
	special QoL_MirageNext
	copyvar VAR_TEMP_2, VAR_RESULT
	goto_if_eq VAR_TEMP_2, 5, %N_Bottom
	closemessage
	playse SE_WARP_IN
	fadescreen FADE_TO_WHITE
	switch VAR_TEMP_2
	case 0, %N_Go0
	case 1, %N_Go1
	case 2, %N_Go2
	case 3, %N_Go3
	goto %N_Go4

%N_Bottom::
	msgbox %N_Text_Bottom, MSGBOX_DEFAULT
%N_Out::
	special QoL_MirageLeave
	msgbox %N_Text_Out, MSGBOX_DEFAULT
	closemessage
	playse SE_WARP_OUT
	fadescreen FADE_TO_WHITE
	warp %T, 8, 26
	waitstate
	end

'''
    m.scripts += s.replace('%N', n).replace('%T', TOWN) + warps
    t = n + '_Text_'
    text(m, t + 'Floor', 'MIRAGE DUNGEON, FLOOR {STR_VAR_1}\nSHARDS CARRIED: {STR_VAR_2}', 'まぼろしダンジョン　{STR_VAR_1}かい\\nもっている　カケラ　{STR_VAR_2}')
    text(m, t + 'FloorBoss', 'MIRAGE DUNGEON, FLOOR {STR_VAR_1}\nSHARDS CARRIED: {STR_VAR_2}\fSomething strong guards the way\ndown!',
         'まぼろしダンジョン　{STR_VAR_1}かい\\nもっている　カケラ　{STR_VAR_2}\\pつよい　なにかが　みちを　まもっている！')
    text(m, t + 'Loot', 'You found MIRAGE SHARDS!\n+{STR_VAR_1}', 'まぼろしの　カケラを　みつけた！\\n{STR_VAR_1}')
    text(m, t + 'Boss', '{STR_VAR_1} blocks the portal, blazing\nwith strange light!\fFight it?', '{STR_VAR_1}が　ふしぎな　ひかりを　まとって　たちふさがる！\\pたたかう？')
    text(m, t + 'BossLoot', 'The guardian\'s light broke into\nMIRAGE SHARDS! +{STR_VAR_1}', 'まもりぬしの　ひかりが　カケラに　なった！\\n{STR_VAR_1}')
    text(m, t + 'Portal', 'FLOOR {STR_VAR_1}. You carry {STR_VAR_2} SHARDS.\nIf you faint, they are lost.', '{STR_VAR_1}かい。　カケラ　{STR_VAR_2}こ。\\nたおれたら　なくなってしまう。')
    text(m, t + 'PortalShut', 'The guardian holds the portal shut.', 'まもりぬしが　いりぐちを　とじている。')
    text(m, t + 'Deeper', 'GO DEEPER', 'もっと　したへ')
    text(m, t + 'Leave', 'LEAVE WITH SHARDS', 'カケラを　もって　でる')
    text(m, t + 'StayHere', 'STAY HERE', 'まだ　ここに　いる')
    text(m, t + 'Bottom', 'There is no floor below this one.\nYou have seen the whole dream!', 'この　したは　もう　ない。　ゆめの　すべてを　みたのだ！')
    text(m, t + 'Out', 'You carried out {STR_VAR_2} SHARDS.\nYou have {STR_VAR_3} in all.', 'カケラを　{STR_VAR_2}こ　もちかえった。\\nぜんぶで　{STR_VAR_3}こ。')


PRIZES = [('ITEM_EXP_CANDY_XL', 6, 'EXP. CANDY XL', 'けいけんアメXL'), ('ITEM_BOTTLE_CAP', 10, 'BOTTLE CAP', 'ぎんのおうかん'),
          ('ITEM_ABILITY_CAPSULE', 14, 'ABILITY CAPSULE', 'とくせいカプセル'), ('ITEM_ABILITY_PATCH', 20, 'ABILITY PATCH', 'とくせいパッチ'),
          ('ITEM_GOLD_BOTTLE_CAP', 30, 'GOLD BOTTLE CAP', 'きんのおうかん'), ('ITEM_MASTER_BALL', 50, 'MASTER BALL', 'マスターボール')]


def mirage_gate(m):
    n = P + '_Gate'
    m.objects.append(g.obj('OBJ_EVENT_GFX_RIFT_DEN', 8, 25, n + '_EventScript_Gate'))
    m.objects.append(g.obj('OBJ_EVENT_GFX_SCIENTIST', 10, 25, n + '_EventScript_Scholar'))
    s = '''%N_EventScript_Gate::
	lock
	special QoL_MirageInfo
	msgbox %N_Text_Gate, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, %N_Close
	special QoL_MirageStart
	goto QoL_Veiled_Mirage_Deeper

%N_Close::
	closemessage
	release
	end

%N_EventScript_Scholar::
	lock
	faceplayer
	special QoL_MirageInfo
	goto_if_ne VAR_QOL_UMBRA, 3, %N_Shop
	goto_if_lt VAR_0x8005, 5, %N_NeedPrism
	setvar VAR_QOL_UMBRA, 4
	msgbox %N_Text_Prism, MSGBOX_DEFAULT
	playfanfare MUS_RG_OBTAIN_KEY_ITEM
	message %N_Text_GotPrism
	waitmessage
	waitfanfare
	waitbuttonpress
	goto %N_Shop

%N_NeedPrism::
	msgbox %N_Text_NeedPrism, MSGBOX_DEFAULT
%N_Shop::
	special QoL_MirageInfo
	message %N_Text_Shop
	waitmessage
'''
    for i, (item, price, en, ja) in enumerate(PRIZES):
        s += '\tdynmultipush %%N_Text_Prize%d, %d\n' % (i, i)
        text(m, '%s_Text_Prize%d' % (n, i), '%s: %d' % (en, price), '%s　%d' % (ja, price))
    s += '''	dynmultipush QoL_Text_DestCancel, 9
	dynmultistack 0, 0, FALSE, 5, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
''' + ''.join('\tcase %d, %%N_Buy%d\n' % (i, i) for i in range(len(PRIZES))) + '''	msgbox %N_Text_Bye, MSGBOX_DEFAULT
	release
	end

%N_Poor::
	msgbox %N_Text_Poor, MSGBOX_DEFAULT
	goto %N_Shop

'''
    for i, (item, price, _, _) in enumerate(PRIZES):
        s += '%%N_Buy%d::\n\tsetvar VAR_0x8004, %d\n\tspecial QoL_MiragePay\n\tgoto_if_eq VAR_RESULT, FALSE, %%N_Poor\n\tgiveitem %s\n\tgoto %%N_Shop\n\n' % (i, price, item)
    m.scripts += s.replace('%N', n)
    t = n + '_Text_'
    text(m, t + 'Gate', 'The MIRAGE DUNGEON. Its floors are\nnever the same twice.\fEnter? (Best: FLOOR {STR_VAR_1})'.replace('{STR_VAR_1}', 'see the SCHOLAR') if False else
         'The MIRAGE DUNGEON. Its floors are\nnever the same twice. A guardian\nwaits on every fifth.\fStep inside?',
         'まぼろしダンジョン。　はいるたびに　かたちが　かわる。　5かいごとに　まもりぬしが　いる。\\pはいる？')
    text(m, t + 'Shop', 'SCHOLAR: SHARDS, please! You have\n{STR_VAR_3}. What would you like?', 'がくしゃ「カケラを　こうかんしよう！　いま　{STR_VAR_3}こ。　なにが　いい？')
    text(m, t + 'Poor', 'Not enough SHARDS for that. Leave\nthe dungeon on your feet and you\nkeep what you carry!', 'カケラが　たりないね。　たおれずに　でれば　もちかえれるよ！')
    text(m, t + 'Bye', 'Dream safely!', 'よい　ゆめを！')
    text(m, t + 'NeedPrism', 'SCHOLAR: A violet barrier in the\nstadium? Rift energy, like this!\fThe guardian on FLOOR 5 has a PRISM\nthat cuts through it. Reach FLOOR\n5 and come back out!',
         'がくしゃ「スタジアムに　むらさきの　バリア？　これと　おなじ　ちからだ！\\p5かいの　まもりぬしが　プリズムを　もっている。　5かいまで　いって　もどっておいで！')
    text(m, t + 'Prism', 'SCHOLAR: You\'ve been to FLOOR 5!\nThat glow on you is no ordinary\nlight. Hold still...', 'がくしゃ「5かいまで　いったんだね！　その　ひかり‥　うごかないで‥')
    text(m, t + 'GotPrism', '{PLAYER} received the RIFT PRISM!\nIt will break the stadium barrier.', '{PLAYER}は　さけめの　プリズムを　もらった！\\nスタジアムの　バリアを　やぶれる。')


# ------------------------------------------------ Champions' Cup and the base

CUP = [  # same order as sCupTrainers in src/qol_veiled.c: trainer, sprite
    ('TRAINER_CHAMPION_REMATCH_SQUIRTLE', 'BLUE'), ('TRAINER_STEVEN', 'STEVEN'), ('TRAINER_WALLACE', 'WALLACE'), ('TRAINER_WALLY_VR_5', 'WALLY'),
    ('TRAINER_SEIKA_CHAMPION_SEIJI', 'EXPERT_M'), ('TRAINER_SKYRIFT_VEGA', 'BEAUTY'), ('TRAINER_SKYRIFT_SIRIUS', 'COOLTRAINER_M'),
    ('TRAINER_NOVA_ALTAIR_BIRTH_ISLAND', 'HIKER_FRLG'), ('TRAINER_NOVA_DENEB_BIRTH_ISLAND', 'HEX_MANIAC'), ('TRAINER_VEILED_MIRA', 'LASS_FRLG'),
    ('TRAINER_LEADER_MISTY', 'MISTY'), ('TRAINER_LEADER_LT_SURGE', 'LT_SURGE'), ('TRAINER_LEADER_ERIKA', 'ERIKA'), ('TRAINER_LEADER_SABRINA', 'SABRINA'),
    ('TRAINER_LEADER_BLAINE', 'BLAINE'), ('TRAINER_BRAWLY_5', 'BRAWLY'), ('TRAINER_WINONA_5', 'WINONA'), ('TRAINER_FLANNERY_5', 'FLANNERY'),
]
RULES = [('OPEN CUP!\fAnything goes!', 'オープンカップ\\pなんでも　あり！'),
         ('LITTLE CUP!\fOnly POKéMON that have not evolved,\nbut still can.', 'リトルカップ\\pまだ　しんかして　いないが　しんかできる　ポケモンだけ。'),
         ('ONE-TYPE CUP!\fYour whole team must share a type\nwith its first POKéMON.', 'タイプカップ\\pてもち　ぜんぶが　せんとうの　ポケモンと　おなじ　タイプを　もつこと。'),
         ('DOUBLES CUP!\fTwo at a time. Bring two or more!', 'ダブルカップ\\p2ひきずつ　たたかう。　2ひき　いじょう　ひつよう！'),
         ('NO-LEGENDS CUP!\fLEGENDARY, MYTHICAL, ULTRA BEAST and\nPARADOX POKéMON stay home.', 'でんせつ　きんしカップ\\pでんせつ　まぼろし　ウルトラビースト　パラドックスは　つかえない。')]


def arena(m):
    n = m.name
    door(m, 6, 19, TOWN, 1)
    door(m, 6, 2, BASE1, 0)
    trainer('TRAINER_VEILED_MIRA', 'MIRA', 'Lass Frlg', 'Lass Frlg', 'Female', sky.party(
        ('Clefable @ Leftovers', 74, ['Moonblast', 'Flamethrower', 'Soft-Boiled', 'Calm Mind']), ('Ampharos', 74, ['Thunderbolt', 'Dragon Pulse', 'Focus Blast', 'Cotton Guard']),
        ('Espeon', 74, ['Psychic', 'Dazzling Gleam', 'Shadow Ball', 'Morning Sun']), ('Minior @ White Herb', 75, ['Shell Smash', 'Acrobatics', 'Rock Slide', 'Earthquake']),
        ('Togekiss', 75, ['Air Slash', 'Dazzling Gleam', 'Nasty Plot', 'Aura Sphere']), ('Metagross @ Life Orb', 76, ['Meteor Mash', 'Zen Headbutt', 'Earthquake', 'Bullet Punch'])), music='Female')
    on_transition(m, '\tsetflag FLAG_TEMP_11\n\tclearflag %s\n\tcall_if_ge %s, 3, %%N_NoOnyx\n\tcall_if_lt %s, 5, %%N_NoHost\n\tcall_if_ge %s, 4, %%N_NoBarrier\n'
                  % (tidal.NO_WHITEOUT, STAGE, STAGE, STAGE))
    for k, f in (('NoOnyx', 1), ('NoHost', 2), ('NoBarrier', 3)):
        m.scripts += '%s_%s::\n\tsetflag FLAG_TEMP_%d\n\treturn\n\n' % (n, k, f)
    talk(m, 'OBJ_EVENT_GFX_ONYX', 6, 8, 'Onyx', '\tmsgbox %N_Text_Onyx, MSGBOX_NPC\n\tend\n', flag='FLAG_TEMP_1')
    tx(m, 'Onyx', 'Oh! A CHAMPION, here already? I\'m\nMADAM ONYX. The CUP is my little\ngift to the world of TRAINERS.\f'
       'Eight CHAMPIONS and their very best\nPOKéMON, all under one roof. I can\nhardly sleep!\fWe\'re not open yet. Do enjoy the\nislands, won\'t you?',
       'あら！　もう　チャンピオンが？　わたくしは　マダム・オニキス。　この　カップは　トレーナーの　みなさまへの　おくりもの。\\p'
       '8にんの　チャンピオンと　さいこうの　ポケモンが　ひとつ　やねの　したに。　ねむれませんわ！\\pまだ　じゅんびちゅうですの。　しまの　かんこうを　どうぞ。')
    talk(m, 'OBJ_EVENT_GFX_RIFT_DEN', 6, 4, 'Barrier', '\tlockall\n\tplayse SE_BOO\n\tcall_if_lt VAR_QOL_UMBRA, 3, %N_BarrierEarly\n\tcall_if_eq VAR_QOL_UMBRA, 3, %N_BarrierLate\n\treleaseall\n\tend\n', flag='FLAG_TEMP_3')
    m.scripts += ('%(n)s_BarrierEarly::\n\tmsgbox %(n)s_Text_BarrierEarly, MSGBOX_DEFAULT\n\treturn\n\n'
                  '%(n)s_BarrierLate::\n\tmsgbox %(n)s_Text_BarrierLate, MSGBOX_DEFAULT\n\treturn\n\n' % dict(n=n))
    tx(m, 'BarrierEarly', '"STAFF ONLY." Violet light shimmers\nin front of the door.', '「かんけいしゃ　いがい　たちいり　きんし」\\nドアの　まえで　むらさきの　ひかりが　ゆれている。')
    tx(m, 'BarrierLate', 'ONYX is gone. A wall of rift light\nseals the door behind the arena.\fThe SCHOLAR by the MIRAGE DUNGEON\nstudies light like this.',
       'オニキスは　いない。　ドアは　さけめの　ひかりで　ふさがれている。\\pまぼろしダンジョンの　がくしゃなら　くわしい　はずだ。')
    lid = 'LOCALID_VEILED_CUP_RIVAL'
    m.objects.append(g.obj('OBJ_EVENT_GFX_GENTLEMAN_FRLG', 6, 7, n + '_EventScript_Host', flag='FLAG_TEMP_2'))
    m.objects.append(g.obj('OBJ_EVENT_GFX_VAR_0', 7, 8, '0x0', local_id=lid, move='MOVEMENT_TYPE_FACE_LEFT', flag='FLAG_TEMP_11'))
    s = '''%N_EventScript_Host::
	lock
	faceplayer
	special QoL_CupRule
	copyvar VAR_TEMP_5, VAR_0x8005
	copyvar VAR_TEMP_6, VAR_RESULT
	msgbox %N_Text_Host, MSGBOX_DEFAULT
	switch VAR_TEMP_6
''' + ''.join('\tcase %d, %%N_Rule%d\n' % (i, i) for i in range(5)) + '''	end

''' + ''.join('%%N_Rule%d::\n\tmsgbox %%N_Text_Rule%d, MSGBOX_DEFAULT\n\tgoto %%N_Ask\n\n' % (i, i) for i in range(5)) + '''%N_Ask::
	goto_if_eq VAR_TEMP_5, FALSE, %N_CantEnter
	msgbox %N_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, %N_Bye
	special QoL_CupDraw
	setvar VAR_TEMP_1, 0
%N_Round::
	special HealPlayerParty
	copyvar VAR_0x8004, VAR_TEMP_1
	special QoL_CupPick
	copyvar VAR_TEMP_2, VAR_0x8005
	copyvar VAR_TEMP_3, VAR_0x8006
	switch VAR_TEMP_1
	case 0, %N_Quarter
	case 1, %N_Semi
	msgbox %N_Text_Final, MSGBOX_DEFAULT
	goto %N_Enter
%N_Quarter::
	msgbox %N_Text_Quarter, MSGBOX_DEFAULT
	goto %N_Enter
%N_Semi::
	msgbox %N_Text_Semi, MSGBOX_DEFAULT
%N_Enter::
	closemessage
	switch VAR_TEMP_2
''' + ''.join('\tcase %d, %%N_Cup%d\n' % (i, i) for i in range(len(CUP))) + '\tend\n\n'
    for i, (t, gfx) in enumerate(CUP):
        s += ('%%N_Cup%d::\n\tsetvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_%s\n\tcall %%N_Show\n\ttrainerbattle_no_intro %s, %%N_Text_CupLose\n\tgoto %%N_After\n\n'
              % (i, gfx, t))
    s += '''%N_Show::
	playse SE_WARP_IN
	clearflag FLAG_TEMP_11
	addobject %L
	turnobject LOCALID_PLAYER, DIR_EAST
	delay 40
	setflag %W
	return

%N_After::
	clearflag %W
	specialvar VAR_TEMP_4, GetBattleOutcome
	copyvar VAR_0x8006, VAR_TEMP_3
	special QoL_CupAfter
	removeobject %L
	setflag FLAG_TEMP_11
	turnobject LOCALID_PLAYER, DIR_NORTH
	goto_if_ne VAR_TEMP_4, B_OUTCOME_WON, %N_Lost
	addvar VAR_TEMP_1, 1
	goto_if_lt VAR_TEMP_1, 3, %N_Round
	special HealPlayerParty
	special QoL_CupWon
	playfanfare MUS_OBTAIN_BADGE
	message %N_Text_Won
	waitmessage
	waitfanfare
	waitbuttonpress
	addmoney 30000
	giveitem ITEM_GOLD_BOTTLE_CAP
	giveitem ITEM_EXP_CANDY_XL, 3
	goto_if_set %C, %N_Bye
	giveitem ITEM_MASTER_BALL
	msgbox %N_Text_FirstWin, MSGBOX_DEFAULT
	givemon SPECIES_DREEPY, 30, shinyMode=SHINY_MODE_ALWAYS
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, %N_Bye
	setflag %C
	playfanfare MUS_RG_OBTAIN_KEY_ITEM
	message %N_Text_GotDreepy
	waitmessage
	waitfanfare
	waitbuttonpress
%N_Bye::
	msgbox %N_Text_Bye, MSGBOX_DEFAULT
	release
	end

%N_CantEnter::
	msgbox %N_Text_CantEnter, MSGBOX_DEFAULT
	release
	end

%N_Lost::
	special HealPlayerParty
	msgbox %N_Text_Lost, MSGBOX_DEFAULT
	release
	end

'''
    m.scripts += s.replace('%N', n).replace('%L', lid).replace('%W', tidal.NO_WHITEOUT).replace('%C', CUP1)
    tx(m, 'Host', 'Welcome to the CHAMPIONS\' CUP! The\nreal one, this time.\fEight TRAINERS, three rounds. The\nrules change every time! Today:',
       'チャンピオンズカップへ　ようこそ！　こんどは　ほんものです。\\p8にん　3かいせん。　ルールは　まいかい　かわります！　きょうは‥')
    for i, (en, ja) in enumerate(RULES):
        tx(m, 'Rule%d' % i, en, ja)
    tx(m, 'Ask', 'Your team may enter. Opponents match\nyour strongest POKéMON\'s level.\fWill you compete?', 'さんかできます。　あいては　あなたの　いちばん　つよい　ポケモンの　レベルに　あわせます。\\pでますか？')
    tx(m, 'CantEnter', 'Your team doesn\'t fit today\'s rules.\nChange it with your BOX LINK, or\ntry again later!', 'いまの　てもちでは　ルールに　あいません。　ボックスリンクで　かえるか　また　どうぞ！')
    tx(m, 'Quarter', 'QUARTERFINAL!\nYour opponent: {STR_VAR_1}!', 'じゅんじゅんけっしょう！\\nあいては　{STR_VAR_1}！')
    tx(m, 'Semi', 'SEMIFINAL! {STR_VAR_1}, who beat\n{STR_VAR_2}, steps up!', 'じゅんけっしょう！　{STR_VAR_2}を　やぶった　{STR_VAR_1}の　とうじょう！')
    tx(m, 'Final', 'THE FINAL! {STR_VAR_1} beat\n{STR_VAR_2} to get here!', 'けっしょう！　{STR_VAR_2}を　やぶった　{STR_VAR_1}と　たいせん！')
    tx(m, 'CupLose', 'What a match! Go win this thing!', 'いい　しょうぶだった！　ゆうしょう　しろよ！')
    tx(m, 'Lost', 'Out of the bracket! Your POKéMON are\nhealed. Next time, CHAMPION.', 'ざんねん　はいたいです！　ポケモンは　かいふくしました。　また　どうぞ。')
    tx(m, 'Won', 'YOU WIN THE CHAMPIONS\' CUP!\nCUPS WON: {STR_VAR_1}', 'チャンピオンズカップ　ゆうしょう！\\nゆうしょう　{STR_VAR_1}かい')
    tx(m, 'FirstWin', 'And for a first-time winner, a rare\npartner!', 'はじめての　ゆうしょうには　めずらしい　パートナーを！')
    tx(m, 'GotDreepy', '{PLAYER} received a shiny DREEPY!', '{PLAYER}は　いろちがいの　ドラメシヤを　もらった！')
    tx(m, 'Bye', 'The CUP will be waiting for you!', 'いつでも　おまちしております！')


def base(a, b):
    n = a.name
    door(a, 4, 4, ARENA, 1)                    # stairs down to here (they lead back up)
    door(a, 22, 4, BASE2, 0)
    door(b, 4, 4, BASE1, 1)
    umbra('TRAINER_VEILED_BASE_GRUNT_1', UMBRA_F, ('Gengar', 70, ['Shadow Ball', 'Sludge Bomb', 'Focus Blast', 'Hypnosis']),
          ('Bisharp', 70, ['Iron Head', 'Sucker Punch', 'Swords Dance', 'Low Kick']))
    umbra('TRAINER_VEILED_BASE_GRUNT_2', UMBRA_M, ('Drapion', 70, ['Knock Off', 'Poison Jab', 'Earthquake', 'Swords Dance']),
          ('Mimikyu', 70, ['Play Rough', 'Shadow Claw', 'Shadow Sneak', 'Swords Dance']))
    umbra('TRAINER_VEILED_BASE_GRUNT_3', UMBRA_F, ('Zoroark', 71, ['Night Daze', 'Flamethrower', 'Nasty Plot', 'Sludge Bomb']),
          ('Aegislash', 71, ['Shadow Ball', 'Flash Cannon', 'King\'s Shield', 'Shadow Sneak']))
    umbra('TRAINER_VEILED_SLATE_BASE', SLATE, ('Dusknoir @ Leftovers', 73, ['Poltergeist', 'Earthquake', 'Ice Punch', 'Pain Split']),
          ('Krookodile', 73, ['Earthquake', 'Crunch', 'Stone Edge', 'Taunt']), ('Toxicroak', 73, ['Drain Punch', 'Gunk Shot', 'Sucker Punch', 'Swords Dance']),
          ('Grimmsnarl', 73, ['Spirit Break', 'Darkest Lariat', 'Bulk Up', 'Drain Punch']), ('Chandelure @ Life Orb', 74, ['Shadow Ball', 'Fire Blast', 'Energy Ball', 'Calm Mind']))
    umbra('TRAINER_VEILED_JET_BASE', JET, ('Crobat', 73, ['Brave Bird', 'Cross Poison', 'Hypnosis', 'Roost']),
          ('Magnezone', 73, ['Thunderbolt', 'Flash Cannon', 'Tri Attack', 'Thunder Wave']), ('Weavile', 73, ['Knock Off', 'Icicle Crash', 'Ice Shard', 'Swords Dance']),
          ('Salazzle', 73, ['Flamethrower', 'Sludge Wave', 'Nasty Plot', 'Dragon Pulse']), ('Hydreigon @ Life Orb', 74, ['Dark Pulse', 'Draco Meteor', 'Flamethrower', 'Earth Power']))
    umbra('TRAINER_VEILED_ONYX', ONYX, ('Umbreon @ Leftovers', 76, ['Foul Play', 'Toxic', 'Moonlight', 'Protect']),
          ('Spiritomb', 76, ['Dark Pulse', 'Shadow Ball', 'Will-O-Wisp', 'Calm Mind']), ('Gengar', 77, ['Shadow Ball', 'Sludge Wave', 'Focus Blast', 'Destiny Bond']),
          ('Tyranitar', 77, ['Stone Edge', 'Crunch', 'Earthquake', 'Dragon Dance']), ('Roaring Moon', 77, ['Dragon Dance', 'Crunch', 'Acrobatics', 'Earthquake']),
          ('Darkrai @ Life Orb', 78, ['Dark Pulse', 'Dark Void', 'Sludge Bomb', 'Nasty Plot']))
    foe(a, 'OBJ_EVENT_GFX_UMBRA_F', 7, 10, 'Grunt1', 'MOVEMENT_TYPE_FACE_LEFT', 4, 'TRAINER_VEILED_BASE_GRUNT_1',
        ('The barrier! How did you...?', 'バリアが！　どうやって‥？'), ('MADAM will dock my pay!', 'きゅうりょう　へらされちゃう！'),
        ('There are cages for every CHAMPION\'s\nteam. Tonight was the night.', 'チャンピオンの　ポケモンよう　おりが　ある。　きょうが　ほんばんだったのに。'))
    foe(a, 'OBJ_EVENT_GFX_UMBRA_M', 14, 12, 'Grunt2', 'MOVEMENT_TYPE_FACE_LEFT', 4, 'TRAINER_VEILED_BASE_GRUNT_2',
        ('Stadium staff only! And you\'re not on\nthe list!', 'かんけいしゃ　いがい　たちいり　きんし！　リストに　ないぞ！'), ('You\'re on the list now.', 'リストに　いれておく‥'),
        ('I only joined for the coat.', 'コートが　ほしくて　はいったんだ。'))
    foe(a, 'OBJ_EVENT_GFX_UMBRA_F', 21, 10, 'Grunt3', 'MOVEMENT_TYPE_FACE_LEFT', 4, 'TRAINER_VEILED_BASE_GRUNT_3',
        ('Not one step closer to MADAM!', 'マダムには　ちかづかせない！'), ('One step closer...', 'ちかづかれた‥'),
        ('She talks to someone in the dark.\nNobody answers. I think.', 'マダムは　くらやみと　はなしてる。　だれも　こたえない。　たぶん。'))
    ball(a, 24, 13, 'ITEM_LIFE_ORB', I_BASE)
    sign(a, 11, 4, 'Machine', 'SWARM CALLER, MARK III\f"Range: WORLD. Fuel: DRAGON ICE.\nStatus: FUEL MISSING."', 'たいりょうはっせい　3ごうき\\p「はんい:　せかい。　ねんりょう:　ドラゴンの　こおり。　じょうたい:　ねんりょう　なし」')
    # the throne room
    t = b.name
    on_transition(b, '\tcall_if_ge %s, 5, %%N_Cleared\n' % STAGE)
    b.scripts += '%s_Cleared::\n\tsetflag FLAG_TEMP_1\n\treturn\n\n' % t
    for who, gfx, x, const in (('Slate', 'SLATE', 7, 'TRAINER_VEILED_SLATE_BASE'), ('Jet', 'JET', 13, 'TRAINER_VEILED_JET_BASE')):
        lab_ = '%s_EventScript_%s' % (t, who)
        b.objects.append(g.obj('OBJ_EVENT_GFX_' + gfx, x, 9, lab_, flag='FLAG_TEMP_1', local_id='LOCALID_VEILED_THRONE_' + gfx))
        b.scripts += ('%(l)s::\n\ttrainerbattle_single %(c)s, %(t)s_Text_%(w)sIntro, %(t)s_Text_%(w)sDefeat\n\tmsgbox %(t)s_Text_%(w)sPost, MSGBOX_AUTOCLOSE\n\tend\n\n'
                      % dict(l=lab_, c=const, t=t, w=who))
    tx(b, 'SlateIntro', 'SLATE: No ghosts down here. Only me.', 'スレート「ここに　ゆうれいは　いない。　おれだけだ。')
    tx(b, 'SlateDefeat', 'Then the shadow passes to you.', 'かげは　おまえに　うつった。')
    tx(b, 'SlatePost', 'SLATE: That girl in the manor... I\nheard her too. I didn\'t know what to\ndo about it.', 'スレート「あの　やしきの　こ‥　おれにも　きこえていた。　どうすれば　いいか　わからなかった。')
    tx(b, 'JetIntro', 'JET: You owe me a dragon!', 'ジェット「ドラゴンを　かえしてよ！')
    tx(b, 'JetDefeat', 'Fine! Keep it!', 'もういいわよ！')
    tx(b, 'JetPost', 'JET: MADAM said nobody would get\nhurt. I stopped asking who she\nmeant.', 'ジェット「だれも　きずつかないって　マダムは　いった。　だれの　ことか　きくのを　やめてたの。')
    talk(b, 'OBJ_EVENT_GFX_ONYX', 10, 6, 'Onyx', '''
	lock
	faceplayer
	goto_if_not_defeated TRAINER_VEILED_SLATE_BASE, %N_OnyxGuarded
	goto_if_not_defeated TRAINER_VEILED_JET_BASE, %N_OnyxGuarded
	playbgm MUS_ENCOUNTER_MAGMA, FALSE
	msgbox %N_Text_OnyxIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_VEILED_ONYX, %N_Text_OnyxDefeat
	msgbox %N_Text_OnyxAfter, MSGBOX_DEFAULT
	closemessage
	setvar VAR_QOL_UMBRA, 5
	fadescreen FADE_TO_BLACK
	setflag FLAG_TEMP_1
	removeobject LOCALID_VEILED_THRONE_ONYX
	removeobject LOCALID_VEILED_THRONE_SLATE
	removeobject LOCALID_VEILED_THRONE_JET
	fadedefaultbgm
	fadescreen FADE_FROM_BLACK
	msgbox %N_Text_End, MSGBOX_DEFAULT
	giveitem ITEM_MASTER_BALL
	msgbox %N_Text_End2, MSGBOX_DEFAULT
	release
	end

%N_OnyxGuarded::
	msgbox %N_Text_OnyxGuarded, MSGBOX_DEFAULT
	release
	end
''', local_id='LOCALID_VEILED_THRONE_ONYX', flag='FLAG_TEMP_1')
    tx(b, 'OnyxGuarded', 'ONYX: SLATE. JET. Our guest seems\nlost.', 'オニキス「スレート。　ジェット。　おきゃくさまが　まよって　いらっしゃるわ。')
    tx(b, 'OnyxIntro', 'ONYX: You could have had front-row\nseats, darling.\fI was CHAMPION once. When I lost, the\ncrowd left before I\'d dried my\neyes.\f'
       'So I\'ll gather every CHAMPION\'s\nPOKéMON in one room and turn off\nthe lights. No more crowds. No more\nCHAMPIONS.\fStarting with you!',
       'オニキス「さいぜんれつの　せきを　あげたのに。\\pわたくしも　むかし　チャンピオンでしたの。　まけた　よる　なみだが　かわく　まえに　みんな　かえっていったわ。\\p'
       'だから　すべての　チャンピオンの　ポケモンを　あつめて　あかりを　けすの。　かんきゃくも　チャンピオンも　もう　いらない。\\pまずは　あなたから！')
    tx(b, 'OnyxDefeat', 'And still nobody claps for me...', 'やっぱり　だれも　はくしゅ　してくれない‥')
    tx(b, 'OnyxAfter', 'ONYX: ...You\'re not leaving?\fYou lost once too, didn\'t you? And you\ncame back anyway.\fTell them the stadium is paid for.\nOpen it. Somebody ought to hear\nthat crowd.',
       'オニキス「‥かえらないの？\\pあなたも　まけた　ことが　あるのね。　それでも　もどってきた。\\pスタジアムの　おかねは　はらって　あるわ。　あけなさい。　だれかが　あの　かんせいを　きくべきよ。')
    tx(b, 'End', 'TEAM UMBRA has broken up! You open\nthe cages one by one.\fThere\'s a note on the last one: "For\nwhoever stops me."', 'アンブラだんは　かいさんした！　おりを　ひとつずつ　あけた。\\pさいごの　おりに　メモが　ある。\\n「わたくしを　とめた　ひとへ」')
    tx(b, 'End2', 'Up in the arena, people are cheering.\nThe CHAMPIONS\' CUP is open!', 'うえから　かんせいが　きこえる。　チャンピオンズカップの　はじまりだ！')


# ---------------------------------------------- Rift Dens and Swarm Rangers

DENS = [  # map folder or generated map, x, y (QoL_EventScript_RiftDen<index>)
    ('Route5_Frlg', 18, 31), ('Route11_Frlg', 15, 8), ('Route22_Frlg', 37, 6), ('Route25_Frlg', 38, 8),
    ('Route110', 14, 3), ('Route123', 44, 7), ('MAP_SEIKA_LANTERN_ROAD', 15, 19), ('MAP_SEIKA_TIDE_ROAD', 40, 8),
]


def dens():
    for i, (where, x, y) in enumerate(DENS):
        if where.startswith('MAP_'):
            c.MAPS[[m.id for m in c.MAPS].index(where)].objects.append(g.obj('OBJ_EVENT_GFX_RIFT_DEN', x, y, 'QoL_EventScript_RiftDen%d' % i))


def write_dens():
    """Adds the dens and rangers to Kanto's and Hoenn's own maps (idempotent)."""
    import glob
    jobs = {}
    for i, (where, x, y) in enumerate(DENS):
        if not where.startswith('MAP_'):
            jobs[where] = ('OBJ_EVENT_GFX_RIFT_DEN', x, y, 'QoL_EventScript_RiftDen%d' % i)
    jobs['PewterCity_Frlg'] = ('OBJ_EVENT_GFX_BEAUTY_FRLG', 22, 9, 'QoL_EventScript_StarCollector')  # data/scripts/qol_shiny.inc
    for f in glob.glob(os.path.join(c.ROOT, 'data/maps/*PokemonCenter_1F*/map.json')):
        name = f.split(os.sep)[-2]
        if name.startswith('Seika_'):
            continue
        d = json.load(open(f, encoding='utf-8'))
        if any(o.get('script') == 'QoL_EventScript_ShinyPainter' for o in d.get('object_events', ())):
            x, y = (12, 3) if 'FRLG' in d['layout'] else (11, 3)
            taken = {(o['x'], o['y']) for o in d['object_events'] if o['script'] != 'QoL_EventScript_SwarmRanger'}
            if not {(x, y), (x, y + 1)} & taken:
                jobs[name] = ('OBJ_EVENT_GFX_COOLTRAINER_F', x, y, 'QoL_EventScript_SwarmRanger')
            else:
                print('no room for a ranger in', name)
    for name, (gfx, x, y, scr) in jobs.items():
        f = os.path.join(c.ROOT, 'data/maps', name, 'map.json')
        raw = open(f, encoding='utf-8').read()
        d = json.loads(raw)
        d['object_events'] = [o for o in d['object_events'] if o.get('script') != scr]
        d['object_events'].append(g.obj(gfx, x, y, scr))
        new = json.dumps(d, ensure_ascii=False, indent=2) + '\n'
        if new != raw:
            open(f, 'w', encoding='utf-8').write(new)


# -------------------------------------------------------------------- build

def ug(name, mid, sec, layout, music, **kw):
    kw.setdefault('map_type', 'MAP_TYPE_INDOOR')
    if getattr(layout, 'primary', '') == 'gTileset_BuildingFrlg':
        kw.setdefault('border', [0x008] * 4)
    return add(g.MapDef('Veiled_' + name, mid, sec, layout, music, weather='WEATHER_NONE', cycling=False, running=True, escaping=False, **kw))


def build():
    t = add(g.MapDef('Veiled_Veilhaven', TOWN, SEC_TOWN, town_canvas(), 'MUS_RG_SEVII_67', 'MAP_TYPE_TOWN', border=g.SEA_BORDER))
    town(t)
    s = add(g.MapDef('Veiled_SafariReserve', SAFARI, SEC_SAFARI, safari_canvas(), 'MUS_RG_BERRY_PICK', 'MAP_TYPE_ROUTE', border=g.SEA_BORDER, cycling=False))
    link(TOWN, 'right', 5, SAFARI)             # town road y25-26 = reserve road y20-21
    safari(s)
    a = ug('Manor_1F', MANOR1, SEC_MANOR, manor1_room(), 'MUS_RG_POKE_TOWER', floor=1)
    b = ug('Manor_2F', MANOR2, SEC_MANOR, manor2_room(), 'MUS_RG_POKE_TOWER', floor=2)
    cel = ug('Manor_Cellar', CELLAR, SEC_MANOR, cellar_room(), 'MUS_RG_ROCKET_HIDEOUT', floor=-1)
    manor(a, b, cel)
    v = add(g.MapDef('Veiled_FrostveilVillage', VILLAGE, SEC_FROST, village_canvas(), 'MUS_RG_SEVII_45', 'MAP_TYPE_TOWN', weather='WEATHER_SNOW'))
    village(v)
    cv = ug('FrostveilCave', CAVE, SEC_FROST, cave_room(), 'MUS_RG_MT_MOON', map_type='MAP_TYPE_UNDERGROUND')
    cave(cv)
    su = add(g.MapDef('Veiled_FrostveilSummit', SUMMIT, SEC_FROST, summit_canvas(), 'MUS_RG_VICTORY_ROAD', 'MAP_TYPE_ROUTE', weather='WEATHER_SNOW', cycling=False))
    summit(su)
    ms = {}
    for key, layout in (('ICE', mirage_ice()), ('GRAVES', duskpeak.gym_room()), ('RUINS', 'LAYOUT_SEVEN_ISLAND_TANOBY_RUINS_MONEAN_CHAMBER'),
                        ('LAB', lab(22, 16, machines=(4, 15), desks=((4, 8), (15, 8)), plants_=((8, 4), (13, 4)))), ('GLADE', mirage_glade())):
        ms[key] = ug('Mirage_' + key.title(), M + 'MIRAGE_' + key, SEC_MIRAGE, layout, 'MUS_RG_SEVII_CAVE', show_name=False)
    ms['GLADE'].weather = 'WEATHER_SHADE'
    mirage(ms)
    ar = ug('CupArena', ARENA, SEC_CUP, 'LAYOUT_POKEMON_LEAGUE_CHAMPIONS_ROOM', 'MUS_RG_TRAINER_TOWER')
    arena(ar)
    b1 = ug('UmbraBase', BASE1, SEC_BASE, lab(26, 17, up=None, down=2, machines=(7, 11, 16), desks=((4, 8), (17, 8)), benches=((10, 8), (10, 12)), plants_=((6, 4), (20, 4), (1, 12))), 'MUS_RG_ROCKET_HIDEOUT')
    for yy in range(4):                        # stairs on to the throne room, warp (22,4)
        for xx in range(3):
            b3 = g.Room(1, 1, 'gTileset_BuildingFrlg', 'gTileset_SilphCo', source=sky.B3F)
            b1.layout.set(22 + xx, 2 + yy, b3.src[yy][18 + xx])
    b2 = ug('UmbraThrone', BASE2, SEC_BASE, lab(21, 15, down=2, machines=(6, 12, 15), plants_=((9, 4), (11, 4), (1, 9), (19, 9))), 'MUS_RG_ROCKET_HIDEOUT')
    base(b1, b2)
    dens()
    # the Fly map
    import flymap
    import region_map as rm
    flymap.FLAGS['VEILHAVEN'] = FLY
    flymap._ENTRIES.append(('VEILHAVEN', TOWN, 'HEAL_LOCATION_VEILED_VEILHAVEN', SEC_TOWN))
    secs = {x['id']: x for x in c.MAPSECS}
    for sec, x, y, kind, ja in GEO:
        rm.VEILED_SECTIONS.append((sec, x, y, 1, 1, kind))
        secs[sec].update(x=x, y=y, width=1, height=1, name_ja=ja)


def write():
    write_dens()
    tidal.write()
