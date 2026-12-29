"""The Long Night (docs/LONG_NIGHT.md): Lullwater, Gloamfen, two roads to the
Moonless Spire and the dream inside it. Comes after veiled.py in build.py, so
every flag, trainer and map before it keeps its number; its maps live in their
own map group because gMapGroup_Seika is nearly full. Engine side: src/qol_night.c.
"""
import common as c
import duskpeak
import silkhollow as silk
import skyrift as sky
import skyrift_story as story
import tidal
import veiled as v
from common import g, add, door, wild, mapsec, trainer, flag
from veiled import text, npc, sign, script, talk, tx, on_transition, cave_door, foe

GROUP = 'gMapGroup_Night'
SEC_TOWN = mapsec('MAPSEC_NIGHT_LULLWATER', 'LULLWATER')
SEC_FEN = mapsec('MAPSEC_NIGHT_GLOAMFEN', 'GLOAMFEN')
SEC_MINE = mapsec('MAPSEC_NIGHT_GROTTO', 'HUSHED GROTTO')
SEC_RIDGE = mapsec('MAPSEC_NIGHT_RIDGE', 'WAKING RIDGE')
SEC_SPIRE = mapsec('MAPSEC_NIGHT_SPIRE', 'MOONLESS SPIRE')
GEO = [(SEC_TOWN, 4, 6, 'town', 'ララバイみなと'), (SEC_FEN, 4, 5, 'route', 'うすやみのぬま'), (SEC_MINE, 3, 4, 'route', 'しずまりのほらあな'),
       (SEC_RIDGE, 5, 4, 'route', 'めざめのおね'), (SEC_SPIRE, 4, 3, 'route', 'つきなしのとう')]

FLY = flag('FLAG_QOL_NIGHT_FLY', 'visited Lullwater (Fly)')
CRESSELIA = flag('FLAG_QOL_NIGHT_CRESSELIA', 'caught Cresselia')
DARKRAI = flag('FLAG_QOL_NIGHT_DARKRAI', 'caught Darkrai')

M = 'MAP_NIGHT_'
TOWN, FEN, MINE, RIDGE = M + 'LULLWATER', M + 'GLOAMFEN', M + 'GROTTO', M + 'RIDGE'
GROUNDS, SPIRE1, SPIRE2, DREAM = M + 'SPIRE_GROUNDS', M + 'SPIRE_1F', M + 'SPIRE_2F', M + 'DREAM'
HOUSE = 'MAP_SEIKA_LULLWATER_HOUSE1'
VERM = 'LAYOUT_VERMILION_CITY'
STAGE = 'VAR_QOL_NIGHT'
# 0 new, 1 MARGO asked for help, 2 five lamps lit, 3 guide chosen, 4 the guide's nightmare is gone,
# 5 moon stones solved, 6 WREN's dream is over
# VAR_QOL_NIGHT_BITS: 0-4 lamps, then
B_JET, B_STAY, B_GIFT, B_FEN1, B_FEN2, B_GROTTO, B_RIDGE, B_SPIRE = 5, 6, 7, 8, 9, 10, 11, 12
BOTH = 99


# ---------------------------------------------------------------- helpers

def bit_set(b):
    return '\tsetvar VAR_0x8004, %d\n\tspecial QoL_NightSet\n' % b


def bit_test(b):
    return '\tsetvar VAR_0x8004, %d\n\tspecialvar VAR_RESULT, QoL_NightTest\n' % b


def stage(lo, hi, flg):
    """On entering: the object with this temp flag is only there from stage lo to hi."""
    return '\tsetvar VAR_0x8004, %d\n\tsetvar VAR_0x8005, %d\n\tsetvar VAR_0x8006, %s\n\tspecial QoL_NightStage\n' % (lo, hi, flg)


def hide(b, flg):
    return '\tsetvar VAR_0x8004, %d\n\tsetvar VAR_0x8005, %s\n\tspecial QoL_NightHide\n' % (b, flg)


def item(m, x, y, it, b, flg):
    """An item ball remembered in a bit instead of a flag; needs hide(b, flg)."""
    n = '%s_EventScript_Item%d' % (m.name, b)
    m.objects.append(g.obj('OBJ_EVENT_GFX_ITEM_BALL', x, y, n, flag=flg))
    m.scripts += ('%s::\n\tfinditem %s\n\tgoto_if_unset %s, Common_EventScript_NopReturn\n%s\tend\n\n' % (n, it, flg, bit_set(b))).replace(
        'Common_EventScript_NopReturn', n + 'Left') + '%sLeft::\n\tend\n\n' % n


def two(m, gfx, x, y, who, asleep, awake, move='MOVEMENT_TYPE_FACE_DOWN'):
    """Somebody who sleeps until the night is over."""
    talk(m, gfx, x, y, who, '\tlock\n\tgoto_if_ge %s, 6, %%N_%sAwake\n\tmsgbox %%N_Text_%s, MSGBOX_DEFAULT\n\trelease\n\tend\n\n'
         '%%N_%sAwake::\n\tfaceplayer\n\tmsgbox %%N_Text_%sAwake, MSGBOX_DEFAULT\n\trelease\n\tend\n' % (STAGE, who, who, who, who), move)
    tx(m, who, *asleep)
    tx(m, who + 'Awake', *awake)


def night(const, name, cls, pic, gender, *mons, items=None):
    trainer(const, name, cls, pic, gender, sky.party(*mons), music='Intense' if items else 'Suspicious', items=items)


def legend(m, who, x, y, caught, local, temp, lv, meet, stays, gone):
    """A catchable legendary; `caught` hides it for good, `temp` until it is time."""
    up = who.upper()
    talk(m, 'OBJ_EVENT_GFX_QOL_' + up, x, y, who, '''
	lock
	faceplayer
	msgbox %%N_Text_%(w)s, MSGBOX_DEFAULT
	playmoncry SPECIES_%(u)s, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_%(u)s, %(lv)d
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, %%N_%(w)sCaught
	msgbox %%N_Text_%(w)sStays, MSGBOX_DEFAULT
	release
	end

%%N_%(w)sCaught::
	setflag %(f)s
	setflag %(t)s
	removeobject %(l)s
	msgbox %%N_Text_%(w)sGone, MSGBOX_DEFAULT
	release
	end
''' % dict(w=who, u=up, lv=lv, f=caught, t=temp, l=local), local_id=local, flag=temp)
    tx(m, who, *meet)
    tx(m, who + 'Stays', *stays)
    tx(m, who + 'Gone', *gone)


# --------------------------------------------------- Veilhaven: how it starts

def start():
    m = story.find(v.TOWN)
    n = 'QoL_Night'
    story.wrap_transition(m, '\tcall_if_lt VAR_QOL_UMBRA, 5, %s_NotYet\n' % n, n + '_Veilhaven_OnTransition')
    m.scripts += '%s_NotYet::\n\tsetflag FLAG_TEMP_2\n\treturn\n\n' % n
    m.objects.append(g.obj('OBJ_EVENT_GFX_SLATE', 17, 31, n + '_EventScript_Slate', flag='FLAG_TEMP_2'))
    m.objects.append(g.obj('OBJ_EVENT_GFX_JET', 15, 31, n + '_EventScript_Jet', flag='FLAG_TEMP_2'))
    m.scripts += '''%(n)s_EventScript_Slate::
	lock
	faceplayer
	goto_if_ge VAR_QOL_NIGHT, 1, %(n)s_SlateAgain
	msgbox %(n)s_Text_Slate, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, %(n)s_SlateNo
	goto %(n)s_Sail

%(n)s_SlateAgain::
	msgbox %(n)s_Text_SlateAgain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, %(n)s_SlateNo
%(n)s_Sail::
	closemessage
	playse SE_SHIP
	fadescreen FADE_TO_BLACK
	delay 60
	warp %(t)s, 20, 32
	waitstate
	release
	end

%(n)s_SlateNo::
	msgbox %(n)s_Text_SlateNo, MSGBOX_DEFAULT
	release
	end

%(n)s_EventScript_Jet::
	lock
	faceplayer
	goto_if_ge VAR_QOL_NIGHT, 6, %(n)s_JetAfter
	msgbox %(n)s_Text_Jet, MSGBOX_DEFAULT
	release
	end

%(n)s_JetAfter::
	msgbox %(n)s_Text_JetAfter, MSGBOX_DEFAULT
	release
	end

''' % dict(n=n, t=TOWN)
    text(m, n + '_Text_Slate',
         'SLATE: Don\'t reach for your BALLS.\nWe\'re done with all that.\fMADAM used to talk to the dark. We\nthought she was lonely. But JET and I\nheard it too. The dark was counting.\f'
         '"...thirty-nine. Forty."\fThere\'s a town across the water that\ncounts along with it, fast asleep.\nWe can\'t fix it alone.\fWill you sail to LULLWATER with us?',
         'スレート「ボールは　しまえ。　もう　わるさは　しない。\\pマダムは　くらやみと　はなしてた。　さびしいんだと　おもってた。　だが　おれたちにも　きこえた。　くらやみは　かぞえてたんだ。\\p'
         '「‥39。　40。」\\pうみの　むこうに　ねむったまま　いっしょに　かぞえる　まちが　ある。　おれたちだけじゃ　むりだ。\\pララバイみなとへ　いっしょに　いくか？')
    text(m, n + '_Text_SlateAgain', 'SLATE: The boat\'s ready. LULLWATER?', 'スレート「ふねは　だせる。　ララバイみなとか？')
    text(m, n + '_Text_SlateNo', 'SLATE: Then sleep on it. While you\nstill wake up afterwards.', 'スレート「なら　ひとばん　ねて　かんがえろ。　めが　さめる　うちにな。')
    text(m, n + '_Text_Jet', 'JET: I gave back the POKéMON. All of\nthem. It took nine days.\fI thought I\'d sleep better.',
         'ジェット「ポケモンは　ぜんぶ　かえしたわ。　9にち　かかった。\\pこれで　よく　ねむれると　おもったのに。')
    text(m, n + '_Text_JetAfter', 'JET: I slept eleven hours. SLATE\nthought I was cursed again!', 'ジェット「11じかんも　ねちゃった。　スレートが　また　のろいかと　おもったって！')


# --------------------------------------------------------------- Lullwater

def town_canvas():
    cv = g.Canvas(40, 38, 'gTileset_VermilionCity', seed=401)
    cv.forest(0, 0, 4, 32)
    cv.forest(36, 0, 4, 32)
    sky.rock(cv, 4, 0, 32, 6)
    cave_door(cv, 20, 5)
    cv.rect(0, 33, 40, 5, 'sea')
    cv.rect(4, 29, 32, 4, 'beach')
    cv.rect(19, 6, 3, 24, 'path')
    cv.rect(9, 18, 23, 2, 'path')
    cv.rect(10, 25, 19, 2, 'path')
    cv.stamp(VERM, 27, 21, 4, 4, 9, 21)
    cv.stamp(VERM, 27, 21, 4, 4, 26, 21)
    cv.pond(8, 8, 7, 4)
    for x, y, w, h in ((24, 8, 8, 2), (24, 11, 8, 1), (16, 8, 2, 4), (14, 22, 4, 2), (22, 22, 3, 2), (5, 14, 3, 3)):
        cv.rect(x, y, w, h, 'flowers')
    for x, y in ((4, 6), (33, 7), (6, 22), (32, 22), (33, 14), (4, 26), (16, 13), (23, 13)):
        cv.tree(x, y)
    for x, y in ((18, 8), (22, 17), (24, 24)):
        cv.put(x, y, g.SIGN)
    g.pier(cv, 19, 31, 3, 5)
    return cv


