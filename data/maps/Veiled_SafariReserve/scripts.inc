Veiled_SafariReserve_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Veiled_SafariReserve_OnTransition
	.byte 0

Veiled_SafariReserve_EventScript_Mon0::
	setvar VAR_TEMP_1, 0
	setvar VAR_TEMP_3, 1
	goto Veiled_SafariReserve_Mon

Veiled_SafariReserve_EventScript_Mon1::
	setvar VAR_TEMP_1, 1
	setvar VAR_TEMP_3, 2
	goto Veiled_SafariReserve_Mon

Veiled_SafariReserve_EventScript_Mon2::
	setvar VAR_TEMP_1, 2
	setvar VAR_TEMP_3, 3
	goto Veiled_SafariReserve_Mon

Veiled_SafariReserve_EventScript_Mon3::
	setvar VAR_TEMP_1, 3
	setvar VAR_TEMP_3, 4
	goto Veiled_SafariReserve_Mon

Veiled_SafariReserve_EventScript_Mon4::
	setvar VAR_TEMP_1, 4
	setvar VAR_TEMP_3, 5
	goto Veiled_SafariReserve_Mon

Veiled_SafariReserve_EventScript_Mon5::
	setvar VAR_TEMP_1, 5
	setvar VAR_TEMP_3, 6
	goto Veiled_SafariReserve_Mon

Veiled_SafariReserve_EventScript_Mon6::
	setvar VAR_TEMP_1, 6
	setvar VAR_TEMP_3, 7
	goto Veiled_SafariReserve_Mon

Veiled_SafariReserve_EventScript_Mon7::
	setvar VAR_TEMP_1, 7
	setvar VAR_TEMP_3, 8
	goto Veiled_SafariReserve_Mon

Veiled_SafariReserve_EventScript_Mon8::
	setvar VAR_TEMP_1, 8
	setvar VAR_TEMP_3, 9
	goto Veiled_SafariReserve_Mon

Veiled_SafariReserve_EventScript_Mon9::
	setvar VAR_TEMP_1, 9
	setvar VAR_TEMP_3, 10
	goto Veiled_SafariReserve_Mon

Veiled_SafariReserve_EventScript_Mon10::
	setvar VAR_TEMP_1, 10
	setvar VAR_TEMP_3, 11
	goto Veiled_SafariReserve_Mon

Veiled_SafariReserve_EventScript_Mon11::
	setvar VAR_TEMP_1, 11
	setvar VAR_TEMP_3, 12
	goto Veiled_SafariReserve_Mon

Veiled_SafariReserve_OnTransition::
	special QoL_SafariFill
	call_if_ge VAR_QOL_UMBRA, 1, Veiled_SafariReserve_Safe
	end

Veiled_SafariReserve_Safe::
	setflag FLAG_TEMP_E
	return

Veiled_SafariReserve_Mon::
	lock
	copyvar VAR_0x8004, VAR_TEMP_1
	special QoL_SafariLook
	playmoncry VAR_0x8005, CRY_MODE_NORMAL
Veiled_SafariReserve_MonAsk::
	copyvar VAR_0x8004, VAR_TEMP_1
	special QoL_SafariLook
	switch VAR_0x8006
	case 0, Veiled_SafariReserve_MonNervous
	case 1, Veiled_SafariReserve_MonWary
	message Veiled_SafariReserve_Text_MonCalm
	goto Veiled_SafariReserve_MonMenu
Veiled_SafariReserve_MonNervous::
	message Veiled_SafariReserve_Text_MonNervous
	goto Veiled_SafariReserve_MonMenu
Veiled_SafariReserve_MonWary::
	message Veiled_SafariReserve_Text_MonWary
