@ [QoL] The Level Coach: in every Pokémon Center. She trains Pokémon up to five
@ levels below your strongest, sells Exp. Candy, and changes the EXP speed and
@ matching trainers (also on the NES in your bedroom). Code: src/qol_leveling.c.

@ The GAME SETTINGS key item: the NES menu from your bedroom, anywhere.
QoL_EventScript_GameSettings::
	lockall
	setvar VAR_0x8009, 0
	goto PalletTown_PlayersHouse_2F_EventScript_NESMenu

QoL_EventScript_LevelCoach::
	lock
	faceplayer
	msgbox QoL_Text_CoachHello, MSGBOX_DEFAULT
	setvar VAR_0x8009, 0
QoL_EventScript_CoachMenu::
	message QoL_Text_CoachWhat
	waitmessage
	dynmultipush QoL_Text_CoachOptOne, 0
	dynmultipush QoL_Text_CoachOptTeam, 1
	dynmultipush QoL_Text_CoachOptCandy, 2
	call QoL_EventScript_PushExpSpeed
	call QoL_EventScript_PushMatch
	dynmultipush QoL_Text_CoachOptBye, 9
	dynmultistack 0, 0, FALSE, 6, FALSE, VAR_0x8009, DYN_MULTICHOICE_CB_NONE
	copyvar VAR_0x8009, VAR_RESULT
	switch VAR_RESULT
	case 0, QoL_EventScript_CoachOne
	case 1, QoL_EventScript_CoachTeam
	case 2, QoL_EventScript_CoachCandy
	case 7, QoL_EventScript_CoachExpSpeed
	case 8, QoL_EventScript_CoachMatch
	msgbox QoL_Text_CoachBye, MSGBOX_DEFAULT
	release
	end

QoL_EventScript_CoachOne::
	msgbox QoL_Text_CoachWhich, MSGBOX_DEFAULT
	special ChoosePartyMon
	waitstate
	special QoL_PainterCheck @ also finds Eggs and an empty choice
	goto_if_eq VAR_RESULT, 2, QoL_EventScript_CoachMenu
	special QoL_CoachCheck
	goto_if_eq VAR_RESULT, FALSE, QoL_EventScript_CoachNoNeed
	showmoneybox 0, 0
	bufferpartymonnick STR_VAR_1, VAR_0x8004 @ the money box uses STR_VAR_1 too
	msgbox QoL_Text_CoachPriceOne, MSGBOX_YESNO
	goto QoL_EventScript_CoachDeal

QoL_EventScript_CoachTeam::
	setvar VAR_0x8004, PARTY_SIZE
	special QoL_CoachCheck
	goto_if_eq VAR_RESULT, FALSE, QoL_EventScript_CoachNoNeed
	showmoneybox 0, 0
	msgbox QoL_Text_CoachPriceTeam, MSGBOX_YESNO
QoL_EventScript_CoachDeal::
	goto_if_eq VAR_RESULT, NO, QoL_EventScript_CoachNoDeal
	special QoL_CoachTrain
	goto_if_eq VAR_RESULT, FALSE, QoL_EventScript_CoachNoMoney
	updatemoneybox
	playse SE_SHOP
	waitse
	hidemoneybox
	closemessage
	fadescreen FADE_TO_BLACK
	playse SE_EXP
	delay 40
	fadescreen FADE_FROM_BLACK
	playfanfare MUS_LEVEL_UP
	message QoL_Text_CoachDone
	waitmessage
	waitfanfare
	waitbuttonpress
	msgbox QoL_Text_CoachTips, MSGBOX_DEFAULT
	goto QoL_EventScript_CoachMenu

QoL_EventScript_CoachNoDeal::
	hidemoneybox
	goto QoL_EventScript_CoachMenu

QoL_EventScript_CoachNoMoney::
	hidemoneybox
	msgbox QoL_Text_CoachNoMoney, MSGBOX_DEFAULT
	goto QoL_EventScript_CoachMenu