def town(m):
    door(m, 20, 5, FEN, 0)
    w_pc = c.build_at(m.layout, m, c.PC, 9, 13, 'MAP_SEIKA_LULLWATER_POKEMON_CENTER_1F', 1)
    w_mart = c.build_at(m.layout, m, c.MART, 27, 14, 'MAP_SEIKA_LULLWATER_MART', 1)
    doors = [d for d in v.vil_doors(m.layout) if d[1] > 20]
    assert len(doors) == 2, doors
    w_house = door(m, doors[1][0], doors[1][1], HOUSE, 1)
    c.pokecenter('Lullwater', SEC_TOWN, m, w_pc, 'HEAL_LOCATION_NIGHT_LULLWATER')
    c.mart('Lullwater', SEC_TOWN, m, w_mart,
           ['ITEM_ULTRA_BALL', 'ITEM_DUSK_BALL', 'ITEM_TIMER_BALL', 'ITEM_FULL_RESTORE', 'ITEM_MAX_POTION', 'ITEM_MAX_REVIVE',
            'ITEM_FULL_HEAL', 'ITEM_AWAKENING', 'ITEM_MAX_ELIXIR', 'ITEM_MAX_REPEL', 'ITEM_LURE'])
    house(w_house, m)
    on_transition(m, '\tsetflag %s\n' % FLY + stage(0, 0, 'FLAG_TEMP_1') + '\tcall_if_ge %s, 6, %%N_Dawn\n' % STAGE)
    m.scripts += '%s_Dawn::\n\tsetweather WEATHER_SUNNY\n\treturn\n\n' % m.name
    sign(m, 24, 24, 'SignHouse', 'MARGO, lamplighter', 'てんとうし　マーゴの　いえ')
    sign(m, 22, 17, 'SignTown', 'LULLWATER\nThe harbor that never sleeps\fSomeone has crossed out "never".', 'ララバイみなと\\nねむらない　みなとまち\\p「ない」の　じが　けされている。')
    sign(m, 18, 8, 'SignFen', 'NORTH: GLOAMFEN\nFollow the lamps.', 'きた:　うすやみのぬま\\nランプを　たどること。')
    sign(m, doors[0][0], doors[0][1], 'Locked', 'Snoring comes through the door, in\nperfect time with the waves.', 'ドアの　むこうから　いびきが　きこえる。　なみの　おとと　ぴったり　おなじだ。')
    # MARGO stands before the tunnel until she has told you everything
    talk(m, 'OBJ_EVENT_GFX_OLD_WOMAN_FRLG', 20, 6, 'Margo', '''
	lock
	faceplayer
	msgbox %N_Text_Margo, MSGBOX_DEFAULT
	closemessage
	setvar VAR_QOL_NIGHT, 1
	fadescreenswapbuffers FADE_TO_BLACK
	setflag FLAG_TEMP_1
	removeobject LOCALID_NIGHT_MARGO
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end
''', local_id='LOCALID_NIGHT_MARGO', flag='FLAG_TEMP_1')
    tx(m, 'Margo',
       'You\'re awake! Oh, thank goodness.\fI\'m MARGO. I light the lamps in the\nfen. Three weeks ago, every one of\nthem fell asleep, and the town after.\f'
       'I know that voice they mumble with.\fI had a friend once. LILAC. The snow\ntook her when we were nine. Her big\nbrother WREN rowed here to beg the\nmoon to give her back.\f'
       'He climbed the SPIRE, lay down, and\nnever woke. That was sixty years\nago. And now he\'s counting out loud.\fLight my five lamps, and the way to\nthe SPIRE will open. Please.',
       'おきてる　ひとが　いた！　ああ　よかった。\\pわたしは　マーゴ。　ぬまの　ランプの　てんとうしだよ。　3しゅうかんまえ　ランプが　みんな　ねむって　それから　まちも　ねむったの。\\p'
       'みんなの　ねごとの　こえ‥　しってる　こえなのよ。\\pむかし　ライラという　ともだちが　いた。　9さいの　とき　ゆきに　つれていかれた。　おにいさんの　レンは　つきに　おねがいしに　ここまで　ふねを　こいできた。\\p'
       'とうに　のぼって　よこに　なって　それきり　おきなかった。　60ねんまえの　ことよ。　その　こが　いま　こえに　だして　かぞえてる。\\p'
       '5つの　ランプを　ともせば　とうへの　みちが　ひらく。　おねがい。')
    two(m, 'OBJ_EVENT_GFX_FISHER', 12, 30, 'Fisher',
        ('He\'s asleep on his feet, line still in\nthe water.\f"...forty-one... forty-two..."', 'たったまま　ねむっている。　つりいとは　うみの　なか。\\p「‥41‥　42‥」'),
        ('I dreamed I was counting! I got to\nninety-nine and caught a MAGIKARP.', 'かぞえる　ゆめを　みたよ！　99まで　いったら　コイキングが　つれた。'))
    two(m, 'OBJ_EVENT_GFX_LITTLE_GIRL_FRLG', 25, 27, 'Girl',
        ('She\'s curled around a doll.\f"...forty-three... no peeking..."', 'にんぎょうを　だいて　ねむっている。\\p「‥43‥　みちゃ　だめ‥」'),
        ('Wanna play hide and seek? You\'re it!\nBut only count to TEN, okay?', 'かくれんぼ　しよ！　あなたが　おに！　でも　10までしか　かぞえちゃ　だめだよ？'))
    two(m, 'OBJ_EVENT_GFX_GENTLEMAN_FRLG', 14, 20, 'Gent',
        ('He dozes against his cane.\f"...forty-four... it\'s so cold..."', 'つえに　もたれて　ねむっている。\\p「‥44‥　さむい‥」'),
        ('Three weeks of sleep and I\'m still\ntired. Typical.', '3しゅうかんも　ねたのに　まだ　ねむい。　いつもの　ことだ。'))
    two(m, 'OBJ_EVENT_GFX_UMBRA_M', 30, 19, 'Grunt',
        ('Somebody in a violet coat, snoring.\f"...forty-five... it\'s velvet..."', 'むらさきの　コートの　ひとが　いびきを　かいている。\\p「‥45‥　ベルベットだぞ‥」'),
        ('I quit UMBRA. I kept the coat. It has\nreally good pockets.', 'アンブラだんは　やめた。　コートは　もらった。　ポケットが　べんりなんだ。'))
    # the way home
    m.objects.append(g.obj('OBJ_EVENT_GFX_SS_TIDAL', 20, 37, '0x0', move='MOVEMENT_TYPE_FACE_RIGHT', elevation=1))
    talk(m, 'OBJ_EVENT_GFX_SLATE', 20, 34, 'Slate', '''
	lock
	faceplayer
	goto_if_ge VAR_QOL_NIGHT, 6, %N_SlateAfter
	msgbox %N_Text_Slate, MSGBOX_YESNO
	goto %N_SlateChoice

%N_SlateAfter::
	msgbox %N_Text_SlateAfter, MSGBOX_YESNO
%N_SlateChoice::
	goto_if_eq VAR_RESULT, NO, %N_SlateStay
	closemessage
	playse SE_SHIP
	fadescreen FADE_TO_BLACK
	delay 60
	warp MAP_VEILED_VEILHAVEN, 18, 31
	waitstate
	release
	end

%N_SlateStay::
	closemessage
	release
	end
''', 'MOVEMENT_TYPE_FACE_UP')
    tx(m, 'Slate', 'SLATE: JET went ahead to look at the\nfen. I\'m minding the boat.\fBack to VEILHAVEN?', 'スレート「ジェットは　さきに　ぬまを　みに　いった。　おれは　ふねの　ばんだ。\\pベールみなとへ　もどるか？')
    tx(m, 'SlateAfter', 'SLATE: They wave at me here. Every\nmorning. I don\'t know what to do with\nmy face.\fBack to VEILHAVEN?',
       'スレート「ここの　れんちゅうは　まいあさ　てを　ふってくる。　どんな　かおを　すれば　いいんだ。\\pベールみなとへ　もどるか？')
    wild(TOWN, 'gNight_Lullwater',
         water=[('JELLICENT', 60, 64), ('LANTURN', 60, 64), ('DEWGONG', 60, 64), ('SLOWBRO', 62, 66), ('MILOTIC', 64, 68)],
         fishing=[('MAGIKARP', 40, 45), ('CHINCHOU', 40, 45), ('FRILLISH', 45, 50), ('CHINCHOU', 45, 50), ('FINNEON', 45, 50),
                  ('LANTURN', 55, 60), ('LUMINEON', 55, 60), ('JELLICENT', 55, 60), ('MILOTIC', 60, 64), ('EELEKTROSS', 60, 64)])