Veiled_SafariReserve_MonMenu::
	waitmessage
	dynmultipush Veiled_SafariReserve_Text_ThrowBall, 2
	dynmultipush Veiled_SafariReserve_Text_Bait, 0
	dynmultipush Veiled_SafariReserve_Text_Sneak, 1
	dynmultipush Veiled_SafariReserve_Text_BackOff, 9
	dynmultistack 0, 0, FALSE, 4, FALSE, 2, DYN_MULTICHOICE_CB_NONE
	goto_if_gt VAR_RESULT, 2, Veiled_SafariReserve_MonLeave
	copyvar VAR_TEMP_2, VAR_RESULT
	copyvar VAR_0x8004, VAR_TEMP_1
	copyvar VAR_0x8005, VAR_TEMP_2
	special QoL_SafariAct
	copyvar VAR_TEMP_4, VAR_RESULT
	copyvar VAR_0x8004, VAR_TEMP_1
	special QoL_SafariLook
	goto_if_eq VAR_TEMP_4, 3, Veiled_SafariReserve_MonNone
	call_if_eq VAR_TEMP_2, 2, Veiled_SafariReserve_MonThrow
	switch VAR_TEMP_4
	case 2, Veiled_SafariReserve_MonRan
	case 4, Veiled_SafariReserve_MonCaught
	case 5, Veiled_SafariReserve_MonNoRoom
	case 6, Veiled_SafariReserve_MonFree
	goto_if_eq VAR_TEMP_2, 1, Veiled_SafariReserve_MonSneaked
	msgbox Veiled_SafariReserve_Text_Ate, MSGBOX_DEFAULT
	goto Veiled_SafariReserve_MonAsk

Veiled_SafariReserve_MonSneaked::
	msgbox Veiled_SafariReserve_Text_Sneaked, MSGBOX_DEFAULT
	goto Veiled_SafariReserve_MonAsk

Veiled_SafariReserve_MonThrow::
	closemessage
	playse SE_BALL_THROW
	delay 30
	playse SE_BALL
	delay 40
	playse SE_BALL
	delay 40
	return

Veiled_SafariReserve_MonFree::
	msgbox Veiled_SafariReserve_Text_Free, MSGBOX_DEFAULT
	goto Veiled_SafariReserve_MonAsk

Veiled_SafariReserve_MonRan::
	playse SE_FLEE
	msgbox Veiled_SafariReserve_Text_Ran, MSGBOX_DEFAULT
	goto Veiled_SafariReserve_MonGone

Veiled_SafariReserve_MonCaught::
	playfanfare MUS_RG_CAUGHT_INTRO
	message Veiled_SafariReserve_Text_Caught
	waitmessage
	waitfanfare
	waitbuttonpress
Veiled_SafariReserve_MonGone::
	closemessage
	removeobject VAR_TEMP_3
	release
	end

Veiled_SafariReserve_MonNone::
	msgbox Veiled_SafariReserve_Text_None, MSGBOX_DEFAULT
	release
	end

Veiled_SafariReserve_MonNoRoom::
	msgbox Veiled_SafariReserve_Text_NoRoom, MSGBOX_DEFAULT
Veiled_SafariReserve_MonLeave::
	closemessage
	release
	end

Veiled_SafariReserve_Text_MonCalm::
	.string "{STR_VAR_1} is relaxed.\n"
	.string "BALLS {STR_VAR_2}  BAIT {STR_VAR_3}$"
	.string "{JPN}{JPN}{STR_VAR_1}は　のんびりしている。\n"
	.string "ボール{STR_VAR_2}\l"
	.string "エサ{STR_VAR_3}$"

Veiled_SafariReserve_Text_MonWary::
	.string "{STR_VAR_1} is watching you.\n"
	.string "BALLS {STR_VAR_2}  BAIT {STR_VAR_3}$"
	.string "{JPN}{JPN}{STR_VAR_1}が　こちらを　みている。\n"
	.string "ボール{STR_VAR_2}\l"
	.string "エサ{STR_VAR_3}$"

Veiled_SafariReserve_Text_MonNervous::
	.string "{STR_VAR_1} is about to bolt!\n"
	.string "BALLS {STR_VAR_2}  BAIT {STR_VAR_3}$"
	.string "{JPN}{JPN}{STR_VAR_1}は　いまにも　にげそうだ！\n"
	.string "ボール{STR_VAR_2}\l"
	.string "エサ{STR_VAR_3}$"