QoL_EventScript_CoachNoNeed::
	msgbox QoL_Text_CoachNoNeed, MSGBOX_DEFAULT
	goto QoL_EventScript_CoachMenu

QoL_EventScript_CoachCandy::
	closemessage
	pokemart QoL_LevelCoach_Items
	goto QoL_EventScript_CoachMenu

	.align 2
QoL_LevelCoach_Items::
	.2byte ITEM_EXP_CANDY_XS
	.2byte ITEM_EXP_CANDY_S
	.2byte ITEM_EXP_CANDY_M
	.2byte ITEM_EXP_CANDY_L
	.2byte ITEM_EXP_CANDY_XL
	.2byte ITEM_LUCKY_EGG
	.2byte ITEM_NONE
	.align 2

QoL_EventScript_CoachExpSpeed::
	call QoL_EventScript_NextExpSpeed
	goto QoL_EventScript_CoachMenu

QoL_EventScript_CoachMatch::
	call QoL_EventScript_NextMatch
	goto QoL_EventScript_CoachMenu

@ Shared with the NES: menu entries 7 and 8.
QoL_EventScript_PushExpSpeed::
	setvar VAR_0x8004, 0
	special QoL_LevelingGet
	goto_if_eq VAR_RESULT, 1, QoL_EventScript_PushExpX2
	goto_if_eq VAR_RESULT, 2, QoL_EventScript_PushExpX3
	dynmultipush QoL_Text_ExpNormal, 7
	return

QoL_EventScript_PushExpX2::
	dynmultipush QoL_Text_ExpX2, 7
	return

QoL_EventScript_PushExpX3::
	dynmultipush QoL_Text_ExpX3, 7
	return

QoL_EventScript_PushMatch::
	setvar VAR_0x8004, 1
	special QoL_LevelingGet
	goto_if_eq VAR_RESULT, 1, QoL_EventScript_PushMatchBosses
	goto_if_eq VAR_RESULT, 2, QoL_EventScript_PushMatchAll
	dynmultipush QoL_Text_MatchOff, 8
	return

QoL_EventScript_PushMatchBosses::
	dynmultipush QoL_Text_MatchBosses, 8
	return

QoL_EventScript_PushMatchAll::
	dynmultipush QoL_Text_MatchAll, 8
	return

QoL_EventScript_NextExpSpeed::
	setvar VAR_0x8004, 0
	special QoL_LevelingNext
	goto_if_ne VAR_RESULT, 1, Common_EventScript_NopReturn
	msgbox QoL_Text_ExpExplain, MSGBOX_DEFAULT
	return

QoL_EventScript_NextMatch::
	setvar VAR_0x8004, 1
	special QoL_LevelingNext
	goto_if_ne VAR_RESULT, 1, Common_EventScript_NopReturn
	msgbox QoL_Text_MatchExplain, MSGBOX_DEFAULT
	return

QoL_Text_CoachHello::
	.string "I'm the LEVEL COACH!\n"
	.string "Nobody gets left behind on my team.$"
	.string "{JPN}{JPN}わたしは　レベルコーチ！\n"
	.string "だれも　おいていかないよ！$"

QoL_Text_CoachWhat::
	.string "What are we working on?$"
	.string "{JPN}{JPN}なにを　する？$"

QoL_Text_CoachOptOne::
	.string "TRAIN ONE$"
	.string "{JPN}{JPN}1ぴき　きたえる$"

QoL_Text_CoachOptTeam::
	.string "TRAIN THE TEAM$"
	.string "{JPN}{JPN}みんな　きたえる$"

QoL_Text_CoachOptCandy::
	.string "BUY EXP. CANDY$"
	.string "{JPN}{JPN}けいけんアメを　かう$"

QoL_Text_CoachOptBye::
	.string "NOTHING$"
	.string "{JPN}{JPN}やめておく$"

QoL_Text_CoachWhich::
	.string "I'll train it to five levels below\n"
	.string "your strongest POKéMON. Who's up?$"
	.string "{JPN}{JPN}いちばん　つよい　ポケモンの　5レベル\n"
	.string "したまで　きたえるよ。　どのこにする？$"

