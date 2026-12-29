Night_Spire_2F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Night_Spire_2F_OnTransition
	.byte 0

Night_Spire_2F_OnTransition::
	setvar VAR_0x8004, 5
	setvar VAR_0x8005, 5
	setvar VAR_0x8006, FLAG_TEMP_1
	special QoL_NightStage
	setflag FLAG_TEMP_4
	setflag FLAG_TEMP_5
	call_if_ge VAR_QOL_NIGHT, 6, Night_Spire_2F_Rest
	end

Night_Spire_2F_Rest::
	setvar VAR_0x8004, 6
	specialvar VAR_RESULT, QoL_NightTest
	goto_if_eq VAR_RESULT, TRUE, Night_Spire_2F_RestStay
	goto_if_set FLAG_QOL_NIGHT_CRESSELIA, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_5
	return

Night_Spire_2F_RestStay::
	goto_if_set FLAG_QOL_NIGHT_DARKRAI, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_4
	return

Night_Spire_2F_EventScript_Boy::
	lock
	msgbox Night_Spire_2F_Text_Boy, MSGBOX_DEFAULT
	playmoncry SPECIES_DARKRAI, CRY_MODE_WEAK
	waitmoncry
	msgbox Night_Spire_2F_Text_Shadow, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Night_Spire_2F_BoyNo
	closemessage
	playse SE_WARP_IN
	fadescreen FADE_TO_WHITE
	delay 40
	warpwhitefade MAP_NIGHT_DREAM, 22, 33
	waitstate
	release
	end

Night_Spire_2F_BoyNo::
	closemessage
	release
	end

Night_Spire_2F_Text_Boy::
	.string "A boy sits asleep on the stone, in\n"
	.string "a coat from another age. He hasn't\l"
	.string "aged a day.\p"
	.string "“...ninety-five...”$"
	.string "{JPN}{JPN}いしの　うえに　むかしの　コートを　きた\n"
	.string "おとこのこ。　すこしも　としを　とっていない。\p"
	.string "「‥95‥」$"

Night_Spire_2F_Text_Shadow::
	.string "The shadow over him raises an arm.\n"
	.string "It isn't attacking. It's holding\l"
	.string "something shut.\p"
	.string "For sixty years it has kept this\n"
	.string "dream from spilling out. It is so\l"
	.string "tired.\p"
	.string "It lowers its arm and looks at you.\n"
	.string "Step into the dream?$"
	.string "{JPN}{JPN}そばの　かげが　うでを　あげた。　おそって\n"
	.string "こない。　なにかを　おさえている。\p"
	.string "60ねんの　あいだ　この　ゆめが\n"
	.string "あふれないように。　もう　くたくただ。\p"
	.string "かげは　うでを　おろして　こちらを　みた。\n"
	.string "ゆめの　なかへ　はいる？$"

Night_Spire_2F_EventScript_Cresselia::
	lock
	faceplayer
	msgbox Night_Spire_2F_Text_Cresselia, MSGBOX_DEFAULT
	playmoncry SPECIES_CRESSELIA, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_CRESSELIA, 75
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, Night_Spire_2F_CresseliaCaught
	msgbox Night_Spire_2F_Text_CresseliaStays, MSGBOX_DEFAULT
	release
	end

Night_Spire_2F_CresseliaCaught::
	setflag FLAG_QOL_NIGHT_CRESSELIA
	setflag FLAG_TEMP_5
	removeobject LOCALID_NIGHT_TOP_CRESSELIA
	msgbox Night_Spire_2F_Text_CresseliaGone, MSGBOX_DEFAULT
	release
	end

Night_Spire_2F_Text_Cresselia::
	.string "Light pours in where the shadow\n"
	.string "stood.\p"
	.string "Something bright came down to see\n"
	.string "who finally woke the boy.$"
	.string "{JPN}{JPN}かげの　いた　ばしょに　ひかりが　さしこむ。\p"
	.string "だれが　おとこのこを　おこしたのか　みに\n"
	.string "きたようだ。$"

