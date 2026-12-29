"""The Tidal Isles (docs/TIDAL_ISLES.md): Shiny Meadow, the Eevee Garden and
the Boss Tower, plus the Night Market (from Lanternport) and the Sunken
Observatory (from Riftwake Harbor). Comes last in build.py, so every flag,
trainer and map before it keeps its number.
"""
import json
import os

import common as c
import skyrift as sky
from common import g, add, door, wild, mapsec, trainer, flag, link

SEC_MEADOW = mapsec('MAPSEC_TIDAL_SHINY_MEADOW', 'SHINY MEADOW')
SEC_GARDEN = mapsec('MAPSEC_TIDAL_EEVEE_GARDEN', 'EEVEE GARDEN')
SEC_TOWER = mapsec('MAPSEC_TIDAL_BOSS_TOWER', 'BOSS TOWER')
SEC_SUNKEN = mapsec('MAPSEC_TIDAL_SUNKEN_OBSERVATORY', 'SUNKEN OBSERV.')
SEC_MARKET = mapsec('MAPSEC_TIDAL_NIGHT_MARKET', 'NIGHT MARKET')
NAME_JA = {SEC_MEADOW: 'ヒカリのそうげん', SEC_GARDEN: 'イーブイのにわ', SEC_TOWER: 'ボスタワー',
           SEC_SUNKEN: 'しずんだてんもんだい', SEC_MARKET: 'よるのいちば'}
CELLS = {SEC_MEADOW: (21, 13), SEC_GARDEN: (22, 13), SEC_TOWER: (21, 12), SEC_SUNKEN: (24, 13), SEC_MARKET: (18, 14)}

NO_WHITEOUT = flag('FLAG_QOL_TIDAL_NO_WHITEOUT', 'in a Boss Tower climb: losing doesn\'t black out')
TOWER_WON = flag('FLAG_QOL_TIDAL_TOWER_WON', 'first full Boss Tower climb')
GARDEN_PRIZE = flag('FLAG_QOL_TIDAL_GARDEN_PRIZE', 'got the Eevee Garden\'s shiny Eevee')
LAMPS = flag('FLAG_QOL_TIDAL_LAMPS', 'solved the Sunken Observatory\'s star-stones')
PALKIA = flag('FLAG_QOL_TIDAL_PALKIA', 'Palkia left the Sunken Observatory')
ITEM_MEADOW = flag('FLAG_QOL_TIDAL_ITEM_MEADOW', 'Shiny Meadow item ball')
ITEM_SUNKEN = flag('FLAG_QOL_TIDAL_ITEM_SUNKEN', 'Sunken Observatory item ball')

MEADOW, GARDEN, TOWER = 'MAP_TIDAL_SHINY_MEADOW', 'MAP_TIDAL_EEVEE_GARDEN', 'MAP_TIDAL_BOSS_TOWER'
HALL, VAULT, MARKET = 'MAP_TIDAL_SUNKEN_HALL', 'MAP_TIDAL_SUNKEN_VAULT', 'MAP_TIDAL_NIGHT_MARKET'
P = 'QoL_Tidal'
JA = {}     # map name -> {label: Japanese}


def text(m, label, en, ja):
    m.scripts += c.T(label, en)
    JA.setdefault(m.name, {})[label] = ja


def npc(m, gfx, x, y, who, en, ja, move='MOVEMENT_TYPE_FACE_DOWN'):
    m.objects.append(g.obj(gfx, x, y, '%s_EventScript_%s' % (m.name, who), move=move))
    m.scripts += '%s_EventScript_%s::\n\tmsgbox %s_Text_%s, MSGBOX_NPC\n\tend\n\n' % (m.name, who, m.name, who)
    text(m, '%s_Text_%s' % (m.name, who), en, ja)


def sign(m, x, y, who, en, ja):
    m.bgs.append(g.sign(x, y, '%s_EventScript_%s' % (m.name, who), 'BG_EVENT_PLAYER_FACING_ANY'))
    m.scripts += '%s_EventScript_%s::\n\tmsgbox %s_Text_%s, MSGBOX_SIGN\n\tend\n\n' % (m.name, who, m.name, who)
    text(m, '%s_Text_%s' % (m.name, who), en, ja)


# ------------------------------------------------------------ Shiny Meadow

def meadow_canvas():
    cv = g.Canvas(34, 40, 'gTileset_SeviiIslands67', seed=201)
    cv.forest(0, 0, 10, 10)
    cv.forest(24, 0, 10, 10)
    cv.forest(0, 10, 4, 20)
    cv.forest(30, 10, 4, 6)
    cv.forest(30, 20, 4, 10)              # east: opening at y 16..19 (Eevee Garden)
    cv.rect(0, 30, 34, 10, 'sea')
    cv.rect(4, 26, 26, 4, 'beach')
    # the Boss Tower on its rock, door (16,7)
    cv.stamp(sky.TT, 52, 0, 14, 9, 10, 0, skip={(i, 8) for i in range(14) if i not in (5, 6, 7)})
    cv.rect(15, 9, 3, 17, 'path')
    cv.rect(18, 17, 16, 2, 'path')
    for x, y, w, h in ((5, 11, 8, 5), (20, 11, 9, 4), (5, 19, 8, 6), (20, 21, 9, 4)):
        cv.rect(x, y, w, h, 'tall')
    for x, y, w, h in ((13, 11, 2, 3), (18, 13, 2, 3), (13, 21, 2, 3), (18, 21, 2, 2), (5, 17, 6, 1), (22, 16, 6, 1)):
        cv.rect(x, y, w, h, 'flowers')
    cv.put(14, 25, g.SIGN)
    cv.put(19, 16, g.SIGN)
    g.pier(cv, 15, 28, 3, 6)
    return cv