def house(w_house, t):
    m = c.house('Lullwater', 1, SEC_TOWN, t, w_house, 'MUS_RG_SLOW_PALLET', [])
    n = m.name
    on_transition(m, stage(1, BOTH, 'FLAG_TEMP_1') + stage(6, BOTH, 'FLAG_TEMP_2') + hide(B_STAY, 'FLAG_TEMP_2'))
    talk(m, 'OBJ_EVENT_GFX_OLD_WOMAN_FRLG', 4, 4, 'Margo', '''
	lock
	faceplayer
	goto_if_ge VAR_QOL_NIGHT, 6, %%N_Over
	goto_if_ge VAR_QOL_NIGHT, 3, %%N_Climb
	goto_if_ge VAR_QOL_NIGHT, 2, %%N_Lit
	msgbox %%N_Text_Lamps, MSGBOX_DEFAULT
	release
	end

%%N_Lit::
	msgbox %%N_Text_Lit, MSGBOX_DEFAULT
	release
	end

%%N_Climb::
	msgbox %%N_Text_Climb, MSGBOX_DEFAULT
	release
	end

%%N_Over::
%(stay)s	goto_if_eq VAR_RESULT, TRUE, %%N_Stay
	msgbox %%N_Text_Woke, MSGBOX_DEFAULT
	release
	end

%%N_Stay::
%(gift)s	goto_if_eq VAR_RESULT, TRUE, %%N_StayDone
	msgbox %%N_Text_Stay, MSGBOX_DEFAULT
	givemon SPECIES_FROSLASS, 60, ITEM_NEVER_MELT_ICE, shinyMode=SHINY_MODE_ALWAYS
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, %%N_NoRoom
%(set)s	playfanfare MUS_RG_OBTAIN_KEY_ITEM
	message %%N_Text_GotFroslass
	waitmessage
	waitfanfare
	waitbuttonpress
%%N_StayDone::
	msgbox %%N_Text_StayDone, MSGBOX_DEFAULT
	release
	end

%%N_NoRoom::
	msgbox %%N_Text_NoRoom, MSGBOX_DEFAULT
	release
	end
''' % dict(stay=bit_test(B_STAY), gift=bit_test(B_GIFT), set=bit_set(B_GIFT)), flag='FLAG_TEMP_1')
    tx(m, 'Lamps', 'MARGO: My lamps are LITWICK, dear.\nFive of them, on their posts in the\nfen. A gentle nudge will do.\f'
       'The fen is black until they glow. And\nmind the sleepwalkers. They battle\nin their sleep!',
       'マーゴ「うちの　ランプは　ヒトモシなの。　ぬまに　5ひき。　やさしく　つついて　あげて。\\pひかるまで　ぬまは　まっくらよ。　ねむりながら　たたかう　ひとたちに　きを　つけて！')
    tx(m, 'Lit', 'MARGO: I can see the glow from my\nwindow. All five! Two roads leave the\nfen to the north now.',
       'マーゴ「まどから　ひかりが　みえるわ。　5つ　ぜんぶ！　ぬまの　きたから　みちが　ふたつ　のびてるの。')
    tx(m, 'Climb', 'MARGO: WREN painted, you know. He did\nthe family portrait in the manor. He\nleft himself out of it.\f'
       '"Somebody has to hold the brush,"\nhe said.',
       'マーゴ「レンは　えを　かくのが　すきでね。　やしきの　かぞくの　えも　あのこが　かいたの。　じぶんは　いれないで。\\p「だれかが　ふでを　もたなきゃ」って。')
    tx(m, 'Woke', 'MARGO: He\'s seventy-two and he still\ncan\'t draw hands.\fI\'ve set out a third cup every night\nfor sixty years. Tonight I had to buy\nmore cups.',
       'マーゴ「72さいに　なっても　てを　かくのが　へたなのよ。\\p60ねんかん　まいばん　ひとつ　よぶんに　カップを　だしてた。　こんやは　カップが　たりなくて　かいに　いったわ。')
    tx(m, 'Stay', 'MARGO: He found her, then. Good. That\nboy always did finish what he\nstarted.\f'
       'There were footprints outside this\nmorning. Two children\'s, in snow. It\nhasn\'t snowed here in years.\fThis one was standing in them. I think\nshe\'s meant for you.',
       'マーゴ「みつけたのね。　よかった。　さいごまで　やりとげる　こだったもの。\\pけさ　そとに　ゆきの　あしあとが　あったの。　こども　ふたりぶん。　ここには　なんねんも　ふってないのに。\\p'
       'この　こが　そこに　たっていた。　きっと　あなたにね。')
    tx(m, 'GotFroslass', '{PLAYER} received FROSLASS!', '{PLAYER}は　ユキメノコを　もらった！')
    tx(m, 'StayDone', 'MARGO: I still leave the lamps on. Not\nfor them. So the next lost child can\nsee.', 'マーゴ「ランプは　まだ　ともしてるの。　つぎの　まいごが　こまらない　ようにね。')
    tx(m, 'NoRoom', 'MARGO: You\'ve no room for her. She\'ll\nwait. She\'s patient.', 'マーゴ「もう　もてないのね。　まってるわ。　きの　ながい　こよ。')
    talk(m, 'OBJ_EVENT_GFX_OLD_MAN_1', 7, 4, 'Wren', '''
	lock
	faceplayer
%s	goto_if_eq VAR_RESULT, TRUE, %%N_WrenDone
	msgbox %%N_Text_Wren, MSGBOX_DEFAULT
	givemon SPECIES_SMEARGLE, 60, ITEM_SILK_SCARF, shinyMode=SHINY_MODE_ALWAYS
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, %%N_WrenNoRoom
%s	playfanfare MUS_RG_OBTAIN_KEY_ITEM
	message %%N_Text_GotSmeargle
	waitmessage
	waitfanfare
	waitbuttonpress
%%N_WrenDone::
	msgbox %%N_Text_WrenDone, MSGBOX_DEFAULT
	release
	end

%%N_WrenNoRoom::
	msgbox %%N_Text_WrenNoRoom, MSGBOX_DEFAULT
	release
	end
''' % (bit_test(B_GIFT), bit_set(B_GIFT)), flag='FLAG_TEMP_2')
    tx(m, 'Wren', 'WREN: I keep looking at my hands. They\ngot old without telling me.\fMARGO kept my paints. Sixty years!\nThey should\'ve dried out, but\nsomebody\'s been licking them wet.\f'
       'This fellow. He says he\'s going with\nyou. I don\'t argue with artists.',
       'レン「じぶんの　てばかり　みてしまう。　しらないうちに　としを　とってた。\\pマーゴが　えのぐを　60ねんも　とっといて　くれたんだ。　ふつうは　かわくのに　だれかが　なめて　ぬらしてた。\\p'
       'こいつだよ。　きみと　いくってさ。　げいじゅつかには　さからえない。')
    tx(m, 'GotSmeargle', '{PLAYER} received SMEARGLE!', '{PLAYER}は　ドーブルを　もらった！')
    tx(m, 'WrenDone', 'WREN: I put myself in the portrait at\nthe manor. In the corner, holding the\nbrush.\fShe\'d have complained if I didn\'t.',
       'レン「やしきの　えに　じぶんも　かきたした。　すみっこで　ふでを　もってる。\\pそうしないと　ライラに　おこられるからね。')
    tx(m, 'WrenNoRoom', 'WREN: You\'re all full up. He\'ll wait. I\ntaught him how.', 'レン「もう　いっぱいだね。　まってるよ。　まつのは　とくいなんだ。')


# ---------------------------------------------------------------- Gloamfen

LAMPS = [(17, 40), (10, 29), (29, 29), (13, 15), (26, 14)]


def fen_canvas():
    cv = g.Canvas(40, 46, 'gTileset_VermilionCity', seed=411)
    cv.forest(0, 0, 4, 46)
    cv.forest(36, 0, 4, 46)
    cv.forest(4, 42, 32, 4)
    sky.rock(cv, 4, 0, 32, 6)
    cave_door(cv, 11, 5)
    cave_door(cv, 28, 5)
    sky.rock(cv, 16, 34, 9, 4)
    cave_door(cv, 20, 37)                      # back to Lullwater
    cv.rect(11, 38, 18, 2, 'path')
    cv.rect(11, 6, 2, 32, 'path')
    cv.rect(27, 6, 2, 32, 'path')
    cv.rect(13, 22, 14, 2, 'path')
    cv.pond(15, 26, 10, 6)
    cv.pond(16, 8, 8, 5)
    cv.pond(31, 20, 4, 5)
    for x, y, w, h in ((5, 24, 5, 4), (5, 31, 5, 8), (30, 31, 5, 8), (14, 14, 11, 1), (5, 8, 5, 6), (30, 8, 5, 8), (14, 24, 12, 1)):
        cv.rect(x, y, w, h, 'tall')
    cv.rect(17, 16, 7, 5, 'plain')             # an old ring of stones
    sky.boulders(cv, ((17, 17), (18, 16), (20, 15), (22, 16), (23, 17), (17, 20), (23, 20)))
    for x, y in ((5, 16), (7, 19), (5, 21), (33, 27), (30, 17), (14, 19), (25, 19), (8, 6)):
        cv.tree(x, y)
    cv.put(18, 39, g.WOOD_SIGN)
    return cv


FEN_MONS = [('HAUNTER', 64, 66), ('MISDREAVUS', 64, 66), ('PHANTUMP', 64, 66), ('LAMPENT', 64, 66), ('HYPNO', 65, 67), ('NOCTOWL', 65, 67),
            ('SHIINOTIC', 65, 67), ('MUNNA', 64, 66), ('MUSHARNA', 66, 68), ('GOURGEIST', 66, 68), ('MISMAGIUS', 67, 69), ('KOMALA', 66, 68)]