Night_Spire_2F_Text_CresseliaStays::
	.string "It folded its wings and waits in\n"
	.string "the light.$"
	.string "{JPN}{JPN}はねを　たたみ　ひかりの　なかで　まっている。$"

Night_Spire_2F_Text_CresseliaGone::
	.string "The light fades. Far below, in the\n"
	.string "fen, something dark stirs.$"
	.string "{JPN}{JPN}ひかりが　きえた。　したの　ぬまで　くろい\n"
	.string "なにかが　うごいた。$"

Night_Spire_2F_EventScript_Darkrai::
	lock
	faceplayer
	msgbox Night_Spire_2F_Text_Darkrai, MSGBOX_DEFAULT
	playmoncry SPECIES_DARKRAI, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_DARKRAI, 75
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, Night_Spire_2F_DarkraiCaught
	msgbox Night_Spire_2F_Text_DarkraiStays, MSGBOX_DEFAULT
	release
	end

Night_Spire_2F_DarkraiCaught::
	setflag FLAG_QOL_NIGHT_DARKRAI
	setflag FLAG_TEMP_4
	removeobject LOCALID_NIGHT_TOP_DARKRAI
	msgbox Night_Spire_2F_Text_DarkraiGone, MSGBOX_DEFAULT
	release
	end

Night_Spire_2F_Text_Darkrai::
	.string "The shadow still stands by the\n"
	.string "empty stone.\p"
	.string "Sixty years at one bedside. What\n"
	.string "does a guard do when the guarding\l"
	.string "is done? It looks at you as if you\l"
	.string "might know.$"
	.string "{JPN}{JPN}かげは　からっぽの　いしの　そばに　まだ　いる。\p"
	.string "60ねん　ずっと　そばに　いた。　まもりおわった\n"
	.string "ものは　どうすれば　いいのか。　こたえを\l"
	.string "まっているようだ。$"

Night_Spire_2F_Text_DarkraiStays::
	.string "It went back to its place by the\n"
	.string "stone.$"
	.string "{JPN}{JPN}いしの　そばへ　もどった。$"

Night_Spire_2F_Text_DarkraiGone::
	.string "The room is just a room now. Far\n"
	.string "below, moonlight gathers in the\l"
	.string "fen.$"
	.string "{JPN}{JPN}ただの　へやに　なった。　したの　ぬまに　つきの\n"
	.string "ひかりが　あつまっている。$"

Night_Spire_2F_Text_Echo0::
	.string "ONYX$"
	.string "{JPN}{JPN}オニキス$"

Night_Spire_2F_Text_Echo1::
	.string "VEGA$"
	.string "{JPN}{JPN}ベガ$"

Night_Spire_2F_Text_Echo2::
	.string "SEIJI$"
	.string "{JPN}{JPN}セイジ$"

Night_Spire_2F_Text_Echo3::
	.string "SIRIUS$"
	.string "{JPN}{JPN}シリウス$"

Night_Spire_2F_Text_Echo4::
	.string "WREN$"
	.string "{JPN}{JPN}レン$"

Night_Spire_2F_EventScript_Stone::
	lockall
	goto_if_lt VAR_QOL_NIGHT, 6, Night_Spire_2F_StoneNo
	message Night_Spire_2F_Text_Stone
	waitmessage
	call_if_defeated TRAINER_VEILED_ONYX, Night_Spire_2F_Push0
	call_if_defeated TRAINER_SKYRIFT_VEGA, Night_Spire_2F_Push1
	call_if_defeated TRAINER_SEIKA_CHAMPION_SEIJI, Night_Spire_2F_Push2
	call_if_defeated TRAINER_SKYRIFT_SIRIUS, Night_Spire_2F_Push3
	call_if_defeated TRAINER_NIGHT_WREN, Night_Spire_2F_Push4
	dynmultipush Night_Spire_2F_Text_StoneNo, 9
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, Night_Spire_2F_Echo0
	case 1, Night_Spire_2F_Echo1
	case 2, Night_Spire_2F_Echo2
	case 3, Night_Spire_2F_Echo3
	case 4, Night_Spire_2F_Echo4