def meadow(m):
    door(m, 16, 7, TOWER, 0)
    sign(m, 14, 25, 'Sign', 'SHINY MEADOW\nWild POKéMON gleam here. Look for\nthe sparkle!',
         'ヒカリのそうげん\\nここの　ポケモンは　かがやく。　キラキラを　さがそう！')
    sign(m, 19, 16, 'Sign2', 'NORTH: BOSS TOWER\nEAST: EEVEE GARDEN', 'きた:　ボスタワー\\nひがし:　イーブイのにわ')
    npc(m, 'OBJ_EVENT_GFX_BEAUTY_FRLG', 12, 27, 'Beauty',
        'Shiny POKéMON are everywhere in\nthis meadow!\fThey twinkle when they appear, so\nkeep your eyes and ears open.',
        'この　そうげんには　いろちがいが　いっぱい！\\pあらわれる　とき　キラッと　ひかるの。　めと　みみを　すましてね。')
    m.objects.append(g.obj('OBJ_EVENT_GFX_NURSE_FRLG', 20, 26, m.name + '_EventScript_Nurse'))
    m.scripts += ('%(n)s_EventScript_Nurse::\n\tlock\n\tfaceplayer\n\tmsgbox %(n)s_Text_Nurse, MSGBOX_DEFAULT\n\tclosemessage\n'
                  '\tplayfanfare MUS_HEAL\n\tspecial HealPlayerParty\n\twaitfanfare\n'
                  '\tmsgbox %(n)s_Text_NurseDone, MSGBOX_DEFAULT\n\trelease\n\tend\n\n' % dict(n=m.name))
    text(m, m.name + '_Text_Nurse', 'A seaside picnic is the best\nmedicine! Let your POKéMON rest.',
         'うみべの　ピクニックが　いちばんの　くすり！　ポケモンを　やすませてあげて。')
    text(m, m.name + '_Text_NurseDone', 'All better! Have fun out there.', 'げんきに　なったわ！　たのしんできてね。')
    m.objects.append(g.obj('OBJ_EVENT_GFX_ITEM_BALL', 28, 12, m.name + '_EventScript_Item', flag=ITEM_MEADOW))
    m.scripts += '%s_EventScript_Item::\n\tfinditem ITEM_STAR_PIECE\n\tend\n\n' % m.name
    # the ferry
    m.objects.append(g.obj('OBJ_EVENT_GFX_SAILOR_FRLG', 16, 33, P + '_EventScript_Sailor', move='MOVEMENT_TYPE_FACE_UP'))
    m.objects.append(g.obj('OBJ_EVENT_GFX_SS_TIDAL', 16, 35, '0x0', move='MOVEMENT_TYPE_FACE_RIGHT', elevation=1))
    m.scripts += (
        P + '_EventScript_Sailor::\n\tlock\n\tfaceplayer\n\tmessage QoL_Skyrift_Ferry_Text_Where\n\twaitmessage\n'
        '\tdynmultipush QoL_Skyrift_Ferry_Text_Vermilion, 0\n\tcall_if_set FLAG_QOL_STARFALL_DONE, ' + P + '_PushLanternport\n'
        '\tcall ' + P + '_PushSkyrift\n\tcall QoL_EventScript_PushVeiled\n\tdynmultipush QoL_Text_DestCancel, 9\n'
        '\tdynmultistack 0, 0, FALSE, 5, FALSE, 0, DYN_MULTICHOICE_CB_NONE\n'
        '\tswitch VAR_RESULT\n\tcase 0, QoL_EventScript_SailToKanto\n\tcase 1, QoL_EventScript_SailToSeika\n'
        '\tcase 2, QoL_EventScript_SailToSkyrift\n\tcase 10, QoL_EventScript_SailToVeiled\n'
        '\tmsgbox QoL_Text_TidalComeBack, MSGBOX_DEFAULT\n\trelease\n\tend\n\n'
        + P + '_PushLanternport::\n\tdynmultipush QoL_Skyrift_Ferry_Text_Lanternport, 1\n\treturn\n\n'
        + P + '_PushSkyrift::\n\tgoto_if_unset FLAG_QOL_SKYRIFT_CHOSEN, Common_EventScript_NopReturn\n'
        '\tdynmultipush QoL_Skyrift_Ferry_Text_Skyrift, 2\n\treturn\n\n'
        'QoL_EventScript_SailToTidal::\n\tcall QoL_EventScript_SetSail\n\twarp ' + MEADOW + ', 16, 31\n\twaitstate\n\trelease\n\tend\n\n')
    text(m, P + '_Text_Dest', 'SHINY MEADOW', 'ヒカリのそうげん')
    wild(MEADOW, 'gTidal_ShinyMeadow',
         land=[('PONYTA', 30, 34), ('CHARMANDER', 30, 32), ('RALTS', 30, 34), ('SHINX', 30, 34), ('SWABLU', 32, 36),
               ('VULPIX_ALOLA', 32, 36), ('GROWLITHE', 32, 36), ('RIOLU', 34, 38), ('GIBLE', 34, 38),
               ('METANG', 36, 40), ('DRATINI', 36, 40), ('LARVITAR', 38, 42)],
         water=[('MAGIKARP', 30, 34), ('WINGULL', 30, 34), ('SHELLDER', 32, 36), ('LAPRAS', 35, 40), ('GYARADOS', 38, 42)],
         fishing=[('MAGIKARP', 20, 25), ('MAGIKARP', 25, 30), ('MAGIKARP', 30, 34), ('HORSEA', 30, 34), ('STARYU', 30, 34),
                  ('MAGIKARP', 34, 38), ('HORSEA', 34, 38), ('CORSOLA', 34, 38), ('GYARADOS', 36, 40), ('FEEBAS', 36, 40)])


# ------------------------------------------------------------- Eevee Garden

EEVEES = [  # species, x, y, trainer, class, pic, gender, sprite, moves, partner, partner moves, intro, defeat (en, ja)
    ('Vaporeon', 8, 8, 'MARINA', 'Swimmer F Frlg', 'Swimmer F Frlg', 'Female', 'OBJ_EVENT_GFX_SWIMMER_F_LAND',
     ['Scald', 'Ice Beam', 'Wish', 'Shadow Ball'], 'Lanturn', ['Volt Switch', 'Scald', 'Ice Beam', 'Thunder Wave'],
     'VAPOREON melts into the pond.\nCan you find her?', 'シャワーズは　いけに　とけちゃうの。　みつけられる？'),
    ('Jolteon', 14, 6, 'VOLKER', 'Camper Frlg', 'Camper Frlg', 'Male', 'OBJ_EVENT_GFX_CAMPER_FRLG',
     ['Thunderbolt', 'Shadow Ball', 'Volt Switch', 'Charm'], 'Electivire', ['Wild Charge', 'Ice Punch', 'Earthquake', 'Cross Chop'],
     'JOLTEON\'s fur is all static.\nMine too!', 'サンダースの　けは　ビリビリ。　おれの　かみも！'),
    ('Flareon', 22, 6, 'EMBERLY', 'Picnicker Frlg', 'Picnicker Frlg', 'Female', 'OBJ_EVENT_GFX_PICNICKER_FRLG',
     ['Flare Blitz', 'Superpower', 'Quick Attack', 'Will-O-Wisp'], 'Ninetales', ['Flamethrower', 'Extrasensory', 'Nasty Plot', 'Will-O-Wisp'],
     'FLAREON is the warmest pillow in\nthe world!', 'ブースターは　せかいいち　あったかい　まくらよ！'),
    ('Espeon', 28, 8, 'DAWNA', 'Psychic Frlg', 'Psychic F', 'Female', 'OBJ_EVENT_GFX_LASS_FRLG',
     ['Psychic', 'Shadow Ball', 'Dazzling Gleam', 'Morning Sun'], 'Gardevoir', ['Psychic', 'Moonblast', 'Thunderbolt', 'Calm Mind'],
     'ESPEON saw you coming at sunrise.', 'エーフィは　あなたが　くるのを　ひので　から　しってたわ。'),
    ('Umbreon', 28, 16, 'NOCTIS', 'Cooltrainer Frlg', 'Cooltrainer M Frlg', 'Male', 'OBJ_EVENT_GFX_COOLTRAINER_M',
     ['Foul Play', 'Toxic', 'Moonlight', 'Protect'], 'Weavile', ['Night Slash', 'Icicle Crash', 'Ice Shard', 'Swords Dance'],
     'UMBREON\'s rings glow when it\'s\ntime to fight. See?', 'ブラッキーの　わが　ひかる。　たたかいの　ときだ。'),
    ('Leafeon', 22, 19, 'FERN', 'Pkmn Breeder Frlg', 'Pokemon Breeder Frlg', 'Female', 'OBJ_EVENT_GFX_WOMAN_3_FRLG',
     ['Leaf Blade', 'X-Scissor', 'Swords Dance', 'Synthesis'], 'Roserade', ['Giga Drain', 'Sludge Bomb', 'Shadow Ball', 'Sleep Powder'],
     'LEAFEON keeps this garden green.\nShh, it\'s napping in the sun.', 'リーフィアが　この　にわを　みどりに　してるの。　しーっ　ひるね　ちゅう。'),
    ('Glaceon', 14, 19, 'SNOWDEN', 'Black Belt Frlg', 'Black Belt Frlg', 'Male', 'OBJ_EVENT_GFX_BLACK_BELT_FRLG',
     ['Ice Beam', 'Shadow Ball', 'Freeze-Dry', 'Mirror Coat'], 'Mamoswine', ['Icicle Crash', 'Earthquake', 'Ice Shard', 'Stone Edge'],
     'Training with GLACEON keeps me\ncool. Literally.', 'グレイシアとの　しゅぎょうは　クールだ。　ほんとうに　さむい。'),
    ('Sylveon', 8, 16, 'RIBBONA', 'Beauty Frlg', 'Beauty Frlg', 'Female', 'OBJ_EVENT_GFX_BEAUTY_FRLG',
     ['Moonblast', 'Psyshock', 'Calm Mind', 'Mystical Fire'], 'Clefable', ['Moonblast', 'Flamethrower', 'Thunderbolt', 'Moonlight'],
     'SYLVEON tied a ribbon on my heart.\nLet\'s dance!', 'ニンフィアが　わたしの　ハートに　リボンを　むすんだの。　おどりましょ！'),
]