Veiled_SafariReserve_Text_ThrowBall::
	.string "SAFARI BALL$"
	.string "{JPN}{JPN}サファリボール$"

Veiled_SafariReserve_Text_Bait::
	.string "TOSS BAIT$"
	.string "{JPN}{JPN}エサを　なげる$"

Veiled_SafariReserve_Text_Sneak::
	.string "SNEAK CLOSER$"
	.string "{JPN}{JPN}しのびよる$"

Veiled_SafariReserve_Text_BackOff::
	.string "BACK OFF$"
	.string "{JPN}{JPN}はなれる$"

Veiled_SafariReserve_Text_Ate::
	.string "{STR_VAR_1} munched the bait\n"
	.string "and calmed down.$"
	.string "{JPN}{JPN}{STR_VAR_1}は　エサを　たべて\n"
	.string "おちついた。$"

Veiled_SafariReserve_Text_Sneaked::
	.string "You crept closer to {STR_VAR_1}.\n"
	.string "Easy does it...$"
	.string "{JPN}{JPN}{STR_VAR_1}に　そっと　ちかづいた‥$"

Veiled_SafariReserve_Text_Free::
	.string "{STR_VAR_1} broke free!$"
	.string "{JPN}{JPN}{STR_VAR_1}が　ボールから\n"
	.string "でてしまった！$"

Veiled_SafariReserve_Text_Ran::
	.string "{STR_VAR_1} ran away!$"
	.string "{JPN}{JPN}{STR_VAR_1}は　にげだした！$"

Veiled_SafariReserve_Text_Caught::
	.string "Gotcha! {STR_VAR_1} was caught!$"
	.string "{JPN}{JPN}やったー！\n{STR_VAR_1}を　つかまえた！$"

Veiled_SafariReserve_Text_None::
	.string "You're out of those! The RANGER by\n"
	.string "the entrance has more.$"
	.string "{JPN}{JPN}もう　のこっていない！　いりぐちの\n"
	.string "レンジャーから　もらおう。$"

Veiled_SafariReserve_Text_NoRoom::
	.string "You have no room for it!$"
	.string "{JPN}{JPN}もう　もてない！$"

Veiled_SafariReserve_EventScript_Ranger::
	lock
	faceplayer
	showmoneybox 0, 0
	msgbox Veiled_SafariReserve_Text_Ranger, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Veiled_SafariReserve_RangerTips
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, Veiled_SafariReserve_RangerPoor
	removemoney 3000
	updatemoneybox
	playse SE_SHOP
	special QoL_SafariSupplies
	msgbox Veiled_SafariReserve_Text_RangerDone, MSGBOX_DEFAULT
Veiled_SafariReserve_RangerTips::
	hidemoneybox
	msgbox Veiled_SafariReserve_Text_RangerTips, MSGBOX_DEFAULT
	release
	end

Veiled_SafariReserve_RangerPoor::
	hidemoneybox
	msgbox Veiled_SafariReserve_Text_RangerPoor, MSGBOX_DEFAULT
	release
	end

Veiled_SafariReserve_Text_Ranger::
	.string "Welcome to the SAFARI RESERVE! No\n"
	.string "battles here, just patience.\p"
	.string "15 SAFARI BALLS and 10 BAIT for\n"
	.string "¥3,000?$"
	.string "{JPN}{JPN}サファリほごくへ　ようこそ！　ここでは\n"
	.string "たたかわずに　つかまえます。\p"
	.string "ボール15こと　エサ10こで　3000えん。\n"
	.string "いかがですか？$"

Veiled_SafariReserve_Text_RangerDone::
	.string "Here you are. This fills your bag\n"
	.string "back up to 15 and 10.$"
	.string "{JPN}{JPN}どうぞ！　ボール15こ　エサ10こに\n"
	.string "なりました。$"