Night_Spire_2F_StoneNo::
	closemessage
	releaseall
	end

Night_Spire_2F_Push0::
	dynmultipush Night_Spire_2F_Text_Echo0, 0
	return

Night_Spire_2F_Echo0::
	call Night_Spire_2F_LieDown
	trainerbattle_no_intro TRAINER_VEILED_ONYX, Night_Spire_2F_Text_EchoDefeat
	goto Night_Spire_2F_EchoDone

Night_Spire_2F_Push1::
	dynmultipush Night_Spire_2F_Text_Echo1, 1
	return

Night_Spire_2F_Echo1::
	call Night_Spire_2F_LieDown
	trainerbattle_no_intro TRAINER_SKYRIFT_VEGA, Night_Spire_2F_Text_EchoDefeat
	goto Night_Spire_2F_EchoDone

Night_Spire_2F_Push2::
	dynmultipush Night_Spire_2F_Text_Echo2, 2
	return

Night_Spire_2F_Echo2::
	call Night_Spire_2F_LieDown
	trainerbattle_no_intro TRAINER_SEIKA_CHAMPION_SEIJI, Night_Spire_2F_Text_EchoDefeat
	goto Night_Spire_2F_EchoDone

Night_Spire_2F_Push3::
	dynmultipush Night_Spire_2F_Text_Echo3, 3
	return

Night_Spire_2F_Echo3::
	call Night_Spire_2F_LieDown
	trainerbattle_no_intro TRAINER_SKYRIFT_SIRIUS, Night_Spire_2F_Text_EchoDefeat
	goto Night_Spire_2F_EchoDone

Night_Spire_2F_Push4::
	dynmultipush Night_Spire_2F_Text_Echo4, 4
	return

Night_Spire_2F_Echo4::
	call Night_Spire_2F_LieDown
	trainerbattle_no_intro TRAINER_NIGHT_WREN, Night_Spire_2F_Text_EchoDefeat
	goto Night_Spire_2F_EchoDone

Night_Spire_2F_LieDown::
	msgbox Night_Spire_2F_Text_LieDown, MSGBOX_DEFAULT
	closemessage
	special HealPlayerParty
	fadescreenswapbuffers FADE_TO_BLACK
	delay 40
	fadescreenswapbuffers FADE_FROM_BLACK
	return

Night_Spire_2F_EchoDone::
	special HealPlayerParty
	msgbox Night_Spire_2F_Text_EchoDone, MSGBOX_DEFAULT
	giveitem ITEM_EXP_CANDY_XL, 2
	giveitem ITEM_BOTTLE_CAP
	closemessage
	releaseall
	end

Night_Spire_2F_Text_Stone::
	.string "The dreaming stone is still warm.\n"
	.string "Whom will you dream about?$"
	.string "{JPN}{JPN}ゆめの　いしは　まだ　あたたかい。　だれの\n"
	.string "ゆめを　みる？$"

Night_Spire_2F_Text_StoneNo::
	.string "NOBODY$"
	.string "{JPN}{JPN}やめる$"

Night_Spire_2F_Text_LieDown::
	.string "You lie down. The stars go out, one\n"
	.string "by one...$"
	.string "{JPN}{JPN}よこに　なった。　ほしが　ひとつずつ\n"
	.string "きえていく‥$"

Night_Spire_2F_Text_EchoDefeat::
	.string "...and then you wake up.$"
	.string "{JPN}{JPN}‥そこで　めが　さめた。$"

Night_Spire_2F_Text_EchoDone::
	.string "You're rested, and there's\n"
	.string "something in your hand.$"
	.string "{JPN}{JPN}ぐっすり　ねむれた。　てに　なにか\n"
	.string "にぎっている。$"