def garden_canvas():
    cv = g.Canvas(38, 26, 'gTileset_SeviiIslands67', seed=211)
    cv.forest(0, 0, 38, 4)
    cv.forest(0, 22, 38, 4)
    cv.forest(34, 4, 4, 18)
    cv.forest(0, 4, 4, 8)                 # west: opening at y 12..15 (Shiny Meadow)
    cv.forest(0, 16, 4, 6)
    cv.rect(0, 13, 32, 2, 'path')
    cv.rect(16, 11, 6, 6, 'path')         # the middle of the garden
    for x, y in ((14, 8), (22, 8), (8, 10), (28, 10)):
        cv.rect(x, y, 1, 13 - y, 'path')
    for x, y in ((14, 15), (22, 15), (8, 15), (28, 15)):
        cv.rect(x, y, 1, 3 if y + 3 < 19 and x in (14, 22) else 1, 'path')
    cv.pond(5, 5, 6, 2)
    for x, y, w, h in ((11, 9, 2, 3), (16, 6, 5, 3), (24, 9, 3, 3), (30, 5, 3, 4), (5, 18, 6, 3), (16, 18, 5, 3),
                       (25, 18, 6, 3), (11, 16, 2, 2), (24, 16, 3, 1)):
        cv.rect(x, y, w, h, 'flowers')
    for x, y in ((12, 4), (18, 4), (26, 4), (32, 10), (32, 18), (12, 20), (24, 20)):
        cv.tree(x, y)
    cv.put(5, 12, g.SIGN)
    return cv


def garden(m):
    sign(m, 5, 12, 'Sign', 'EEVEE GARDEN\nEight friends, eight evolutions.',
         'イーブイのにわ\\n8ひきの　なかま　8つの　しんか')
    checks = ''
    for sp, x, y, name, cls, pic, gender, gfx, moves, sp2, moves2, en, ja in EEVEES:
        const = 'TRAINER_TIDAL_GARDEN_' + sp.upper()
        trainer(const, name, cls, pic, gender, sky.party((sp2, 50, moves2), (sp + ' @ Leftovers', 52, moves)),
                music='Male' if gender == 'Male' else 'Female')
        who = name.title()
        label = '%s_EventScript_%s' % (m.name, who)
        m.objects.append(g.obj('OBJ_EVENT_GFX_QOL_' + sp.upper(), x, y, '%s_EventScript_Mon%s' % (m.name, sp)))
        m.objects.append(g.obj(gfx, x + 1, y, label, trainer='TRAINER_TYPE_NONE'))
        m.scripts += ('%(m)s_EventScript_Mon%(sp)s::\n\tlock\n\tfaceplayer\n\twaitse\n\tplaymoncry SPECIES_%(up)s, CRY_MODE_NORMAL\n'
                      '\tmsgbox %(m)s_Text_Mon%(sp)s, MSGBOX_DEFAULT\n\twaitmoncry\n\trelease\n\tend\n\n'
                      '%(l)s::\n\ttrainerbattle_single %(c)s, %(m)s_Text_%(w)sIntro, %(m)s_Text_Defeat\n'
                      '\tmsgbox %(m)s_Text_Post, MSGBOX_AUTOCLOSE\n\tend\n\n'
                      % dict(m=m.name, sp=sp, up=sp.upper(), l=label, c=const, w=who))
        text(m, '%s_Text_Mon%s' % (m.name, sp), '%s: Vee!' % sp.upper(), 'ブイ！')
        text(m, '%s_Text_%sIntro' % (m.name, who), en, ja)
        checks += '\tgoto_if_not_defeated %s, %s_Garden_NotYet\n' % (const, P)
    text(m, m.name + '_Text_Defeat', 'What a pair you make!', 'いい　コンビだね！')
    text(m, m.name + '_Text_Post', 'Beat all eight of us, then see the\nGARDENER in the middle!',
         '8にん　ぜんいんに　かったら　まんなかの　にわしさんに　あってね！')
    # the gardener and his prize
    m.objects.append(g.obj('OBJ_EVENT_GFX_QOL_EEVEE', 20, 13, '0x0', move='MOVEMENT_TYPE_LOOK_AROUND'))
    m.objects.append(g.obj('OBJ_EVENT_GFX_OLD_MAN_1', 19, 12, P + '_Garden_EventScript_Gardener'))
    m.scripts += (P + '_Garden_EventScript_Gardener::\n\tlock\n\tfaceplayer\n\tgoto_if_set %(f)s, %(p)s_Done\n%(c)s'
                  '\tmsgbox %(p)s_Text_Prize, MSGBOX_DEFAULT\n'
                  '\tgivemon SPECIES_EEVEE, 20, shinyMode=SHINY_MODE_ALWAYS\n'
                  '\tgoto_if_eq VAR_RESULT, MON_CANT_GIVE, %(p)s_NoRoom\n\tsetflag %(f)s\n'
                  '\tplayfanfare MUS_RG_OBTAIN_KEY_ITEM\n\tmessage %(p)s_Text_Got\n\twaitmessage\n\twaitfanfare\n'
                  '%(p)s_Done::\n\tmsgbox %(p)s_Text_Done, MSGBOX_DEFAULT\n\trelease\n\tend\n\n'
                  '%(p)s_NoRoom::\n\tmsgbox %(p)s_Text_NoRoom, MSGBOX_DEFAULT\n\trelease\n\tend\n\n'
                  '%(p)s_NotYet::\n\tmsgbox %(p)s_Text_NotYet, MSGBOX_DEFAULT\n\trelease\n\tend\n\n'
                  % dict(f=GARDEN_PRIZE, p=P + '_Garden', c=checks))
    n = P + '_Garden_Text_'
    text(m, n + 'NotYet', 'Welcome to my garden! Eight\nTRAINERS care for it with me.\f'
         'Win against all eight, and I have\na very special friend for you.',
         'わしの　にわへ　ようこそ！　8にんの　トレーナーが　てつだって　くれておる。\\pぜんいんに　かったら　とくべつな　なかまを　あげよう。')
    text(m, n + 'Prize', 'All eight! Marvelous!\fThis little one was born under a\nlucky star. Please, take it.',
         '8にん　ぜんいんか！　みごとじゃ！\\pこの　こは　うんの　いい　ほしの　したで　うまれた。　つれていって　おくれ。')
    text(m, n + 'Got', '{PLAYER} received a shiny EEVEE!', '{PLAYER}は　いろちがいの　イーブイを　もらった！')
    text(m, n + 'NoRoom', 'You have no room for it! Come back\nwhen you do.', 'もう　もてないようじゃ。　あけてから　おいで。')
    text(m, n + 'Done', 'Which way will it grow? Eight\nroads, and all of them lovely.', 'どんな　すがたに　なるかのう。　8つの　みち　どれも　すてきじゃ。')