def fen(m):
    n = m.name
    door(m, 20, 37, TOWN, 0)
    door(m, 11, 5, MINE, 0)
    door(m, 28, 5, RIDGE, 0)
    on_transition(m, '\tspecial QoL_NightFenDark\n' + stage(1, 2, 'FLAG_TEMP_1') + hide(B_FEN1, 'FLAG_TEMP_2') + hide(B_FEN2, 'FLAG_TEMP_3')
                  + '\tsetflag FLAG_TEMP_4\n\tsetflag FLAG_TEMP_5\n\tcall_if_ge %s, 6, %%N_Rest\n' % STAGE)
    # after the end: whichever of the two is not at the spire waits in the ring
    m.scripts += '''%(n)s_Rest::
%(stay)s	goto_if_eq VAR_RESULT, TRUE, %(n)s_RestStay
	goto_if_unset %(cr)s, Common_EventScript_NopReturn
	goto_if_set %(da)s, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_4
	return

%(n)s_RestStay::
	goto_if_unset %(da)s, Common_EventScript_NopReturn
	goto_if_set %(cr)s, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_5
	return

''' % dict(n=n, stay=bit_test(B_STAY), cr=CRESSELIA, da=DARKRAI)
    sign(m, 18, 39, 'Sign', 'GLOAMFEN\nFive lamps, five friends. Be kind to\nthem. - MARGO', 'うすやみのぬま\\n5つの　ランプは　5ひきの　ともだち。　やさしくね。　マーゴ')
    for i, (x, y) in enumerate(LAMPS):
        m.objects.append(g.obj('OBJ_EVENT_GFX_QOL_LITWICK', x, y, '%s_EventScript_Lamp%d' % (n, i)))
        script(m, 'Lamp%d' % i, '\tlock\n%s\tgoto_if_eq VAR_RESULT, TRUE, %%N_LampLit\n\tsetvar VAR_TEMP_5, %d\n\tgoto %%N_LightLamp\n' % (bit_test(i), i))
    m.scripts += '''%(n)s_LampLit::
	faceplayer
	playmoncry SPECIES_LITWICK, CRY_MODE_NORMAL
	msgbox %(n)s_Text_LampLit, MSGBOX_DEFAULT
	release
	end

%(n)s_LightLamp::
	msgbox %(n)s_Text_Lamp, MSGBOX_DEFAULT
	faceplayer
	playmoncry SPECIES_LITWICK, CRY_MODE_NORMAL
	waitmoncry
	closemessage
	copyvar VAR_0x8004, VAR_TEMP_5
	special QoL_NightSet
	playse SE_M_FLAME_WHEEL
	special QoL_NightFenBrighten
	waitstate
	specialvar VAR_RESULT, QoL_NightLampsLeft
	goto_if_eq VAR_RESULT, 0, %(n)s_AllLit
	buffernumberstring STR_VAR_1, VAR_RESULT
	msgbox %(n)s_Text_LampsLeft, MSGBOX_DEFAULT
	release
	end

%(n)s_AllLit::
	call_if_lt VAR_QOL_NIGHT, 2, %(n)s_SetLit
	playfanfare MUS_RG_OBTAIN_KEY_ITEM
	waitfanfare
	msgbox %(n)s_Text_AllLit, MSGBOX_DEFAULT
	release
	end

%(n)s_SetLit::
	setvar VAR_QOL_NIGHT, 2
	return

''' % dict(n=n)
    tx(m, 'Lamp', 'A LITWICK slumps on its post, its\nflame gone out.\fYou nudge it gently...', 'ひの　きえた　ヒトモシが　くいの　うえで　ねむっている。\\pそっと　つついてみた‥')
    tx(m, 'LampLit', 'The LITWICK bobs happily.', 'ヒトモシは　うれしそうに　ゆれている。')
    tx(m, 'LampsLeft', 'The flame popped back up! The fen is\na little brighter.\fLamps still asleep: {STR_VAR_1}', 'ほのおが　もどった！　ぬまが　すこし　あかるく　なった。\\pねむっている　ランプ:　{STR_VAR_1}')
    tx(m, 'AllLit', 'All five LITWICK blaze up together!\nThe whole fen glows blue.\fTo the north, two figures wave from\ntwo cave mouths.', '5ひきの　ヒトモシが　いっせいに　もえあがった！　ぬまが　あおく　かがやく。\\pきたの　ふたつの　ほらあなの　まえで　だれかが　てを　ふっている。')
    # two guides, two roads
    for who, other, x, gfx, lid, setb in (('Slate', 'Jet', 11, 'SLATE', 'SLATE', ''), ('Jet', 'Slate', 28, 'JET', 'JET', bit_set(B_JET))):
        talk(m, 'OBJ_EVENT_GFX_' + gfx, x, 6, who, '''
	lock
	faceplayer
	goto_if_lt VAR_QOL_NIGHT, 2, %%N_%(w)sDark
	msgbox %%N_Text_%(w)sAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, %%N_%(w)sNo
	setvar VAR_QOL_NIGHT, 3
%(s)s	msgbox %%N_Text_%(w)sYes, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	setflag FLAG_TEMP_1
	removeobject LOCALID_NIGHT_FEN_SLATE
	removeobject LOCALID_NIGHT_FEN_JET
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

%%N_%(w)sDark::
	msgbox %%N_Text_%(w)sDark, MSGBOX_DEFAULT
	release
	end

%%N_%(w)sNo::
	msgbox %%N_Text_%(w)sNo, MSGBOX_DEFAULT
	release
	end
''' % dict(w=who, s=setb), local_id='LOCALID_NIGHT_FEN_' + lid, flag='FLAG_TEMP_1')
    tx(m, 'SlateDark', 'SLATE: I took another boat. Couldn\'t\nsit still.\fNo farther without light. Even I have\nlimits.', 'スレート「べつの　ふねで　きた。　じっと　して　いられなくてな。\\pあかりが　なきゃ　すすめない。　おれにも　げんかいは　ある。')
    tx(m, 'JetDark', 'JET: I can\'t see my own boots. Get\nthose lamps lit, will you?', 'ジェット「じぶんの　くつも　みえないわ。　ランプを　おねがい！')
    tx(m, 'SlateAsk', 'SLATE: This is the HUSHED GROTTO. It\nruns under the ridge to the SPIRE. It\'s\nquiet in there. Too quiet for me.\f'
       'JET\'s taking the high road. One of us\nshould go with you.\fWalk with me?',
       'スレート「しずまりのほらあな。　おねの　したを　とうまで　つづいてる。　しずかすぎて　すきじゃない。\\pジェットは　うえの　みちを　いく。　どっちかが　おまえに　つく。\\pおれと　いくか？')
    tx(m, 'JetAsk', 'JET: The WAKING RIDGE! All wind and\nsky. If you stop walking, you fall\nasleep. So don\'t stop.\fSLATE\'s going underground, naturally.\fCome with me?',
       'ジェット「めざめのおね！　かぜと　そらしか　ないわ。　とまったら　ねむっちゃう。　だから　とまらない。\\pスレートは　もちろん　ちかへ　いくって。\\pわたしと　くる？')
    tx(m, 'SlateYes', 'SLATE: Good. Stay close. If I start\ncounting, hit me.', 'スレート「よし。　はなれるな。　おれが　かぞえだしたら　なぐれ。')
    tx(m, 'JetYes', 'JET: Ha! I knew you had taste. Race\nyou to the top!', 'ジェット「さすが　わかってる！　てっぺんまで　きょうそうよ！')
    tx(m, 'SlateNo', 'SLATE: Talk to JET, then. I won\'t be\noffended. I\'ll be relieved.', 'スレート「なら　ジェットに　きけ。　おこりは　しない。　ほっとするだけだ。')
    tx(m, 'JetNo', 'JET: Underground? With HIM? Suit\nyourself.', 'ジェット「ちかに　いくの？　あいつと？　おすきに。')
    # sleepwalkers
    night('TRAINER_NIGHT_FEN_HOB', 'HOB', 'Hiker Frlg', 'Hiker Frlg', 'Male', ('Snorlax @ Leftovers', 72, ['Body Slam', 'Crunch', 'Rest', 'Sleep Talk']),
          ('Slaking', 72, ['Giga Impact', 'Earthquake', 'Shadow Claw', 'Bulk Up']))
    night('TRAINER_NIGHT_FEN_DELL', 'DELL', 'Lass Frlg', 'Lass Frlg', 'Female', ('Jumpluff', 72, ['Sleep Powder', 'Giga Drain', 'Leech Seed', 'Acrobatics']),
          ('Musharna', 72, ['Psychic', 'Moonblast', 'Hypnosis', 'Calm Mind']), ('Altaria', 73, ['Dragon Pulse', 'Moonblast', 'Roost', 'Sing']))
    night('TRAINER_NIGHT_FEN_NOD', 'NOD', 'Fisherman Frlg', 'Fisherman Frlg', 'Male', ('Slowking', 73, ['Scald', 'Psychic', 'Slack Off', 'Yawn']),
          ('Quagsire', 73, ['Earthquake', 'Liquidation', 'Yawn', 'Recover']), ('Whiscash', 73, ['Earthquake', 'Liquidation', 'Stone Edge', 'Spark']))
    foe(m, 'OBJ_EVENT_GFX_HIKER_FRLG', 12, 34, 'Hob', 'MOVEMENT_TYPE_FACE_DOWN', 4, 'TRAINER_NIGHT_FEN_HOB',
        ('...fifty-eight... fifty-nine...', '‥58‥　59‥'), ('...sixty... huh? Where\'s my bed?', '‥60‥　ん？　おれの　ベッドは？'),
        ('I was looking for someone. Someone\nsmall. I don\'t even have a sister!', 'だれかを　さがしてた。　ちいさい　こを。　いもうとなんて　いないのに！'))
    foe(m, 'OBJ_EVENT_GFX_LASS_FRLG', 27, 26, 'Dell', 'MOVEMENT_TYPE_FACE_DOWN', 4, 'TRAINER_NIGHT_FEN_DELL',
        ('...sixty-three... found you...', '‥63‥　みつけた‥'), ('...oh. You\'re not her.', '‥あ。　あのこじゃ　ない。'),
        ('In the dream it was snowing, and I\nwasn\'t allowed to open my eyes.', 'ゆめの　なかで　ゆきが　ふってた。　めを　あけちゃ　いけなかったの。'))
    foe(m, 'OBJ_EVENT_GFX_FISHER', 19, 23, 'Nod', 'MOVEMENT_TYPE_FACE_LEFT', 5, 'TRAINER_NIGHT_FEN_NOD',
        ('...seventy... zzz... seventy-one...', '‥70‥　グー‥　71‥'), ('...a bite! Oh. I\'m awake.', '‥つれた！　あ　おきちゃった。'),
        ('The count\'s getting faster. What\nhappens at a hundred?', 'かぞえるのが　はやく　なってる。　100に　なったら　どうなるんだ？'))
    item(m, 7, 34, 'ITEM_RED_CARD', B_FEN1, 'FLAG_TEMP_2')
    item(m, 33, 12, 'ITEM_DUSK_STONE', B_FEN2, 'FLAG_TEMP_3')
    legend(m, 'Darkrai', 20, 18, DARKRAI, 'LOCALID_NIGHT_FEN_DARKRAI', 'FLAG_TEMP_4', 75,
           ('A shadow stands in the ring of stones,\nlooking up at the SPIRE.\fIt has nobody left to guard. It turns\nto you and waits.', 'いしの　わの　なかに　かげが　たって　とうを　みあげている。\\pもう　まもる　ものは　いない。　こちらを　むいて　まっている。'),
           ('It sank back into its own shadow.', 'かげの　なかへ　もどっていった。'), ('The ring of stones feels like an\nordinary place now.', 'いしの　わは　ただの　ばしょに　もどった。'))
    legend(m, 'Cresselia', 20, 18, CRESSELIA, 'LOCALID_NIGHT_FEN_CRESSELIA', 'FLAG_TEMP_5', 75,
           ('Moonlight has pooled in the ring of\nstones. Something is resting in it.\fIt lifts its head and looks you over.', 'つきの　ひかりが　いしの　わに　たまっている。　なにかが　やすんでいる。\\pあたまを　あげて　こちらを　みた。'),
           ('It drifted up, circled once, and settled\nback into the light.', 'ふわりと　うかび　ひとまわりして　ひかりの　なかへ　もどった。'), ('The moonlight stays. It\'s only light.', 'ひかりだけが　のこった。'))
    wild(FEN, 'gNight_Gloamfen', rate=14, land=FEN_MONS)


# ---------------------------------------------------- the low road: the grotto

CAVE_W, CAVE_H = 19, 32


def grotto_room():
    r = v.ice_frame(CAVE_W, CAVE_H, 9)
    B = silk.ice_block
    # rows of rock with one gap each: a slow zigzag up to the ladder
    for y, gap in ((25, (3, 4)), (20, (14, 15)), (15, (3, 4)), (10, (14, 15)), (6, (8, 9, 10))):
        for x in range(2, CAVE_W - 2):
            if x not in gap:
                r.set(x, y, B('ice_rock'))
    top, bottom = v.ladder()
    r.set(9, 3, bottom)
    r.set(9, 2, top)
    for x, y in ((5, 28), (14, 27), (9, 23), (7, 17), (12, 18), (10, 12), (5, 13), (3, 8), (15, 8)):
        r.set(x, y, B('rock'))
    return r


GROTTO_MONS = [('GOLBAT', 64, 66), ('SABLEYE', 64, 66), ('DUSCLOPS', 65, 67), ('CARBINK', 64, 66), ('MAWILE', 65, 67), ('GRANBULL', 65, 67),
               ('BOLDORE', 64, 66), ('CHIMECHO', 65, 67), ('AXEW', 60, 64), ('NOIVERN', 67, 69), ('GLIMMET', 64, 66), ('AEGISLASH_SHIELD', 67, 69)]


def nightmare(m, who, gfx, x, y, gx, gy, const, look, defeat, after, gift, mons, bit):
    """At the end of the road your guide meets a copy of themselves."""
    up = who.upper()
    trainer(const, 'NIGHTMARE', 'Umbra Admin', 'Qol ' + who, 'Male' if who == 'Slate' else 'Female', sky.party(*mons), music='Intense', items='Full Restore / Full Restore')
    own = 'FALSE' if bit is None else 'TRUE'
    on_transition(m, hide_all(m, ('FLAG_TEMP_1',), 3, 3) + '%s\tcall_if_ne VAR_RESULT, %s, %%N_OtherRoad\n' % (bit_test(B_JET), own) + hide(B_GROTTO if who == 'Slate' else B_RIDGE, 'FLAG_TEMP_2'))
    m.scripts += '%s_OtherRoad::\n\tsetflag FLAG_TEMP_1\n\treturn\n\n' % m.name
    for obj, ox, oy, face in ((who, gx, gy, 'MOVEMENT_TYPE_FACE_UP'), ('Nightmare', x, y, 'MOVEMENT_TYPE_FACE_DOWN')):
        m.objects.append(g.obj('OBJ_EVENT_GFX_' + gfx, ox, oy, '%s_EventScript_Nightmare' % m.name, move=face, flag='FLAG_TEMP_1',
                               local_id='LOCALID_NIGHT_%s_%s' % ('GUIDE' if obj == who else 'MARE', up)))
    script(m, 'Nightmare', '''
	lock
	playbgm MUS_RG_ENCOUNTER_ROCKET, FALSE
	msgbox %%N_Text_Look, MSGBOX_DEFAULT
	trainerbattle_no_intro %(c)s, %%N_Text_Defeat
	closemessage
	setvar VAR_QOL_NIGHT, 4
	playse SE_WARP_IN
	removeobject LOCALID_NIGHT_MARE_%(u)s
	fadedefaultbgm
	msgbox %%N_Text_After, MSGBOX_DEFAULT
	giveitem %(g)s
	special HealPlayerParty
	msgbox %%N_Text_Heal, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	setflag FLAG_TEMP_1
	removeobject LOCALID_NIGHT_GUIDE_%(u)s
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end
''' % dict(c=const, u=up, g=gift))
    tx(m, 'Look', *look)
    tx(m, 'Defeat', *defeat)
    tx(m, 'After', *after)