Veiled_SafariReserve_Text_RangerTips::
	.string "Never run near them! Sneak close,\n"
	.string "toss BAIT if they get nervous,\l"
	.string "then throw.\p"
	.string "Six habitats, and new POKéMON each\n"
	.string "time you come in.$"
	.string "{JPN}{JPN}ちかくで　はしっては　だめ！　しのびよって\n"
	.string "こわがったら　エサを　あげて　それから\l"
	.string "ボールです。\p"
	.string "6つの　すみかが　あり　くるたびに　ちがう\n"
	.string "ポケモンに　あえますよ。$"

Veiled_SafariReserve_Text_RangerPoor::
	.string "You're a little short, I'm afraid.$"
	.string "{JPN}{JPN}おかねが　たりないようです。$"

Veiled_SafariReserve_EventScript_SignGate::
	msgbox Veiled_SafariReserve_Text_SignGate, MSGBOX_SIGN
	end

Veiled_SafariReserve_Text_SignGate::
	.string "SAFARI RESERVE\n"
	.string "Walk softly.$"
	.string "{JPN}{JPN}サファリほごく\n"
	.string "しずかに　あるこう$"

Veiled_SafariReserve_EventScript_SignMeadow::
	msgbox Veiled_SafariReserve_Text_SignMeadow, MSGBOX_SIGN
	end

Veiled_SafariReserve_Text_SignMeadow::
	.string "NORTH: MEADOW$"
	.string "{JPN}{JPN}きた:　そうげん$"

Veiled_SafariReserve_EventScript_SignForest::
	msgbox Veiled_SafariReserve_Text_SignForest, MSGBOX_SIGN
	end

Veiled_SafariReserve_Text_SignForest::
	.string "NORTH: FOREST$"
	.string "{JPN}{JPN}きた:　もり$"

Veiled_SafariReserve_EventScript_SignPond::
	msgbox Veiled_SafariReserve_Text_SignPond, MSGBOX_SIGN
	end

Veiled_SafariReserve_Text_SignPond::
	.string "NORTH: POND$"
	.string "{JPN}{JPN}きた:　いけ$"

Veiled_SafariReserve_EventScript_SignShore::
	msgbox Veiled_SafariReserve_Text_SignShore, MSGBOX_SIGN
	end

Veiled_SafariReserve_Text_SignShore::
	.string "SOUTH: SHORE$"
	.string "{JPN}{JPN}みなみ:　はまべ$"

Veiled_SafariReserve_EventScript_SignRocks::
	msgbox Veiled_SafariReserve_Text_SignRocks, MSGBOX_SIGN
	end

Veiled_SafariReserve_Text_SignRocks::
	.string "SOUTH: ROCKS$"
	.string "{JPN}{JPN}みなみ:　いわば$"

Veiled_SafariReserve_EventScript_SignGarden::
	msgbox Veiled_SafariReserve_Text_SignGarden, MSGBOX_SIGN
	end

Veiled_SafariReserve_Text_SignGarden::
	.string "SOUTH: GARDEN$"
	.string "{JPN}{JPN}みなみ:　はなぞの$"

Veiled_SafariReserve_EventScript_Item::
	finditem ITEM_LEAF_STONE
	end

Veiled_SafariReserve_EventScript_Grunt1::
	trainerbattle_single TRAINER_VEILED_SAFARI_GRUNT_1, Veiled_SafariReserve_Text_Grunt1Intro, Veiled_SafariReserve_Text_Grunt1Defeat
	msgbox Veiled_SafariReserve_Text_Grunt1Post, MSGBOX_AUTOCLOSE
	end

Veiled_SafariReserve_Text_Grunt1Intro::
	.string "Hey! This patch of the RESERVE\n"
	.string "belongs to TEAM UMBRA now!$"
	.string "{JPN}{JPN}おい！　ここは　アンブラだんの　ばしょだ！$"

Veiled_SafariReserve_Text_Grunt1Defeat::
	.string "The shadows were on my side...$"
	.string "{JPN}{JPN}かげは　みかたの　はずなのに‥$"

Veiled_SafariReserve_Text_Grunt1Post::
	.string "We don't catch POKéMON. We call\n"
	.string "them, and they come. All of them.$"
	.string "{JPN}{JPN}つかまえるんじゃない。　よべば　くるんだよ。\n"
	.string "ぜんぶな。$"