# --------------------------------------------------------------- Boss Tower

BOSSES = [  # same order as sBosses in src/qol_extras.c, 8 a region
    ('TRAINER_LEADER_BROCK', 'BROCK'), ('TRAINER_LEADER_MISTY', 'MISTY'), ('TRAINER_LEADER_LT_SURGE', 'LT_SURGE'),
    ('TRAINER_LEADER_ERIKA', 'ERIKA'), ('TRAINER_LEADER_KOGA', 'KOGA'), ('TRAINER_LEADER_SABRINA', 'SABRINA'),
    ('TRAINER_LEADER_BLAINE', 'BLAINE'), ('TRAINER_LEADER_GIOVANNI', 'GIOVANNI'),
    ('TRAINER_ROXANNE_5', 'ROXANNE'), ('TRAINER_BRAWLY_5', 'BRAWLY'), ('TRAINER_WATTSON_5', 'WATTSON'),
    ('TRAINER_FLANNERY_5', 'FLANNERY'), ('TRAINER_NORMAN_5', 'NORMAN'), ('TRAINER_WINONA_5', 'WINONA'),
    ('TRAINER_JUAN_5', 'JUAN'), None,
    ('TRAINER_SEIKA_LEADER_WICK', 'COOLTRAINER_M'), ('TRAINER_SEIKA_LEADER_SUMI', 'EXPERT_F'),
    ('TRAINER_SEIKA_LEADER_KAYA', 'WOMAN_3_FRLG'), ('TRAINER_SEIKA_LEADER_TOBIN', 'EXPERT_M'),
    ('TRAINER_SEIKA_LEADER_NAGI', 'SWIMMER_F_LAND'), ('TRAINER_SEIKA_LEADER_AYAME', 'BEAUTY'),
    ('TRAINER_SEIKA_LEADER_RIME', 'EXPERT_M'), ('TRAINER_SEIKA_LEADER_TOMOE', 'CHANNELER'),
    ('TRAINER_SEIKA_CHAMPION_SEIJI', 'EXPERT_M'),
]


def tower(m):
    door(m, 9, 15, MEADOW, 0)
    n = P + '_Tower'
    boss = 'LOCALID_TIDAL_BOSS'
    m.objects.append(g.obj('OBJ_EVENT_GFX_NURSE_FRLG', 4, 9, n + '_EventScript_Nurse'))
    m.objects.append(g.obj('OBJ_EVENT_GFX_GENTLEMAN_FRLG', 9, 10, n + '_EventScript_Guide'))
    m.objects.append(g.obj('OBJ_EVENT_GFX_VAR_0', 10, 11, '0x0', local_id=boss, move='MOVEMENT_TYPE_FACE_LEFT',
                           flag='FLAG_TEMP_11'))
    m.map_scripts = [('MAP_SCRIPT_ON_TRANSITION', n + '_OnTransition')]
    s = ('%(n)s_OnTransition::\n\tsetflag FLAG_TEMP_11\n\tclearflag %(nw)s\n\tend\n\n'
         '%(n)s_EventScript_Nurse::\n\tlock\n\tfaceplayer\n\tcall EventScript_PkmnCenterNurse_Frlg\n\trelease\n\tend\n\n'
         '%(n)s_EventScript_Guide::\n\tlock\n\tfaceplayer\n'
         '\tgoto_if_unset FLAG_QOL_SEIKA_CHAMPION, %(n)s_Closed\n'
         '\tmsgbox %(n)s_Text_Hello, MSGBOX_YESNO\n\tgoto_if_eq VAR_RESULT, NO, %(n)s_Bye\n'
         '\tsetvar VAR_TEMP_1, 0\n\tspecial HealPlayerParty\n'
         '%(n)s_Round::\n\tcopyvar VAR_0x8004, VAR_TEMP_1\n\tspecial QoL_BossTowerPick\n'
         '\tcopyvar VAR_TEMP_2, VAR_0x8005\n\tcopyvar VAR_TEMP_3, VAR_0x8006\n'
         '\tswitch VAR_TEMP_2\n' % dict(n=n, nw=NO_WHITEOUT))
    for i, b in enumerate(BOSSES):
        if b:
            s += '\tcase %d, %s_Boss%d\n' % (i, n, i)
    s += '\tend\n\n'
    for i, b in enumerate(BOSSES):
        if b:
            s += ('%(n)s_Boss%(i)d::\n\tsetvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_%(g)s\n\tcall %(n)s_Enter\n'
                  '\ttrainerbattle_no_intro %(t)s, %(n)s_Text_Lose\n\tgoto %(n)s_After\n\n'
                  % dict(n=n, i=i, g=b[1], t=b[0]))
    s += ('%(n)s_Enter::\n\tclosemessage\n\tplayse SE_WARP_IN\n\tclearflag FLAG_TEMP_11\n\taddobject %(b)s\n\tdelay 20\n'
          '\tturnobject LOCALID_PLAYER, DIR_EAST\n\tmsgbox %(n)s_Text_Next, MSGBOX_DEFAULT\n\tclosemessage\n'
          '\tsetflag %(nw)s\n\treturn\n\n'
          '%(n)s_After::\n\tclearflag %(nw)s\n\tspecialvar VAR_TEMP_4, GetBattleOutcome\n'
          '\tcopyvar VAR_0x8006, VAR_TEMP_3\n\tspecial QoL_BossTowerAfter\n'
          '\tremoveobject %(b)s\n\tturnobject LOCALID_PLAYER, DIR_NORTH\n\tgoto_if_ne VAR_TEMP_4, B_OUTCOME_WON, %(n)s_Lost\n'
          '\taddvar VAR_TEMP_1, 1\n'
          '\tgoto_if_eq VAR_TEMP_1, 3, %(n)s_Landing1\n\tgoto_if_eq VAR_TEMP_1, 6, %(n)s_Landing2\n'
          '\tgoto_if_eq VAR_TEMP_1, 9, %(n)s_Landing3\n\tgoto_if_eq VAR_TEMP_1, 10, %(n)s_Top\n'
          '\tgoto %(n)s_Round\n\n'
          '%(n)s_Landing1::\n\tgiveitem ITEM_BOTTLE_CAP\n\tgoto %(n)s_Rest\n\n'
          '%(n)s_Landing2::\n\tgiveitem ITEM_GOLD_BOTTLE_CAP\n\tgoto %(n)s_Rest\n\n'
          '%(n)s_Landing3::\n\tgiveitem ITEM_RARE_CANDY, 5\n'
          '%(n)s_Rest::\n\tspecial HealPlayerParty\n\tplayfanfare MUS_HEAL\n\twaitfanfare\n'
          '\tmsgbox %(n)s_Text_Rest, MSGBOX_YESNO\n\tgoto_if_eq VAR_RESULT, YES, %(n)s_Round\n'
          '%(n)s_Bye::\n\tmsgbox %(n)s_Text_Bye, MSGBOX_DEFAULT\n\trelease\n\tend\n\n'
          '%(n)s_Top::\n\tspecial HealPlayerParty\n\tplayfanfare MUS_OBTAIN_BADGE\n\tmsgbox %(n)s_Text_Top, MSGBOX_DEFAULT\n'
          '\twaitfanfare\n\tgiveitem ITEM_ABILITY_PATCH\n\tgoto_if_set %(tw)s, %(n)s_Bye\n\tsetflag %(tw)s\n'
          '\tgiveitem ITEM_MASTER_BALL\n\tgoto %(n)s_Bye\n\n'
          '%(n)s_Lost::\n\tspecial HealPlayerParty\n\tmsgbox %(n)s_Text_Lost, MSGBOX_DEFAULT\n\trelease\n\tend\n\n'
          '%(n)s_Closed::\n\tmsgbox %(n)s_Text_Closed, MSGBOX_DEFAULT\n\trelease\n\tend\n\n'
          % dict(n=n, b=boss, nw=NO_WHITEOUT, tw=TOWER_WON))
    m.scripts += s
    t = n + '_Text_'
    text(m, t + 'Hello', 'Welcome to the BOSS TOWER!\fTen battles: three LEADERS each\nfrom KANTO, HOENN and SEIKA, then\nthe CHAMPION.\f'
         'They start at Lv. 70 and get\nstronger. You rest every third\nwin. Your partner may join you.\fWill you climb?',
         'ボスタワーへ　ようこそ！\\pカントー　ホウエン　セイカの　リーダー　3にんずつ　さいごに　チャンピオン。　ぜんぶで　10せんです。\\p'
         'レベル70から　だんだん　つよく　なります。　3せんごとに　かいふくします。\\pのぼりますか？')
    text(m, t + 'Closed', 'Welcome to the BOSS TOWER!\fOnly the CHAMPION of KANTO, HOENN\nand SEIKA may climb. Come back\nwhen that\'s you!',
         'ボスタワーへ　ようこそ！\\pカントーと　ホウエンと　セイカの　チャンピオンだけが　のぼれます。　また　どうぞ！')
    text(m, t + 'Next', 'Battle {STR_VAR_2}!\nHere comes {STR_VAR_1}!', 'だい{STR_VAR_2}せん！\\n{STR_VAR_1}の　とうじょう！')
    text(m, t + 'Lose', 'Magnificent! Go on, climb higher!', 'みごと！　もっと　うえへ　すすめ！')
    text(m, t + 'Rest', 'Your POKéMON are rested.\nKeep climbing?', 'ポケモンは　かいふくしました。\\nつづけますか？')
    text(m, t + 'Top', 'You reached the top! Three regions\nof LEADERS, and a CHAMPION!\fThe tower salutes you!',
         'ちょうじょうです！　3つの　ちほうの　リーダーと　チャンピオンに　かちました！\\pおめでとうございます！')
    text(m, t + 'Lost', 'So close! Your POKéMON are healed.\nThe tower will be waiting.', 'おしかった！　ポケモンは　かいふくしました。　また　ちょうせんしてください。')
    text(m, t + 'Bye', 'The BOSS TOWER is always open to\nyou.', 'いつでも　おまちしております。')