def hide_all(m, flags, lo, hi):
    return ''.join(stage(lo, hi, f) for f in flags)


def grotto(m):
    for x in (8, 9, 10):
        door(m, x, CAVE_H - 2, FEN, 1)
    door(m, 9, 3, GROUNDS, 0)
    m.warps[0], m.warps[1] = m.warps[1], m.warps[0]    # warp 0: the middle of the mat
    nightmare(m, 'Slate', 'SLATE', 9, 4, 9, 7, 'TRAINER_NIGHT_SLATE',
              ('SLATE: ...That\'s me. That\'s my coat.\f"Shadows don\'t sleep," it says, in my\nvoice. "Shadows don\'t say sorry,\neither."\fSLATE: I can\'t lift my arm. Do it for me!',
               'スレート「‥おれだ。　おれの　コートだ。\\p「かげは　ねむらない」と　おれの　こえで　いう。　「かげは　あやまりも　しない。」\\pスレート「うでが　あがらない。　かわりに　やってくれ！'),
              ('Eighty-four... eighty-five...', '84‥　85‥'),
              ('SLATE: I don\'t sleep because I hear\nthe cages. Every night. I never told\nanybody that.\fI\'ve said it now. It got smaller.\fHere. I was saving this for a day I\ndeserved it. You take it.',
               'スレート「ねむらないのは　おりの　おとが　きこえるからだ。　まいばん。　だれにも　いったことは　ない。\\pいま　いった。　すこし　ちいさく　なった。\\pこれを。　いつか　じぶんに　ふさわしい　ひが　きたらと　とっておいた。　おまえが　つかえ。'),
              'ITEM_ABILITY_PATCH',
              [('Dusknoir @ Leftovers', 77, ['Poltergeist', 'Earthquake', 'Ice Punch', 'Pain Split']), ('Grimmsnarl', 77, ['Spirit Break', 'Darkest Lariat', 'Bulk Up', 'Drain Punch']),
               ('Chandelure', 77, ['Shadow Ball', 'Fire Blast', 'Energy Ball', 'Calm Mind']), ('Hypno', 78, ['Hypnosis', 'Dream Eater', 'Psychic', 'Nasty Plot']),
               ('Zoroark @ Life Orb', 78, ['Night Daze', 'Flamethrower', 'Nasty Plot', 'Sludge Bomb'])], None)
    tx(m, 'Heal', 'SLATE patched up your POKéMON!\fSLATE: Go on up. I need a minute. Maybe\na nap. Imagine that.', 'スレートが　ポケモンを　かいふくしてくれた！\\pスレート「さきに　いけ。　すこし　やすむ。　ひるねでも　するか。　このおれが。')
    night('TRAINER_NIGHT_GROTTO_MAUD', 'MAUD', 'Channeler Frlg', 'Channeler Frlg', 'Female', ('Mismagius', 74, ['Shadow Ball', 'Dazzling Gleam', 'Mystical Fire', 'Nasty Plot']),
          ('Drifblim', 74, ['Shadow Ball', 'Thunderbolt', 'Hypnosis', 'Acrobatics']))
    night('TRAINER_NIGHT_GROTTO_FLINT', 'FLETCH', 'Ruin Maniac Frlg', 'Ruin Maniac Frlg', 'Male', ('Gigalith', 74, ['Stone Edge', 'Earthquake', 'Explosion', 'Iron Head']),
          ('Excadrill', 74, ['Earthquake', 'Iron Head', 'Rock Slide', 'Swords Dance']), ('Glimmora', 75, ['Power Gem', 'Sludge Wave', 'Earth Power', 'Spikes']))
    foe(m, 'OBJ_EVENT_GFX_CHANNELER', 3, 22, 'Maud', 'MOVEMENT_TYPE_FACE_RIGHT', 6, 'TRAINER_NIGHT_GROTTO_MAUD',
        ('...seventy-eight... hush now...', '‥78‥　しずかに‥'), ('...oh, my candles went out.', '‥あら　ロウソクが　きえてる。'),
        ('Ghosts can\'t sleep in here either.\nThey keep asking who\'s counting.', 'ここでは　ゆうれいも　ねむれないの。　だれが　かぞえてるのかって　きくのよ。'))
    foe(m, 'OBJ_EVENT_GFX_HIKER_FRLG', 15, 13, 'Fletch', 'MOVEMENT_TYPE_FACE_LEFT', 6, 'TRAINER_NIGHT_GROTTO_FLINT',
        ('...eighty-one... dig... eighty-two...', '‥81‥　ほる‥　82‥'), ('...what am I digging?', '‥おれは　なにを　ほってるんだ？'),
        ('I dug right through my lunch break.\nFor three weeks!', 'おひるやすみも　わすれて　3しゅうかん　ほってた！'))
    item(m, 3, 12, 'ITEM_SHINY_STONE', B_GROTTO, 'FLAG_TEMP_2')
    wild(MINE, 'gNight_Grotto', rate=7, land=GROTTO_MONS)


# ----------------------------------------------------- the high road: the ridge

def ridge_canvas():
    cv = g.Canvas(28, 44, 'gTileset_SeviiIslands67', seed=431)
    cv.forest(0, 0, 4, 44)
    cv.forest(24, 0, 4, 44)
    cv.forest(4, 40, 20, 4)
    sky.rock(cv, 4, 0, 20, 5)
    cave_door(cv, 14, 4)                       # on to the spire
    sky.rock(cv, 10, 33, 8, 4)
    cave_door(cv, 14, 36)                      # back to the fen
    cv.rect(6, 37, 10, 2, 'path')
    cv.rect(6, 29, 2, 9, 'path')
    sky.rock(cv, 4, 26, 20, 3)
    sky.stairs(cv, 6, 26, 3)
    cv.rect(6, 22, 14, 2, 'path')
    cv.rect(6, 23, 2, 3, 'path')
    sky.rock(cv, 4, 17, 20, 3)
    sky.stairs(cv, 19, 17, 3)
    cv.rect(19, 20, 2, 3, 'path')
    cv.rect(19, 11, 2, 6, 'path')
    cv.rect(13, 10, 8, 2, 'path')
    cv.rect(13, 5, 3, 6, 'path')
    for x, y, w, h in ((17, 29, 6, 4), (18, 34, 5, 5), (10, 24, 8, 2), (5, 11, 7, 5), (17, 6, 5, 3)):
        cv.rect(x, y, w, h, 'tall')
    for x, y, w, h in ((5, 6, 6, 2), (10, 30, 5, 1)):
        cv.rect(x, y, w, h, 'flowers')
    sky.boulders(cv, ((5, 20), (22, 24), (9, 20), (13, 14), (16, 15), (22, 13), (11, 8), (5, 32), (9, 31)))
    cv.ledge(9, 28, 5)
    cv.put(16, 39, g.WOOD_SIGN)
    for x in range(9, 14):                     # the quick way down needs open ground above it
        for y in (26, 27):
            cv.cls[y][x] = 'plain'
            cv.fixed.pop((x, y), None)
    return cv


RIDGE_MONS = [('NOCTOWL', 64, 66), ('ABSOL', 65, 67), ('SKARMORY', 65, 67), ('GLIGAR', 64, 66), ('LYCANROC_MIDNIGHT', 66, 68), ('CLEFABLE', 65, 67),
              ('LUNATONE', 65, 67), ('SOLROCK', 65, 67), ('STARAPTOR', 65, 67), ('GLISCOR', 67, 69), ('BOMBIRDIER', 66, 68), ('MANDIBUZZ', 66, 68)]


def ridge(m):
    door(m, 14, 36, FEN, 2)
    door(m, 14, 4, GROUNDS, 1)
    nightmare(m, 'Jet', 'JET', 14, 5, 14, 8, 'TRAINER_NIGHT_JET',
              ('JET: Hey. Hey! That\'s my face!\f"Nobody got hurt," it says. "Nobody\ngot hurt. Nobody got hurt."\fJET: Stop it. STOP it!\n{PLAYER}, shut it up!',
               'ジェット「ちょっと！　あれ　わたしの　かおじゃない！\\p「だれも　きずつかなかった」と　くりかえす。　「だれも　きずつかなかった。」\\pジェット「やめて。　やめてよ！　{PLAYER}　だまらせて！'),
              ('Eighty-six... eighty-seven...', '86‥　87‥'),
              ('JET: ...The dragon got hurt. On the\npeak. I tied the knots myself.\fI went back last week to say sorry. It\nlet me sit there. It\'s so cold, up\nclose.\fTake this. I don\'t want to fly away\nfrom things any more.',
               'ジェット「‥ドラゴンは　きずついた。　あの　やまで。　ロープを　むすんだのは　わたし。\\pせんしゅう　あやまりに　いったの。　となりに　すわらせて　くれた。　ちかくだと　すごく　さむいの。\\pこれ　あげる。　もう　なにかから　とんで　にげるのは　やめる。'),
              'ITEM_ABILITY_PATCH',
              [('Crobat', 77, ['Brave Bird', 'Cross Poison', 'Hypnosis', 'Roost']), ('Weavile', 77, ['Knock Off', 'Icicle Crash', 'Ice Shard', 'Swords Dance']),
               ('Magnezone', 77, ['Thunderbolt', 'Flash Cannon', 'Tri Attack', 'Thunder Wave']), ('Honchkrow', 78, ['Brave Bird', 'Sucker Punch', 'Heat Wave', 'Nasty Plot']),
               ('Hydreigon @ Life Orb', 78, ['Dark Pulse', 'Draco Meteor', 'Flamethrower', 'Earth Power'])], B_JET)
    tx(m, 'Heal', 'JET patched up your POKéMON!\fJET: You go on. I want to look at the\nstars. The real ones.', 'ジェットが　ポケモンを　かいふくしてくれた！\\pジェット「さきに　いって。　わたしは　ほしを　みてる。　ほんものの　ほしを。')
    sign(m, 16, 39, 'Sign', 'WAKING RIDGE\nDo not sit down.', 'めざめのおね\\nすわらないこと。')
    night('TRAINER_NIGHT_RIDGE_WINK', 'WINKA', 'Bird Keeper Frlg', 'Bird Keeper Frlg', 'Male', ('Noctowl', 74, ['Hurricane', 'Moonblast', 'Hypnosis', 'Roost']),
          ('Staraptor', 74, ['Brave Bird', 'Close Combat', 'Double-Edge', 'Roost']))
    night('TRAINER_NIGHT_RIDGE_ROY', 'ROY', 'Camper Frlg', 'Camper Frlg', 'Male', ('Lycanroc-Midnight', 74, ['Stone Edge', 'Close Combat', 'Crunch', 'Swords Dance']),
          ('Ursaring', 74, ['Facade', 'Close Combat', 'Crunch', 'Rest']), ('Clefable', 75, ['Moonblast', 'Flamethrower', 'Thunderbolt', 'Moonlight']))
    foe(m, 'OBJ_EVENT_GFX_YOUNGSTER_FRLG', 12, 23, 'Winka', 'MOVEMENT_TYPE_FACE_LEFT', 5, 'TRAINER_NIGHT_RIDGE_WINK',
        ('...seventy-eight... I hear wings...', '‥78‥　はねの　おと‥'), ('...it\'s only my NOCTOWL.', '‥おれの　ヨルノズクか。'),
        ('My birds stayed awake to keep me\nfrom walking off the edge.', 'とりたちが　ねないで　おれが　おちないように　みてて　くれたんだ。'))
    foe(m, 'OBJ_EVENT_GFX_CAMPER_FRLG', 16, 11, 'Roy', 'MOVEMENT_TYPE_FACE_RIGHT', 4, 'TRAINER_NIGHT_RIDGE_ROY',
        ('...eighty-one... don\'t look yet...', '‥81‥　まだ　みちゃ　だめ‥'), ('...can I look now?', '‥もう　みて　いい？'),
        ('I sat down to tie my shoe. That was\nthree weeks ago!', 'くつひもを　むすぼうと　すわった。　それが　3しゅうかんまえ！'))
    item(m, 21, 37, 'ITEM_RAZOR_CLAW', B_RIDGE, 'FLAG_TEMP_2')
    wild(RIDGE, 'gNight_Ridge', rate=14, land=RIDGE_MONS)