Veiled_SafariReserve_EventScript_Grunt2::
	trainerbattle_single TRAINER_VEILED_SAFARI_GRUNT_2, Veiled_SafariReserve_Text_Grunt2Intro, Veiled_SafariReserve_Text_Grunt2Defeat
	msgbox Veiled_SafariReserve_Text_Grunt2Post, MSGBOX_AUTOCLOSE
	end

Veiled_SafariReserve_Text_Grunt2Intro::
	.string "Hands off the LURE ENGINE! Do you\n"
	.string "know what it cost?$"
	.string "{JPN}{JPN}ルアーエンジンに　さわらないで！　いくらしたと\n"
	.string "おもってるの？$"

Veiled_SafariReserve_Text_Grunt2Defeat::
	.string "My bonus!$"
	.string "{JPN}{JPN}ボーナスが！$"

Veiled_SafariReserve_Text_Grunt2Post::
	.string "SLATE has a second one running in\n"
	.string "the old manor. Oh. Forget that.$"
	.string "{JPN}{JPN}スレートさまが　ふるい　やしきで　もうひとつ‥\n"
	.string "あっ　わすれて。$"

Veiled_SafariReserve_EventScript_Engine::
	lock
	goto_if_not_defeated TRAINER_VEILED_SAFARI_GRUNT_1, Veiled_SafariReserve_EngineBusy
	goto_if_not_defeated TRAINER_VEILED_SAFARI_GRUNT_2, Veiled_SafariReserve_EngineBusy
	msgbox Veiled_SafariReserve_Text_Engine, MSGBOX_DEFAULT
	closemessage
	playse SE_PC_OFF
	fadescreen FADE_TO_BLACK
	setvar VAR_QOL_UMBRA, 1
	setflag FLAG_TEMP_E
	removeobject LOCALID_VEILED_ENGINE
	removeobject LOCALID_VEILED_GRUNT_1
	removeobject LOCALID_VEILED_GRUNT_2
	fadescreen FADE_FROM_BLACK
	msgbox Veiled_SafariReserve_Text_EngineOff, MSGBOX_DEFAULT
	release
	end

Veiled_SafariReserve_EngineBusy::
	msgbox Veiled_SafariReserve_Text_EngineBusy, MSGBOX_DEFAULT
	release
	end

Veiled_SafariReserve_Text_EngineBusy::
	.string "A machine hums with violet light.\n"
	.string "The people guarding it glare at\l"
	.string "you.$"
	.string "{JPN}{JPN}きかいが　むらさきに　ひかっている。　みはりが\n"
	.string "にらんでいる。$"

Veiled_SafariReserve_Text_Engine::
	.string "The LURE ENGINE hums. A label says\n"
	.string "“SWARM CALLER, MARK II. FUEL: RIFT\l"
	.string "DEN CRYSTAL.”\p"
	.string "So this is what makes POKéMON\n"
	.string "swarm! You pull out its crystal.$"
	.string "{JPN}{JPN}ルアーエンジンの　ラベル:\n"
	.string "「たいりょうはっせい　2ごうき。　ねんりょう:\l"
	.string "さけめの　けっしょう」\p"
	.string "これが　たいりょうはっせいの　げんいんだ！\n"
	.string "けっしょうを　ひきぬいた。$"

Veiled_SafariReserve_Text_EngineOff::
	.string "The humming stopped. The grunts\n"
	.string "ran off toward town.\p"
	.string "A page on the ground reads: “CRY\n"
	.string "MACHINE SET UP IN MANOR. NOBODY\l"
	.string "WILL COME LOOKING. - SLATE”$"
	.string "{JPN}{JPN}おとが　とまった。　したっぱは　まちへ\n"
	.string "にげていった。\p"
	.string "おちていた　メモ:\n"
	.string "「やしきに　なきごえ　マシンを　せっち。　だれも\l"
	.string "こない。　スレート」$"