QoL_Text_CoachPriceOne::
	.string "Up to Lv. {STR_VAR_2} for {STR_VAR_1}.\n"
	.string "That's ¥{STR_VAR_3}. Ready?$"
	.string "{JPN}{JPN}{STR_VAR_1}を　レベル{STR_VAR_2}まで。\n"
	.string "{STR_VAR_3}えんだよ。　いいかい？$"

QoL_Text_CoachPriceTeam::
	.string "Everybody up to Lv. {STR_VAR_2}!\n"
	.string "That's ¥{STR_VAR_3}. Ready?$"
	.string "{JPN}{JPN}みんなを　レベル{STR_VAR_2}まで！\n"
	.string "{STR_VAR_3}えんだよ。　いいかい？$"

QoL_Text_CoachDone::
	.string "One, two, one, two...\n"
	.string "Training complete: Lv. {STR_VAR_2}!$"
	.string "{JPN}{JPN}いち　に　いち　に‥\n"
	.string "レベル{STR_VAR_2}に　なった！$"

QoL_Text_CoachTips::
	.string "If it can evolve, it will the next\n"
	.string "time it levels up.\p"
	.string "And it can pick up the moves it\n"
	.string "missed from its SUMMARY.$"
	.string "{JPN}{JPN}しんかは　つぎに　レベルが　あがった\n"
	.string "ときに　するよ。\p"
	.string "おぼえそこねた　わざは　つよさを　みる\n"
	.string "がめんで　おもいだせるよ。$"

QoL_Text_CoachNoMoney::
	.string "You're a little short. Win a few\n"
	.string "battles and come back!$"
	.string "{JPN}{JPN}おかねが　たりないね。\n"
	.string "しょうぶに　かってから　おいで！$"

QoL_Text_CoachNoNeed::
	.string "No need! Everyone I'd train is\n"
	.string "already at Lv. {STR_VAR_2} or higher.$"
	.string "{JPN}{JPN}もう　レベル{STR_VAR_2}いじょうだね。\n"
	.string "ひつよう　ないよ！$"

QoL_Text_CoachBye::
	.string "Keep moving!$"
	.string "{JPN}{JPN}がんばって！$"

QoL_Text_ExpNormal::
	.string "EXP SPEED: x1$"
	.string "{JPN}{JPN}けいけんち:1ばい$"

QoL_Text_ExpX2::
	.string "EXP SPEED: x2$"
	.string "{JPN}{JPN}けいけんち:2ばい$"

QoL_Text_ExpX3::
	.string "EXP SPEED: x3$"
	.string "{JPN}{JPN}けいけんち:3ばい$"

QoL_Text_ExpExplain::
	.string "Battles now give double EXP. Pick it\n"
	.string "again for triple, then normal.$"
	.string "{JPN}{JPN}もらえる　けいけんちが　2ばいに　なった。\n"
	.string "もういちど　えらぶと　3ばい　つぎは　1ばい。$"

QoL_Text_MatchOff::
	.string "MATCH LEVEL: OFF$"
	.string "{JPN}{JPN}レベルあわせ:オフ$"

QoL_Text_MatchBosses::
	.string "MATCH LEVEL: BOSSES$"
	.string "{JPN}{JPN}レベルあわせ:ボス$"

QoL_Text_MatchAll::
	.string "MATCH LEVEL: ALL$"
	.string "{JPN}{JPN}レベルあわせ:みんな$"

QoL_Text_MatchExplain::
	.string "GYM LEADERS and other bosses now\n"
	.string "rise to your strongest level.\p"
	.string "They never get weaker. Pick it again\n"
	.string "to include every TRAINER, then OFF.$"
	.string "{JPN}{JPN}ジムリーダーや　ボスが　いちばん　つよい\n"
	.string "ポケモンの　レベルに　あわせてくる。\p"
	.string "よわくは　ならない。　もういちど　えらぶと\n"
	.string "すべての　トレーナー　つぎは　オフ。$"