# ------------------------------------------------------------ Moonless Spire

def grounds_canvas():
    cv = g.Canvas(26, 26, 'gTileset_SeviiIslands67', seed=441)
    cv.forest(0, 0, 4, 26)
    cv.forest(22, 0, 4, 26)
    cv.forest(4, 0, 2, 8)
    cv.forest(20, 0, 2, 8)
    cv.forest(4, 22, 18, 4)
    cv.stamp(sky.TT, 52, 0, 14, 9, 6, 0, skip={(i, 8) for i in range(14) if i not in (5, 6, 7)})
    sky.rock(cv, 4, 14, 6, 4)
    sky.rock(cv, 16, 14, 6, 4)
    cave_door(cv, 7, 17)
    cave_door(cv, 18, 17)
    cv.rect(11, 9, 3, 11, 'path')
    cv.rect(7, 18, 12, 2, 'path')
    for x, y, w, h in ((5, 10, 5, 2), (15, 10, 5, 2), (10, 20, 5, 1)):
        cv.rect(x, y, w, h, 'flowers')
    cv.put(15, 13, g.WOOD_SIGN)
    return cv


def grounds(m):
    door(m, 7, 17, MINE, 3)
    door(m, 18, 17, RIDGE, 1)
    door(m, 12, 7, SPIRE1, 0)
    on_transition(m, stage(0, 3, 'FLAG_TEMP_1'))
    talk(m, 'OBJ_EVENT_GFX_RIFT_DEN', 12, 8, 'Dark', '\tlock\n\tmsgbox %N_Text_Dark, MSGBOX_DEFAULT\n\trelease\n\tend\n', flag='FLAG_TEMP_1')
    tx(m, 'Dark', 'The dark in the doorway is as solid as\na wall.\fYour guide is still behind you, on the\nother road. Something is wrong there.', 'いりぐちの　くらやみは　かべの　ように　かたい。\\pあんないやくが　まだ　べつの　みちに　いる。　ようすが　おかしい。')
    sign(m, 15, 13, 'Sign', 'MOONLESS SPIRE\nWhoever sleeps here shall be watched\nover.', 'つきなしのとう\\nここで　ねむる　ものは　みまもられる。')


FIVE = 'LAYOUT_POKEMON_TOWER_5F'
MOONS = [('NEW', 11, 6, 'a dark, empty disc', 'まっくらな　まる'), ('CRESCENT', 3, 11, 'a thin bright thread', 'ほそい　ひかりの　いと'),
         ('HALF', 10, 12, 'half a coin', 'はんぶんの　コイン'), ('FULL', 3, 6, 'a wide open eye', 'おおきく　ひらいた　め')]


def spire_room(top):
    r = duskpeak.gym_room()
    t5 = g.Room(1, 1, 'gTileset_BuildingFrlg', 'gTileset_PokemonTower', source=FIVE)
    floor, void = r.at(10, 10), r.at(0, 0)
    H = r.h
    for y in range(6, H - 4):                  # clear Tomoe's rows of stones
        for x in range(2, r.w - 2):
            if not (6 <= x <= 8 and 5 <= y <= 7):
                r.set(x, y, floor)
    r.set(r.w - 2, 6, floor); r.set(r.w - 2, 7, floor); r.set(1, 6, r.at(2, 9)); r.set(1, 7, r.at(2, 9))
    if top:
        r.fill(5, H - 2, 5, 2, void)
        for yy in range(3):
            for xx in range(3):
                r.set(xx, 9 + yy, t5.src[9 + yy][2 + xx])
    else:
        for yy in range(4):
            for xx in range(3):
                r.set(12 + xx, 8 + yy, t5.src[8 + yy][18 + xx])
    t7 = g.Room(1, 1, 'gTileset_BuildingFrlg', 'gTileset_PokemonTower', source='LAYOUT_POKEMON_TOWER_7F')
    grave = t7.src[9][3]
    for x, y in (((3, 14), (4, 14), (5, 14), (9, 14), (10, 14), (11, 14), (5, 9), (9, 9)) if not top else
                 ((4, 13), (5, 13), (9, 13), (10, 13), (11, 5), (3, 5), (12, 8), (12, 10))):
        r.set(x, y, grave)
    return r


def spire1(m):
    door(m, 7, 18, GROUNDS, 2)
    door(m, 12, 10, SPIRE2, 0)
    on_transition(m, stage(4, 4, 'FLAG_TEMP_1') + hide(B_SPIRE, 'FLAG_TEMP_2') + '\tsetvar VAR_TEMP_2, 0\n')
    talk(m, 'OBJ_EVENT_GFX_PUSHABLE_BOULDER_FRLG', 12, 10, 'Block', '\tmsgbox %N_Text_Block, MSGBOX_SIGN\n\tend\n', local_id='LOCALID_NIGHT_BLOCK', flag='FLAG_TEMP_1')
    tx(m, 'Block', 'A round stone fills the stairway like\na closed eye.', 'まるい　いしが　とじた　めの　ように　かいだんを　ふさいでいる。')
    for x in (5, 9):
        sign(m, x, 4, 'Verse%d' % x, 'Carved under the statue:\f"The moon wakes slowly. First she is\nnot there. Then a thread. Then half a\ncoin. Then she opens her eye."',
             'せきぞうの　したに　ほられている。\\p「つきは　ゆっくり　めざめる。　さいしょは　いない。　つぎに　いと。　つぎに　はんぶんの　コイン。　そして　めを　ひらく。」')
    for i, (key, x, y, en, ja) in enumerate(MOONS):
        m.objects.append(g.obj('OBJ_EVENT_GFX_METEORITE', x, y, '%s_EventScript_Moon%d' % (m.name, i)))
        script(m, 'Moon%d' % i, '''
	lock
	msgbox %%N_Text_Moon%(i)d, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, %%N_MoonNo
	goto_if_ge VAR_QOL_NIGHT, 5, %%N_MoonLit
	goto_if_ne VAR_TEMP_2, %(i)d, %%N_MoonWrong
	addvar VAR_TEMP_2, 1
	playse SE_SHINY
	goto_if_eq VAR_TEMP_2, 4, %%N_MoonSolved
	goto %%N_MoonLit
''' % dict(i=i))
        tx(m, 'Moon%d' % i, 'A smooth stone carved with\n%s. Touch it?' % en, 'つるつるの　いしに　%sが　ほられている。　さわる？' % ja)
    m.scripts += '''%(n)s_MoonNo::
	closemessage
	release
	end

%(n)s_MoonLit::
	msgbox %(n)s_Text_MoonLit, MSGBOX_DEFAULT
	release
	end

%(n)s_MoonWrong::
	setvar VAR_TEMP_2, 0
	playse SE_BOO
	msgbox %(n)s_Text_MoonWrong, MSGBOX_DEFAULT
	closemessage
	setwildbattle SPECIES_DUSCLOPS, 70
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	release
	end

%(n)s_MoonSolved::
	setvar VAR_QOL_NIGHT, 5
	msgbox %(n)s_Text_MoonSolved, MSGBOX_DEFAULT
	closemessage
	playse SE_M_ROCK_THROW
	setflag FLAG_TEMP_1
	removeobject LOCALID_NIGHT_BLOCK
	release
	end

''' % dict(n=m.name)
    tx(m, 'MoonLit', 'It glows with a cold light.', 'つめたい　ひかりを　はなっている。')
    tx(m, 'MoonWrong', 'The stones went dark. Something woke\nup annoyed!', 'いしの　ひかりが　きえた。　なにかが　おこって　おきてきた！')
    tx(m, 'MoonSolved', 'All four moons shine! The stone eye\non the stairs rolls open.', '4つの　つきが　かがやいた！　かいだんの　いしが　ころがって　ひらいた。')
    night('TRAINER_NIGHT_SPIRE_VESPER', 'VESPER', 'Psychic Frlg', 'Psychic F', 'Female', ('Gothitelle', 76, ['Psychic', 'Thunderbolt', 'Shadow Ball', 'Calm Mind']),
          ('Reuniclus @ Life Orb', 76, ['Psychic', 'Focus Blast', 'Shadow Ball', 'Recover']), ('Hatterene', 76, ['Psychic', 'Dazzling Gleam', 'Mystical Fire', 'Calm Mind']))
    night('TRAINER_NIGHT_SPIRE_MORRIS', 'MORRIS', 'Gentleman Frlg', 'Gentleman Frlg', 'Male', ('Persian', 76, ['Double-Edge', 'Knock Off', 'Play Rough', 'Hypnosis']),
          ('Bronzong', 76, ['Iron Head', 'Psychic', 'Hypnosis', 'Earthquake']), ('Dragapult', 77, ['Dragon Darts', 'Shadow Ball', 'Flamethrower', 'U-turn']))
    foe(m, 'OBJ_EVENT_GFX_BEAUTY_FRLG', 12, 15, 'Vesper', 'MOVEMENT_TYPE_FACE_LEFT', 5, 'TRAINER_NIGHT_SPIRE_VESPER',
        ('...ninety-one... he\'s so tired...', '‥91‥　あのこ　つかれてる‥'), ('...ninety-two... wake him gently...', '‥92‥　やさしく　おこして‥'),
        ('I came to read the boy\'s dream. It\nread me instead.', 'ゆめを　よみに　きたのに　わたしが　よまれちゃった。'))
    foe(m, 'OBJ_EVENT_GFX_GENTLEMAN_FRLG', 2, 9, 'Morris', 'MOVEMENT_TYPE_FACE_RIGHT', 5, 'TRAINER_NIGHT_SPIRE_MORRIS',
        ('...ninety-three... keep the door shut...', '‥93‥　とびらを　しめておけ‥'), ('...ninety-four... it\'s holding...', '‥94‥　もちこたえてる‥'),
        ('There\'s a shadow upstairs. I ran from\nit. But it never chased me. It never\nleft his side.', 'うえに　かげが　いる。　わたしは　にげた。　だが　おってこなかった。　あのこの　そばを　はなれないんだ。'))
    item(m, 12, 5, 'ITEM_REAPER_CLOTH', B_SPIRE, 'FLAG_TEMP_2')


