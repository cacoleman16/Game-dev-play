Veiled_Manor_Cellar_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Veiled_Manor_Cellar_OnTransition
	.byte 0

Veiled_Manor_Cellar_OnTransition::
	call_if_ge VAR_QOL_UMBRA, 2, Veiled_Manor_Cellar_Cleared
	end

Veiled_Manor_Cellar_Cleared::
	setflag FLAG_TEMP_1
	return

Veiled_Manor_Cellar_EventScript_Grunt1::
	trainerbattle_single TRAINER_VEILED_MANOR_GRUNT_1, Veiled_Manor_Cellar_Text_Grunt1Intro, Veiled_Manor_Cellar_Text_Grunt1Defeat
	msgbox Veiled_Manor_Cellar_Text_Grunt1Post, MSGBOX_AUTOCLOSE
	end

Veiled_Manor_Cellar_Text_Grunt1Intro::
	.string "Eek! A gho... Oh. Only a kid.$"
	.string "{JPN}{JPN}きゃあ　ゆうれ‥　なんだ　こどもか。$"

Veiled_Manor_Cellar_Text_Grunt1Defeat::
	.string "I want to go home!$"
	.string "{JPN}{JPN}おうちに　かえりたい！$"

Veiled_Manor_Cellar_Text_Grunt1Post::
	.string "The crying is a recording. But who\n"
	.string "turned my lamp off last night?$"
	.string "{JPN}{JPN}なきごえは　ろくおんよ。　でも　ゆうべ　ランプを\n"
	.string "けしたのは　だれ？$"

Veiled_Manor_Cellar_EventScript_Grunt2::
	trainerbattle_single TRAINER_VEILED_MANOR_GRUNT_2, Veiled_Manor_Cellar_Text_Grunt2Intro, Veiled_Manor_Cellar_Text_Grunt2Defeat
	msgbox Veiled_Manor_Cellar_Text_Grunt2Post, MSGBOX_AUTOCLOSE
	end

Veiled_Manor_Cellar_Text_Grunt2Intro::
	.string "Nobody's supposed to get past the\n"
	.string "ghost! ...We have a ghost?$"
	.string "{JPN}{JPN}ゆうれいを　とおりぬけたのか！‥　え　ゆうれい\n"
	.string "いるの？$"

Veiled_Manor_Cellar_Text_Grunt2Defeat::
	.string "This job's haunted.$"
	.string "{JPN}{JPN}この　しごと　のろわれてる。$"

Veiled_Manor_Cellar_Text_Grunt2Post::
	.string "SLATE never sleeps. He says shadows\n"
	.string "don't have to.$"
	.string "{JPN}{JPN}スレートさまは　ねむらない。　かげに　ねむりは\n"
	.string "いらないって。$"

Veiled_Manor_Cellar_EventScript_Slate::
	lock
	faceplayer
	playbgm MUS_ENCOUNTER_MAGMA, FALSE
	msgbox Veiled_Manor_Cellar_Text_SlateIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_VEILED_SLATE_MANOR, Veiled_Manor_Cellar_Text_SlateDefeat
	msgbox Veiled_Manor_Cellar_Text_SlateAfter, MSGBOX_DEFAULT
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
	msgbox Veiled_Manor_Cellar_Text_Freed, MSGBOX_DEFAULT
	release
	end

Veiled_Manor_Cellar_Text_SlateIntro::
	.string "SLATE: A ghost story is cheaper\n"
	.string "than a lock, and it works better.\p"
	.string "I am SLATE of TEAM UMBRA. We take\n"
	.string "POKéMON from people too scared to\l"
	.string "look for them.\p"
	.string "You looked. A pity.$"
	.string "{JPN}{JPN}スレート「かいだんは　かぎより　やすくて　よく\n"
	.string "きく。\p"
	.string "おれは　アンブラだんの　スレート。　こわがって\n"
	.string "さがしにも　こない　やつらから　ポケモンを\l"
	.string "いただく。\p"
	.string "おまえは　きた。　ざんねんだ。$"

Veiled_Manor_Cellar_Text_SlateDefeat::
	.string "Hm. You don't frighten.$"
	.string "{JPN}{JPN}ふん。　こわがらないのか。$"

Veiled_Manor_Cellar_Text_SlateAfter::
	.string "SLATE: Keep these ones. JET is on\n"
	.string "FROSTVEIL PEAK, and what she's\l"
	.string "taking is worth a thousand cages.$"
	.string "{JPN}{JPN}スレート「こいつらは　くれてやる。　ジェットが\n"
	.string "こおりベールやまに　いる。　あいつの　えものは\l"
	.string "おり　せんこぶんの　かちだ。$"

Veiled_Manor_Cellar_Text_Freed::
	.string "You smash the CRY MACHINE and open\n"
	.string "the cages. A LILLIPUP licks your\l"
	.string "hand!\p"
	.string "Upstairs, something fell with a\n"
	.string "soft thump.$"
	.string "{JPN}{JPN}なきごえマシンを　こわして　おりを　あけた。\n"
	.string "ヨーテリーが　てを　なめた！\p"
	.string "うえの　かいで　なにかが　おちる　おとが　した。$"