# ------------------------------------------------------- Sunken Observatory

def hall_room():
    r = sky.obs1_room()
    floor, void = r.at(1, 5), r.at(0, 0)
    r.fill(sky.OW // 2 - 1, sky.OH - 2, 3, 1, floor)       # no door: you came down by bell
    r.fill(sky.OW // 2 - 1, sky.OH - 1, 3, 1, void)
    return r


def vault_room():
    r = sky.obs2_room()
    for y, sy, sx in ((2, 0, 1), (3, 1, 1), (4, 2, 3), (5, 3, 2)):       # no way up from here
        r.fill(18, y, 3, 1, r.at(sx, sy))
    return r


STONES = [('SIRIUS', 'シリウス', 13, 10), ('VEGA', 'ベガ', 8, 6), ('ALTAIR', 'アルタイル', 13, 6), ('DENEB', 'デネブ', 8, 10)]


def sunken(h, v):
    n = P + '_Sunken'
    hb = c.MAPS[[m.id for m in c.MAPS].index(sky.HARBOR)]
    # the diving bell on Riftwake's shore
    hb.objects.append(g.obj('OBJ_EVENT_GFX_SAILOR_FRLG', 12, 22, n + '_EventScript_Bell'))
    hb.scripts += (n + '_EventScript_Bell::\n\tlock\n\tfaceplayer\n\tgoto_if_unset FLAG_QOL_SKYRIFT_CLIMAX, %(n)s_BellWait\n'
                   '\tmsgbox %(n)s_Text_Bell, MSGBOX_YESNO\n\tgoto_if_eq VAR_RESULT, NO, %(n)s_BellNo\n\tclosemessage\n'
                   '\tplayse SE_M_DIVE\n\tfadescreen FADE_TO_BLACK\n\twarp %(h)s, 10, 11\n\twaitstate\n\tend\n\n'
                   '%(n)s_BellWait::\n\tmsgbox %(n)s_Text_BellWait, MSGBOX_DEFAULT\n\trelease\n\tend\n\n'
                   '%(n)s_BellNo::\n\trelease\n\tend\n\n' % dict(n=n, h=HALL))
    text(hb, n + '_Text_BellWait', 'My diving bell goes right to the\nsea floor. But the rift makes the\nwater boil.\f'
         'Once somebody calms that sky, come\nand see me!',
         'おれの　せんすい　ベルは　うみの　そこまで　いける。　だが　さけめの　せいで　うみが　あれてる。\\pそらが　おちついたら　また　きてくれ！')
    text(hb, n + '_Text_Bell', 'The sea\'s calm at last! And there\nis a second OBSERVATORY down there,\nfull of air.\fTake the diving bell down?',
         'やっと　うみが　しずまった！　そこには　もうひとつの　てんもんだいが　ある。　くうきも　あるぞ。\\pせんすい　ベルで　おりるか？')
    # the hall
    door(h, 16, 2, VAULT, 0)
    door(v, 3, 4, HALL, 0)
    h.objects.append(g.obj('OBJ_EVENT_GFX_SAILOR_FRLG', 9, 12, n + '_EventScript_Up'))
    h.objects.append(g.obj('OBJ_EVENT_GFX_PUSHABLE_BOULDER_FRLG', 16, 2, n + '_EventScript_Rubble', local_id='LOCALID_TIDAL_RUBBLE', flag=LAMPS))
    h.map_scripts = [('MAP_SCRIPT_ON_TRANSITION', n + '_OnTransition')]
    h.scripts += (n + '_OnTransition::\n\tsetvar VAR_TEMP_2, 0\n\tend\n\n'
                  '%(n)s_EventScript_Up::\n\tlock\n\tfaceplayer\n\tmsgbox %(n)s_Text_Up, MSGBOX_YESNO\n'
                  '\tgoto_if_eq VAR_RESULT, NO, %(n)s_BellNo\n\tclosemessage\n\tplayse SE_M_DIVE\n\tfadescreen FADE_TO_BLACK\n'
                  '\twarp %(hb)s, 12, 23\n\twaitstate\n\tend\n\n'
                  '%(n)s_EventScript_Rubble::\n\tmsgbox %(n)s_Text_Rubble, MSGBOX_SIGN\n\tend\n\n' % dict(n=n, hb=sky.HARBOR))
    text(h, n + '_Text_Up', 'Ready to go back up?', 'うえに　もどるか？')
    text(h, n + '_Text_Rubble', 'A boulder blocks the stairs. Thin\nlines of light run from it to the\nfour star-stones.',
         'いわが　かいだんを　ふさいでいる。　ひかりの　すじが　4つの　ほしいしへ　のびている。')
    for i, (en, ja, x, y) in enumerate(STONES):
        h.objects.append(g.obj('OBJ_EVENT_GFX_METEORITE', x, y, '%s_EventScript_Stone%d' % (n, i)))
        h.scripts += ('%(n)s_EventScript_Stone%(i)d::\n\tlock\n\tmsgbox %(n)s_Text_Stone%(i)d, MSGBOX_YESNO\n'
                      '\tgoto_if_eq VAR_RESULT, NO, %(n)s_BellNo\n\tgoto_if_set %(f)s, %(n)s_Lit\n'
                      '\tgoto_if_ne VAR_TEMP_2, %(i)d, %(n)s_Wrong\n\taddvar VAR_TEMP_2, 1\n\tplayse SE_SHINY\n'
                      '\tgoto_if_eq VAR_TEMP_2, 4, %(n)s_Solved\n\tgoto %(n)s_Lit\n\n' % dict(n=n, i=i, f=LAMPS))
        text(h, '%s_Text_Stone%d' % (n, i), 'A star-stone. The name %s\nis carved on it. Touch it?' % en,
             'ほしいしだ。　%sと　きざまれている。　さわる？' % ja)
    h.scripts += ('%(n)s_Lit::\n\tmsgbox %(n)s_Text_Lit, MSGBOX_DEFAULT\n\trelease\n\tend\n\n'
                  '%(n)s_Wrong::\n\tsetvar VAR_TEMP_2, 0\n\tplayse SE_BOO\n\tmsgbox %(n)s_Text_Wrong, MSGBOX_DEFAULT\n\trelease\n\tend\n\n'
                  '%(n)s_Solved::\n\tsetflag %(f)s\n\tmsgbox %(n)s_Text_Solved, MSGBOX_DEFAULT\n\tclosemessage\n'
                  '\tplayse SE_M_ROCK_THROW\n\tremoveobject LOCALID_TIDAL_RUBBLE\n\trelease\n\tend\n\n' % dict(n=n, f=LAMPS))
    text(h, n + '_Text_Lit', 'The star-stone glows softly.', 'ほしいしが　やさしく　ひかっている。')
    text(h, n + '_Text_Wrong', 'All of the star-stones went dark.', 'ほしいしの　ひかりが　ぜんぶ　きえた。')
    text(h, n + '_Text_Solved', 'All four star-stones blaze! The\nboulder by the stairs crumbles.', '4つの　ほしいしが　かがやいた！　かいだんの　いわが　くずれおちた。')
    # Vega's records
    logs = [
        (10, 3, 'VEGA\'S RECORD, YEAR 1\fWe built our first OBSERVATORY by\nthe sea. ALTAIR laughed at my\ncharts. DENEB paid for the roof.\f'
         'We only wanted to look up.', 'ベガの　きろく　1ねんめ\\pうみべに　さいしょの　てんもんだいを　たてた。　アルタイルは　わらい　デネブは　やねの　おかねを　だした。\\pわたくしたちは　ただ　ほしを　みたかった。'),
        (12, 3, 'STAR CHART\f"Wake the stones in the order of\ntheir light, brightest first."\f'
         'SIRIUS outshines every star.\nVEGA is brighter than ALTAIR.\nDENEB looks faintest: she is the\nfarthest away.',
         'ほしの　ず\\p「あかるい　じゅんに　ほしいしを　おこせ。」\\pシリウスは　どの　ほしより　あかるい。　ベガは　アルタイルより　あかるい。　デネブは　いちばん　とおく　いちばん　くらい。'),
    ]
    for i, (x, y, en, ja) in enumerate(logs):
        sign(h, x, y, 'Log%d' % i, en, ja)
    # the vault
    sign(v, 7, 4, 'Log2', 'VEGA\'S LAST RECORD HERE\fThe sea rose in one night. SIRIUS\ncarried us out, one by one.\f'
         'Something opened space itself to\nhold the water back. It saved us.\fI have searched the sky for it\never since. I was looking the\nwrong way.',
         'ここでの　さいごの　きろく\\pひとばんで　うみが　あがった。　シリウスが　みんなを　はこびだした。\\pなにかが　くうかんを　ひらき　みずを　とめて　くれた。\\p'
         'それから　ずっと　そらを　さがしてきた。　さがす　ばしょを　まちがえて　いたのだ。')
    v.objects.append(g.obj('OBJ_EVENT_GFX_ITEM_BALL', 2, 11, n + '_EventScript_Item', flag=ITEM_SUNKEN))
    v.objects.append(g.obj('OBJ_EVENT_GFX_QOL_PALKIA', 18, 7, n + '_EventScript_Palkia', local_id='LOCALID_TIDAL_PALKIA', flag=PALKIA))
    v.scripts += ('%(n)s_EventScript_Item::\n\tfinditem ITEM_LUSTROUS_ORB\n\tend\n\n'
                  '%(n)s_EventScript_Palkia::\n\tlock\n\tfaceplayer\n\tmsgbox %(n)s_Text_Palkia, MSGBOX_DEFAULT\n'
                  '\tplaymoncry SPECIES_PALKIA, CRY_MODE_ENCOUNTER\n\twaitmoncry\n\tsetwildbattle SPECIES_PALKIA, 80\n'
                  '\tsetflag FLAG_SYS_CTRL_OBJ_DELETE\n\tspecial BattleSetup_StartLegendaryBattle\n\tclearflag FLAG_SYS_CTRL_OBJ_DELETE\n'
                  '\tspecialvar VAR_RESULT, GetBattleOutcome\n\tgoto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, %(n)s_Caught\n'
                  '\tmsgbox %(n)s_Text_PalkiaStays, MSGBOX_DEFAULT\n\trelease\n\tend\n\n'
                  '%(n)s_Caught::\n\tsetflag %(f)s\n\tremoveobject LOCALID_TIDAL_PALKIA\n'
                  '\tmsgbox %(n)s_Text_PalkiaGone, MSGBOX_DEFAULT\n\trelease\n\tend\n\n' % dict(n=n, f=PALKIA))
    text(v, n + '_Text_Palkia', 'The air folds like paper.\fThe keeper of this place turns its\npearl-bright eyes on you!',
         'くうかんが　かみの　ように　おれまがる。\\pこの　ばしょの　まもりぬしが　こちらを　むいた！')
    text(v, n + '_Text_PalkiaStays', 'It folded back into place, still\nholding up the sea.', 'また　もとの　ばしょで　うみを　ささえている。')
    text(v, n + '_Text_PalkiaGone', 'The walls creak... but they hold.\nIt left the space sealed behind it.', 'かべが　きしむ‥　だが　もちこたえた。　くうかんは　とじられた　ままだ。')


# ------------------------------------------------------------- Night Market

def market_canvas():
    cv = g.Canvas(28, 22, 'gTileset_VermilionCity', seed=221)
    cv.forest(0, 0, 28, 4)
    cv.forest(0, 4, 4, 18)
    cv.forest(24, 4, 4, 18)
    cv.forest(4, 18, 20, 4)
    cv.rect(5, 8, 18, 9, 'beach')
    for x in (5, 9, 13, 17):              # shop fronts along the back
        cv.stamp('LAYOUT_VERMILION_CITY', 27, 21, 4, 4, x + 1, 4)
    for x, y, w, h in ((6, 10, 3, 1), (11, 10, 3, 1), (16, 10, 3, 1), (20, 10, 2, 1), (10, 14, 2, 1), (16, 14, 2, 1)):
        cv.rect(x, y, w, h, 'flowers')
    return cv


def market(m):
    n = P + '_Market'
    lp = c.MAPS[[x.id for x in c.MAPS].index('MAP_SEIKA_LANTERNPORT')]
    lp.objects.append(g.obj('OBJ_EVENT_GFX_CHANNELER', 15, 14, n + '_EventScript_Lamplighter'))
    lp.scripts += ('%(n)s_EventScript_Lamplighter::\n\tlock\n\tfaceplayer\n\tspecial QoL_IsNight\n'
                   '\tgoto_if_eq VAR_RESULT, TRUE, %(n)s_Night\n'
                   '\tmsgbox %(n)s_Text_Day, MSGBOX_YESNO\n\tgoto_if_eq VAR_RESULT, NO, %(n)s_Close\n\tgoto %(n)s_Go\n\n'
                   '%(n)s_Night::\n\tmsgbox %(n)s_Text_Night, MSGBOX_YESNO\n\tgoto_if_eq VAR_RESULT, NO, %(n)s_Close\n'
                   '%(n)s_Go::\n\tclosemessage\n\tfadescreen FADE_TO_BLACK\n\tdelay 30\n\twarp %(m)s, 14, 15\n\twaitstate\n\tend\n\n'
                   '%(n)s_Close::\n\trelease\n\tend\n\n' % dict(n=n, m=MARKET))
    text(lp, n + '_Text_Day', 'The NIGHT MARKET only opens after\ndark, down a lane no map shows.\f'
         'Shall we sit and wait until the\nlanterns are lit?', 'よるの　いちばは　くらく　なってから　ひらくのさ。　ちずに　ない　こみちの　おくでね。\\pあかりが　ともるまで　まつかい？')
    text(lp, n + '_Text_Night', 'The lanterns are lit. The NIGHT\nMARKET is open!\fFollow me?', 'あかりが　ともった。　よるの　いちばが　ひらいたよ！\\pついて　くるかい？')
    m.objects.append(g.obj('OBJ_EVENT_GFX_CHANNELER', 14, 16, n + '_EventScript_Leave', move='MOVEMENT_TYPE_FACE_UP'))
    for gfx, x, who in (('OBJ_EVENT_GFX_CLERK', 7, 'Rare'), ('OBJ_EVENT_GFX_GENTLEMAN_FRLG', 12, 'Battle'),
                        ('OBJ_EVENT_GFX_EXPERT_F', 17, 'Mystery'), ('OBJ_EVENT_GFX_ROCKER', 21, 'Game')):
        m.objects.append(g.obj(gfx, x, 9, '%s_EventScript_%s' % (n, who)))
    shop = lambda who, items: ('%(n)s_EventScript_%(w)s::\n\tlock\n\tfaceplayer\n\tmessage gText_HowMayIServeYou\n\twaitmessage\n'
                               '\tpokemart %(n)s_%(w)sItems\n\tmsgbox gText_PleaseComeAgain\n\trelease\n\tend\n\n\t.align 2\n%(n)s_%(w)sItems::\n'
                               % dict(n=n, w=who) + ''.join('\t.2byte ITEM_%s\n' % i for i in items) + '\t.2byte ITEM_NONE\n\trelease\n\tend\n\n')
    m.scripts += ('%(n)s_EventScript_Leave::\n\tlock\n\tfaceplayer\n\tmsgbox %(n)s_Text_Leave, MSGBOX_YESNO\n'
                  '\tgoto_if_eq VAR_RESULT, NO, %(n)s_Close\n\tclosemessage\n\tfadescreen FADE_TO_BLACK\n'
                  '\twarp MAP_SEIKA_LANTERNPORT, 15, 15\n\twaitstate\n\tend\n\n' % dict(n=n)
                  + shop('Rare', ['RARE_CANDY', 'EXP_CANDY_XL', 'PP_UP', 'PP_MAX', 'BOTTLE_CAP', 'GOLD_BOTTLE_CAP',
                                  'ABILITY_CAPSULE', 'ABILITY_PATCH', 'LUCKY_EGG'])
                  + shop('Battle', ['CHOICE_BAND', 'CHOICE_SPECS', 'CHOICE_SCARF', 'LIFE_ORB', 'LEFTOVERS', 'FOCUS_SASH',
                                    'ASSAULT_VEST', 'EVIOLITE'])
                  + '%(n)s_EventScript_Mystery::\n\tlock\n\tfaceplayer\n\tshowmoneybox 0, 0\n\tmsgbox %(n)s_Text_Mystery, MSGBOX_YESNO\n'
                  '\tgoto_if_eq VAR_RESULT, NO, %(n)s_NoDeal\n\tcheckmoney 20000\n\tgoto_if_eq VAR_RESULT, FALSE, %(n)s_NoMoney\n'
                  '\tspecial QoL_MysteryMon\n\tgivemon VAR_0x8006, 30\n\tgoto_if_eq VAR_RESULT, MON_CANT_GIVE, %(n)s_NoRoom\n'
                  '\tremovemoney 20000\n\tupdatemoneybox\n\tbufferspeciesname STR_VAR_1, VAR_0x8006\n'
                  '\tplayfanfare MUS_RG_OBTAIN_KEY_ITEM\n\tmessage %(n)s_Text_MysteryGot\n\twaitmessage\n\twaitfanfare\n\twaitbuttonpress\n'
                  '%(n)s_NoDeal::\n\thidemoneybox\n\tcloselmessage\n\trelease\n\tend\n\n'.replace('closelmessage', 'closemessage') % dict(n=n)
                  + '%(n)s_NoMoney::\n\thidemoneybox\n\tmsgbox %(n)s_Text_NoMoney, MSGBOX_DEFAULT\n\trelease\n\tend\n\n'
                  '%(n)s_NoRoom::\n\thidemoneybox\n\tmsgbox %(n)s_Text_NoRoom, MSGBOX_DEFAULT\n\trelease\n\tend\n\n'
                  '%(n)s_EventScript_Game::\n\tlock\n\tfaceplayer\n\tshowmoneybox 0, 0\n\tmsgbox %(n)s_Text_Game, MSGBOX_YESNO\n'
                  '%(n)s_GameAsk::\n\tgoto_if_eq VAR_RESULT, NO, %(n)s_NoDeal\n\tcheckmoney 1000\n\tgoto_if_eq VAR_RESULT, FALSE, %(n)s_NoMoney\n'
                  '\tremovemoney 1000\n\tupdatemoneybox\n\tplayse SE_SHOP\n\tmessage %(n)s_Text_GamePick\n\twaitmessage\n'
                  '\tdynmultipush %(n)s_Text_Left, 0\n\tdynmultipush %(n)s_Text_Middle, 1\n\tdynmultipush %(n)s_Text_Right, 2\n'
                  '\tdynmultistack 20, 0, TRUE, 3, FALSE, 0, DYN_MULTICHOICE_CB_NONE\n\tcopyvar VAR_TEMP_1, VAR_RESULT\n'
                  '\tplayse SE_BIKE_HOP\n\tdelay 20\n\tplayse SE_BIKE_HOP\n\tdelay 20\n\trandom 3\n'
                  '\tgoto_if_ne VAR_RESULT, VAR_TEMP_1, %(n)s_GameLose\n\tmsgbox %(n)s_Text_GameWin, MSGBOX_DEFAULT\n\trandom 5\n'
                  '\tswitch VAR_RESULT\n\tcase 0, %(n)s_Prize0\n\tcase 1, %(n)s_Prize1\n\tcase 2, %(n)s_Prize2\n'
                  '\tgiveitem ITEM_BIG_NUGGET\n\tgoto %(n)s_GameAgain\n'
                  '%(n)s_Prize0::\n\tgiveitem ITEM_RARE_CANDY\n\tgoto %(n)s_GameAgain\n'
                  '%(n)s_Prize1::\n\tgiveitem ITEM_BOTTLE_CAP\n\tgoto %(n)s_GameAgain\n'
                  '%(n)s_Prize2::\n\tgiveitem ITEM_PP_UP\n\tgoto %(n)s_GameAgain\n'
                  '%(n)s_GameLose::\n\tmsgbox %(n)s_Text_GameLose, MSGBOX_DEFAULT\n'
                  '%(n)s_GameAgain::\n\tmsgbox %(n)s_Text_GameAgain, MSGBOX_YESNO\n\tgoto %(n)s_GameAsk\n\n' % dict(n=n))
    t = n + '_Text_'
    text(m, t + 'Leave', 'Back to LANTERNPORT?', 'トモシビタウンに　もどるかい？')
    text(m, t + 'Mystery', 'A POKéMON sleeps in this box. Even\nI don\'t know which one!\f¥20,000, and it\'s yours. Dare you?',
         'この　はこに　ポケモンが　ねむっておる。　なにが　でるかは　わしも　しらん！\\p20000えんで　おまえさんの　ものじゃ。　どうする？')
    text(m, t + 'MysteryGot', 'The box springs open...\nIt\'s {STR_VAR_1}!', 'はこが　ひらいた‥\\n{STR_VAR_1}だ！')
    text(m, t + 'NoMoney', 'You\'re short on money, friend.', 'おかねが　たりないよ。')
    text(m, t + 'NoRoom', 'You have no room for it!', 'もう　もてないようじゃ！')
    text(m, t + 'Game', 'Find the flame! One of three\nlanterns stays lit. ¥1,000 a try.\fWant to play?', 'ひを　さがせ！　3つの　ランタンの　ひとつに　ひが　ともってる。　1かい　1000えん！\\pやるかい？')
    text(m, t + 'GamePick', 'Round and round they go...\nWhich one?', 'ぐるぐる　まわして‥\\nどれだ？')
    text(m, t + 'Left', 'LEFT', 'ひだり')
    text(m, t + 'Middle', 'MIDDLE', 'まんなか')
    text(m, t + 'Right', 'RIGHT', 'みぎ')
    text(m, t + 'GameWin', 'There\'s the flame! Sharp eyes!', 'あたり！　いい　めを　してるね！')
    text(m, t + 'GameLose', 'Dark as the sea. Bad luck!', 'はずれ！　ざんねん！')
    text(m, t + 'GameAgain', 'Another round for ¥1,000?', 'もういちど　1000えんで　やるかい？')
    npc(m, 'OBJ_EVENT_GFX_LITTLE_GIRL_FRLG', 9, 13, 'Girl', 'I come here every night!\nDon\'t tell my mom.', 'まいばん　きてるの！　ママには　ないしょよ。', 'MOVEMENT_TYPE_WANDER_AROUND')
    npc(m, 'OBJ_EVENT_GFX_OLD_MAN_1', 19, 13, 'OldMan', 'Everything here fell from the sky\nor off a ship. Ask no questions!', 'ここの　しなは　そらから　おちたか　ふねから　おちたか‥　きくんじゃ　ないぞ！', 'MOVEMENT_TYPE_LOOK_AROUND')


# -------------------------------------------------------------------- build

def build():
    if not any(m.id == sky.HARBOR for m in c.MAPS):
        return
    me = add(g.MapDef('Tidal_ShinyMeadow', MEADOW, SEC_MEADOW, meadow_canvas(), 'MUS_RG_BERRY_PICK', 'MAP_TYPE_ROUTE', border=g.SEA_BORDER))
    meadow(me)
    ga = add(g.MapDef('Tidal_EeveeGarden', GARDEN, SEC_GARDEN, garden_canvas(), 'MUS_RG_BERRY_PICK', 'MAP_TYPE_ROUTE'))
    link(MEADOW, 'right', 4, GARDEN)      # meadow road y17-18 = garden road y13-14
    garden(ga)
    tw = add(g.MapDef('Tidal_BossTower', TOWER, SEC_TOWER, 'LAYOUT_TRAINER_TOWER_LOBBY', 'MUS_RG_TRAINER_TOWER', 'MAP_TYPE_INDOOR',
                      'WEATHER_NONE', True, False, False))
    tower(tw)
    ha = add(g.MapDef('Tidal_SunkenHall', HALL, SEC_SUNKEN, hall_room(), 'MUS_UNDERWATER', 'MAP_TYPE_INDOOR', 'WEATHER_NONE',
                      True, False, True, border=[0x008] * 4))
    va = add(g.MapDef('Tidal_SunkenVault', VAULT, SEC_SUNKEN, vault_room(), 'MUS_UNDERWATER', 'MAP_TYPE_INDOOR', 'WEATHER_NONE',
                      False, False, True, border=[0x008] * 4))
    sunken(ha, va)
    ma = add(g.MapDef('Tidal_NightMarket', MARKET, SEC_MARKET, market_canvas(), 'MUS_RG_GAME_CORNER', 'MAP_TYPE_TOWN', weather='WEATHER_SHADE'))
    market(ma)
    for s in c.MAPSECS:
        if s['id'] in CELLS:
            x, y = CELLS[s['id']]
            s.update(x=x, y=y, width=1, height=1, name_ja=NAME_JA[s['id']])


def write():
    for name, entries in JA.items():
        p = os.path.join(c.ROOT, 'text/ja/data/maps', name, 'scripts.json')
        d = json.load(open(p, encoding='utf-8')) if os.path.exists(p) else {}
        d.update(entries)
        os.makedirs(os.path.dirname(p), exist_ok=True)
        with open(p, 'w', encoding='utf-8') as f:
            f.write(json.dumps(d, ensure_ascii=False, indent=1) + '\n')