ECHOES = [('ONYX', 'オニキス', 'TRAINER_VEILED_ONYX'), ('VEGA', 'ベガ', 'TRAINER_SKYRIFT_VEGA'), ('SEIJI', 'セイジ', 'TRAINER_SEIKA_CHAMPION_SEIJI'),
          ('SIRIUS', 'シリウス', 'TRAINER_SKYRIFT_SIRIUS'), ('WREN', 'レン', 'TRAINER_NIGHT_WREN')]


def spire2(m):
    n = m.name
    door(m, 2, 10, SPIRE1, 1)
    on_transition(m, stage(5, 5, 'FLAG_TEMP_1') + '\tsetflag FLAG_TEMP_4\n\tsetflag FLAG_TEMP_5\n\tcall_if_ge %s, 6, %%N_Rest\n' % STAGE)
    m.scripts += '''%(n)s_Rest::
%(stay)s	goto_if_eq VAR_RESULT, TRUE, %(n)s_RestStay
	goto_if_set %(cr)s, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_5
	return

%(n)s_RestStay::
	goto_if_set %(da)s, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_4
	return

''' % dict(n=n, stay=bit_test(B_STAY), cr=CRESSELIA, da=DARKRAI)
    for gfx, x, y, face in (('OBJ_EVENT_GFX_LITTLE_BOY_FRLG', 7, 6, 'MOVEMENT_TYPE_FACE_DOWN'), ('OBJ_EVENT_GFX_QOL_DARKRAI', 7, 4, 'MOVEMENT_TYPE_FACE_DOWN')):
        m.objects.append(g.obj(gfx, x, y, n + '_EventScript_Boy', move=face, flag='FLAG_TEMP_1'))
    script(m, 'Boy', '''
	lock
	msgbox %N_Text_Boy, MSGBOX_DEFAULT
	playmoncry SPECIES_DARKRAI, CRY_MODE_WEAK
	waitmoncry
	msgbox %N_Text_Shadow, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, %N_BoyNo
	closemessage
	playse SE_WARP_IN
	fadescreen FADE_TO_WHITE
	delay 40
	warpwhitefade MAP_NIGHT_DREAM, 22, 33
	waitstate
	release
	end

%N_BoyNo::
	closemessage
	release
	end
''')
    tx(m, 'Boy', 'A boy sits asleep on the stone, in a\ncoat from another age. He hasn\'t aged\na day.\f"...ninety-five..."', 'いしの　うえに　むかしの　コートを　きた　おとこのこ。　すこしも　としを　とっていない。\\p「‥95‥」')
    tx(m, 'Shadow', 'The shadow over him raises an arm. It\nisn\'t attacking. It\'s holding something\nshut.\f'
       'For sixty years it has kept this dream\nfrom spilling out. It is so tired.\fIt lowers its arm and looks at you.\nStep into the dream?',
       'そばの　かげが　うでを　あげた。　おそって　こない。　なにかを　おさえている。\\p60ねんの　あいだ　この　ゆめが　あふれないように。　もう　くたくただ。\\pかげは　うでを　おろして　こちらを　みた。　ゆめの　なかへ　はいる？')
    legend(m, 'Cresselia', 7, 4, CRESSELIA, 'LOCALID_NIGHT_TOP_CRESSELIA', 'FLAG_TEMP_5', 75,
           ('Light pours in where the shadow stood.\fSomething bright came down to see who\nfinally woke the boy.', 'かげの　いた　ばしょに　ひかりが　さしこむ。\\pだれが　おとこのこを　おこしたのか　みに　きたようだ。'),
           ('It folded its wings and waits in the\nlight.', 'はねを　たたみ　ひかりの　なかで　まっている。'), ('The light fades. Far below, in the fen,\nsomething dark stirs.', 'ひかりが　きえた。　したの　ぬまで　くろい　なにかが　うごいた。'))
    legend(m, 'Darkrai', 7, 4, DARKRAI, 'LOCALID_NIGHT_TOP_DARKRAI', 'FLAG_TEMP_4', 75,
           ('The shadow still stands by the empty\nstone.\fSixty years at one bedside. What does\na guard do when the guarding is done?\nIt looks at you as if you might know.', 'かげは　からっぽの　いしの　そばに　まだ　いる。\\p60ねん　ずっと　そばに　いた。　まもりおわった　ものは　どうすれば　いいのか。　こたえを　まっているようだ。'),
           ('It went back to its place by the stone.', 'いしの　そばへ　もどった。'), ('The room is just a room now. Far below,\nmoonlight gathers in the fen.', 'ただの　へやに　なった。　したの　ぬまに　つきの　ひかりが　あつまっている。'))
    # afterwards: dream battles on the stone
    for y in (6, 7):
        m.bgs.append(g.sign(7, y, n + '_EventScript_Stone', 'BG_EVENT_PLAYER_FACING_ANY'))
    s = '\tlockall\n\tgoto_if_lt VAR_QOL_NIGHT, 6, %N_StoneNo\n\tmessage %N_Text_Stone\n\twaitmessage\n'
    for i, (en, ja, const) in enumerate(ECHOES):
        s += '\tcall_if_defeated %s, %%N_Push%d\n' % (const, i)
    s += '\tdynmultipush %N_Text_StoneNo, 9\n\tdynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE\n\tswitch VAR_RESULT\n'
    for i in range(len(ECHOES)):
        s += '\tcase %d, %%N_Echo%d\n' % (i, i)
    s += '%N_StoneNo::\n\tclosemessage\n\treleaseall\n\tend\n\n'
    for i, (en, ja, const) in enumerate(ECHOES):
        s += ('%%N_Push%d::\n\tdynmultipush %%N_Text_Echo%d, %d\n\treturn\n\n' % (i, i, i)
              + '%%N_Echo%d::\n\tcall %%N_LieDown\n\ttrainerbattle_no_intro %s, %%N_Text_EchoDefeat\n\tgoto %%N_EchoDone\n\n' % (i, const))
        tx(m, 'Echo%d' % i, en, ja)
    s += '''%N_LieDown::
	msgbox %N_Text_LieDown, MSGBOX_DEFAULT
	closemessage
	special HealPlayerParty
	fadescreenswapbuffers FADE_TO_BLACK
	delay 40
	fadescreenswapbuffers FADE_FROM_BLACK
	return

%N_EchoDone::
	special HealPlayerParty
	msgbox %N_Text_EchoDone, MSGBOX_DEFAULT
	giveitem ITEM_EXP_CANDY_XL, 2
	giveitem ITEM_BOTTLE_CAP
	closemessage
	releaseall
	end
'''
    script(m, 'Stone', s)
    tx(m, 'Stone', 'The dreaming stone is still warm. Whom\nwill you dream about?', 'ゆめの　いしは　まだ　あたたかい。　だれの　ゆめを　みる？')
    tx(m, 'StoneNo', 'NOBODY', 'やめる')
    tx(m, 'LieDown', 'You lie down. The stars go out, one by\none...', 'よこに　なった。　ほしが　ひとつずつ　きえていく‥')
    tx(m, 'EchoDefeat', '...and then you wake up.', '‥そこで　めが　さめた。')
    tx(m, 'EchoDone', 'You\'re rested, and there\'s something\nin your hand.', 'ぐっすり　ねむれた。　てに　なにか　にぎっている。')


# --------------------------------------------------------------- the dream

def dream_canvas():
    cv = v.town_canvas()                       # Veilhaven, sixty years ago, in the snow
    cv.primary = 'gTileset_General_Snow'
    for x, y, k in ((13, 12, 'plain'), (28, 13, 'path'), (25, 24, 'plain'), (20, 8, 'plain')):
        cv.rect(x, y, 1, 1, k)                 # no signs yet
    cv.forest(40, 24, 4, 4)
    return cv


HIDES = [(33, 13), (18, 23), (7, 24)]


def dream(m):
    n = m.name
    on_transition(m, '\tsetflag FLAG_TEMP_2\n\tsetflag FLAG_TEMP_3\n\tsetflag FLAG_TEMP_4\n')
    npc(m, 'OBJ_EVENT_GFX_GENTLEMAN_FRLG', 12, 16, 'Papa', 'Is that music? Our clock plays at a\nquarter past NINE. It must be\nbedtime soon.\fIt has been bedtime soon for ever so\nlong.',
        'おんがくが　きこえるかね？　うちの　とけいは　9じ15ふんに　なる。　もうすぐ　ねる　じかんだ。\\pずっと　ずっと　もうすぐ　なんだ。')
    npc(m, 'OBJ_EVENT_GFX_MOM_FRLG', 14, 16, 'Mama', 'WREN is counting, dear. It wouldn\'t be\nfair to call him in before he\'s\nfinished.',
        'レンが　かぞえてるの。　おわるまで　よんだら　かわいそうでしょ。')
    npc(m, 'OBJ_EVENT_GFX_LITTLE_GIRL_FRLG', 27, 29, 'Margo', 'I\'m MARGO! I\'m nine. I wanted to play\ntoo, but I had to go home for dinner.\fI should\'ve stayed. I should\'ve\nlooked, too.',
        'わたし　マーゴ！　9さい。　いっしょに　あそびたかったけど　ごはんだから　かえったの。\\pかえらなければ　よかった。　いっしょに　さがせば　よかった。')
    for i, (x, y) in enumerate(HIDES):
        last = i == len(HIDES) - 1
        talk(m, 'OBJ_EVENT_GFX_LITTLE_GIRL_FRLG', x, y, 'Lilac%d' % i, '''
	lock
	faceplayer
	msgbox %%N_Text_Lilac%(i)d, MSGBOX_DEFAULT
	closemessage
	playse SE_WARP_IN
	setflag FLAG_TEMP_%(a)d
	removeobject LOCALID_NIGHT_LILAC_%(i)d
	clearflag FLAG_TEMP_%(b)d
	addobject %(next)s
	msgbox %%N_Text_Hint%(i)d, MSGBOX_DEFAULT
	release
	end
''' % dict(i=i, a=i + 1, b=i + 2, next='LOCALID_NIGHT_WREN' if last else 'LOCALID_NIGHT_LILAC_%d' % (i + 1)), local_id='LOCALID_NIGHT_LILAC_%d' % i, flag='FLAG_TEMP_%d' % (i + 1))
    tx(m, 'Lilac0', 'LILAC: You found me! Shh, WREN\'s it.\fHe always lets me win. He closes his\neyes for SO long.', 'ライラ「みつかっちゃった！　しーっ　レンが　おにだよ。\\pいつも　かたせて　くれるの。　ずーっと　めを　つぶっててくれる。')
    tx(m, 'Hint0', '"...ninety-six..."\fGiggling drifts from the middle of town,\nbelow the crossroads.', '「‥96‥」\\pまちの　まんなか　よつかどの　したから　わらいごえが　する。')
    tx(m, 'Lilac1', 'LILAC: This is that day, you know. I\nwanted to see if the snow was taller\nup the hill.\fHe was only at forty. He didn\'t see me\ngo.', 'ライラ「これね　あのひ　なの。　おかの　うえの　ゆきは　もっと　たかいかなって　みに　いったの。\\pレンは　まだ　40だった。　いくの　みてなかったの。')
    tx(m, 'Hint1', '"...ninety-seven..."\fSmall footprints lead west, toward the\nboulders.', '「‥97‥」\\pちいさな　あしあとが　にしの　いわの　ほうへ　つづいている。')
    tx(m, 'Lilac2', 'LILAC: I said bye-bye to the house. I\nsaid it to the mountain. But I can\'t say\nit to him.\f'
       'He won\'t stop counting. He thinks if he\nnever opens his eyes, then I\'m still\nhiding.\fWill you tell him it\'s okay to look?',
       'ライラ「おうちにも　おやまにも　ばいばい　したの。　でも　レンには　いえない。\\pかぞえるのを　やめないんだもん。　めを　あけなければ　わたしは　まだ　かくれてるんだって。\\pもう　みて　いいよって　いってあげて？')
    tx(m, 'Hint2', '"...ninety-eight..."\fA boy stands at the manor door with his\nface in his arms.', '「‥98‥」\\pやしきの　ドアの　まえで　おとこのこが　うでに　かおを　うずめている。')
    trainer('TRAINER_NIGHT_WREN', 'WREN', 'Youngster Frlg', 'Youngster Frlg', 'Male', sky.party(
        ('Hypno @ Leftovers', 79, ['Hypnosis', 'Dream Eater', 'Psychic', 'Nasty Plot']), ('Froslass', 79, ['Ice Beam', 'Shadow Ball', 'Destiny Bond', 'Thunderbolt']),
        ('Persian-Alola', 80, ['Foul Play', 'Dark Pulse', 'Power Gem', 'Nasty Plot']), ('Smeargle @ Focus Sash', 80, ['Spore', 'Shell Smash', 'Moongeist Beam', 'Fleur Cannon']),
        ('Grimmsnarl', 80, ['Spirit Break', 'Darkest Lariat', 'Bulk Up', 'Drain Punch']), ('Lunala @ Life Orb', 82, ['Moongeist Beam', 'Psychic', 'Ice Beam', 'Calm Mind']),
    ), music='Intense', items='Full Restore / Full Restore / Full Restore')
    talk(m, 'OBJ_EVENT_GFX_LITTLE_BOY_FRLG', 9, 12, 'Wren', '''
	lock
	playbgm MUS_RG_POKE_TOWER, FALSE
	msgbox %%N_Text_WrenIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_NIGHT_WREN, %%N_Text_WrenDefeat
	playbgm MUS_RG_SLOW_PALLET, FALSE
	message %%N_Text_WrenAsk
	waitmessage
	dynmultipush %%N_Text_ChoiceWake, 0
	dynmultipush %%N_Text_ChoiceStay, 1
	dynmultistack 0, 0, TRUE, 2, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, 1, %%N_WrenStay
	faceplayer
	msgbox %%N_Text_Wake, MSGBOX_DEFAULT
	goto %%N_WrenEnd

%%N_WrenStay::
%(b)s	msgbox %%N_Text_Stay, MSGBOX_DEFAULT
%%N_WrenEnd::
	closemessage
	setvar VAR_QOL_NIGHT, 6
	fadescreen FADE_TO_WHITE
	delay 60
	special HealPlayerParty
%(t)s	goto_if_eq VAR_RESULT, TRUE, %%N_EndStay
	msgbox %%N_Text_EndWake, MSGBOX_DEFAULT
	goto %%N_Leave

%%N_EndStay::
	msgbox %%N_Text_EndStay, MSGBOX_DEFAULT
%%N_Leave::
	closemessage
	warpwhitefade MAP_NIGHT_SPIRE_2F, 7, 10
	waitstate
	release
	end
''' % dict(b=bit_set(B_STAY), t=bit_test(B_STAY)), 'MOVEMENT_TYPE_FACE_UP', local_id='LOCALID_NIGHT_WREN', flag='FLAG_TEMP_4')
    tx(m, 'WrenIntro', 'WREN: ...ninety-nine.\f...ninety-nine.\f...ninety-nine.\fGo away. If I say the next one, I have\nto look. And if I look...\fI WON\'T LOOK!',
       'レン「‥99。\\p‥99。\\p‥99。\\pあっち　いって。　つぎを　いったら　みなきゃ　いけない。　もし　みて‥\\pぼくは　みない！')
    tx(m, 'WrenDefeat', '...one hundred.', '‥100。')
    tx(m, 'WrenAsk', 'WREN: I said it. I said a hundred.\fI don\'t know how to do the next part.', 'レン「いっちゃった。　100って　いっちゃった。\\pこのあと　どうすれば　いいか　わからない。')
    tx(m, 'ChoiceWake', '"Open your eyes."', '「めを　あけて。」')
    tx(m, 'ChoiceStay', '"She\'s behind you."', '「うしろに　いるよ。」')
    tx(m, 'Wake', 'WREN opens his eyes. The town is\nempty. The snow is coming down.\fWREN: ...She\'s not here, is she?\f...\f'
       'WREN: MARGO still lights the lamps?\nEvery night? For me?\fThen somebody ought to tell her I\'m up.\fA small voice, far away: "You\'re the\nBEST at counting, WREN! Bye-bye!"',
       'レンは　めを　あけた。　まちには　だれも　いない。　ゆきが　ふっている。\\pレン「‥いないんだね。\\p‥‥‥\\pレン「マーゴが　まいばん　ランプを？　ぼくの　ために？\\p'
       'じゃあ　おきたって　いわなきゃ。\\pとおくで　ちいさな　こえが　する。　「レンは　かぞえるの　せかいいち！　ばいばい！」')
    tx(m, 'Stay', 'WREN turns around.\fLILAC is standing right there, up to her\nknees in snow, trying not to laugh.\fWREN: ...Found you.\fLILAC: You took FOREVER!\f'
       'He takes her hand. They look up the\nhill, where the snow is taller.\fWREN: Tell MARGO she can go home. We\'re\nnot lost any more.',
       'レンは　ふりむいた。\\pひざまで　ゆきに　うもれて　わらうのを　こらえた　ライラが　いた。\\pレン「‥みーつけた。\\pライラ「おそいよ！\\p'
       'てを　つないで　ふたりは　おかを　みあげた。　ゆきが　もっと　たかい　ところを。\\pレン「マーゴに　かえって　いいよって　つたえて。　もう　まいごじゃ　ないから。')
    tx(m, 'EndWake', 'An old man sits up on the stone, very\nslowly, and looks at the window.\f"Is that... the sun?"\fThe LONG NIGHT is over.', 'いしの　うえで　おじいさんが　ゆっくり　おきあがり　まどを　みた。\\p「あれは‥　おひさま？」\\pながい　よるが　おわった。')
    tx(m, 'EndStay', 'The stone is empty, except for a little\nsnow. It doesn\'t melt.\fOutside the window, the sun comes up.\fThe LONG NIGHT is over.', 'いしの　うえには　すこしの　ゆきだけ。　とけない　ゆきだ。\\pまどの　そとに　おひさまが　のぼる。\\pながい　よるが　おわった。')


# -------------------------------------------------------------------- build

def portrait():
    """The manor's portrait remembers how it ended."""
    a = story.find(v.MANOR1)
    old = '%s_PortraitDone::\n\tmsgbox' % a.name
    assert a.scripts.count(old) == 1
    a.scripts = a.scripts.replace(old, '%s_PortraitDone::\n\tgoto_if_ge VAR_QOL_NIGHT, 6, %s_PortraitWren\n\tmsgbox' % (a.name, a.name))
    a.scripts += '%s_PortraitWren::\n\tmsgbox %s_Text_PortraitWren, MSGBOX_DEFAULT\n\treleaseall\n\tend\n\n' % (a.name, a.name)
    tx(a, 'PortraitWren', 'There\'s somebody new in the corner of\nthe portrait: a boy with a paintbrush,\nlooking straight at LILAC.',
       'えの　すみに　あたらしい　ひとが　いる。　ふでを　もって　ライラを　みている　おとこのこだ。')


def outdoor(name, mid, sec, cv, music, **kw):
    kw.setdefault('map_type', 'MAP_TYPE_ROUTE')
    kw.setdefault('weather', 'WEATHER_SHADE')
    return add(g.MapDef('Night_' + name, mid, sec, cv, music, cycling=False, **kw))


def build():
    start()
    portrait()
    first = len(c.MAPS)
    t = outdoor('Lullwater', TOWN, SEC_TOWN, town_canvas(), 'MUS_RG_LAVENDER', map_type='MAP_TYPE_TOWN', border=g.SEA_BORDER)
    town(t)
    f = outdoor('Gloamfen', FEN, SEC_FEN, fen_canvas(), 'MUS_RG_VIRIDIAN_FOREST', weather='WEATHER_NONE')
    fen(f)
    gr = v.ug('Grotto', MINE, SEC_MINE, grotto_room(), 'MUS_RG_SEVII_CAVE', map_type='MAP_TYPE_UNDERGROUND')
    gr.name = 'Night_Grotto'
    grotto(gr)
    r = outdoor('Ridge', RIDGE, SEC_RIDGE, ridge_canvas(), 'MUS_RG_SEVII_ROUTE')
    ridge(r)
    gd = outdoor('SpireGrounds', GROUNDS, SEC_SPIRE, grounds_canvas(), 'MUS_RG_LAVENDER')
    grounds(gd)
    s1 = v.ug('Spire_1F', SPIRE1, SEC_SPIRE, spire_room(False), 'MUS_RG_POKE_TOWER', floor=1)
    s1.name = 'Night_Spire_1F'
    spire1(s1)
    s2 = v.ug('Spire_2F', SPIRE2, SEC_SPIRE, spire_room(True), 'MUS_RG_POKE_TOWER', floor=2)
    s2.name = 'Night_Spire_2F'
    spire2(s2)
    d = outdoor('Dream', DREAM, SEC_SPIRE, dream_canvas(), 'MUS_RG_SLOW_PALLET', weather='WEATHER_SNOW', show_name=False, border=g.SEA_BORDER)
    dream(d)
    for m in c.MAPS[first:]:
        m.group = GROUP
    import flymap
    import region_map as rm
    flymap.FLAGS['LULLWATER'] = FLY
    flymap._ENTRIES.append(('LULLWATER', TOWN, 'HEAL_LOCATION_NIGHT_LULLWATER', SEC_TOWN))
    secs = {x['id']: x for x in c.MAPSECS}
    for sec, x, y, kind, ja in GEO:
        rm.NIGHT_SECTIONS.append((sec, x, y, 1, 1, kind))
        secs[sec].update(x=x, y=y, width=1, height=1, name_ja=ja)
