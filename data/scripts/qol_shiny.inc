@ [QoL] The Shiny Painter: in every Pokémon Center. She paints a party Pokémon shiny (the first one is free, so your
@ starter can shine from the start), washes the shine off again for free,
@ and sells the SHINY CHARM. See HACK_NOTES.md, "Shiny hunting".

	.set QOL_SHINY_PAINT_PRICE, 10000
	.set QOL_SHINY_CHARM_PRICE, 30000

QoL_EventScript_ShinyPainter::
	lock
	faceplayer
	msgbox QoL_Text_PainterHello, MSGBOX_DEFAULT
QoL_EventScript_PainterMenu::
	message QoL_Text_PainterWhat
	waitmessage
	dynmultipush QoL_Text_PainterOptPaint, 0
	call QoL_EventScript_PainterPushCharm
	dynmultipush QoL_Text_PainterOptBye, 2
	dynmultistack 0, 0, FALSE, 3, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, QoL_EventScript_PainterPaint
	case 1, QoL_EventScript_PainterCharm
QoL_EventScript_PainterBye::
	msgbox QoL_Text_PainterBye, MSGBOX_DEFAULT
	release
	end

QoL_EventScript_PainterPushCharm::
	checkitem ITEM_SHINY_CHARM
	goto_if_eq VAR_RESULT, TRUE, Common_EventScript_NopReturn
	dynmultipush QoL_Text_PainterOptCharm, 1
	return

QoL_EventScript_PainterPaint::
	msgbox QoL_Text_PainterWhich, MSGBOX_DEFAULT
	special ChoosePartyMon
	waitstate
	special QoL_PainterCheck
	goto_if_eq VAR_RESULT, 2, QoL_EventScript_PainterMenu
	goto_if_eq VAR_RESULT, 1, QoL_EventScript_PainterWash
	goto_if_unset FLAG_QOL_SHINY_FREE_PAINT, QoL_EventScript_PainterFree
	showmoneybox 0, 0
	msgbox QoL_Text_PainterPrice, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, QoL_EventScript_PainterNoDeal
	checkmoney QOL_SHINY_PAINT_PRICE
	goto_if_eq VAR_RESULT, FALSE, QoL_EventScript_PainterNoMoney
	removemoney QOL_SHINY_PAINT_PRICE
	updatemoneybox
	playse SE_SHOP
	waitse
	hidemoneybox
	goto QoL_EventScript_PainterDoPaint

QoL_EventScript_PainterFree::
	msgbox QoL_Text_PainterFree, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, QoL_EventScript_PainterMenu
	setflag FLAG_QOL_SHINY_FREE_PAINT
QoL_EventScript_PainterDoPaint::
	msgbox QoL_Text_PainterWork, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_WHITE
	setvar VAR_0x8005, TRUE
	special QoL_PainterSet
	updatefollowingmon
	delay 20
	fadescreen FADE_FROM_WHITE
	playse SE_SHINY
	waitse
	msgbox QoL_Text_PainterDone, MSGBOX_DEFAULT
	goto QoL_EventScript_PainterMenu

QoL_EventScript_PainterWash::
	msgbox QoL_Text_PainterAlready, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, QoL_EventScript_PainterMenu
	closemessage
	fadescreen FADE_TO_BLACK
	setvar VAR_0x8005, FALSE
	special QoL_PainterSet
	updatefollowingmon
	delay 20
	fadescreen FADE_FROM_BLACK
	msgbox QoL_Text_PainterWashed, MSGBOX_DEFAULT
	goto QoL_EventScript_PainterMenu

QoL_EventScript_PainterNoDeal::
	hidemoneybox
	goto QoL_EventScript_PainterMenu

QoL_EventScript_PainterNoMoney::
	hidemoneybox
	msgbox QoL_Text_PainterNoMoney, MSGBOX_DEFAULT
	goto QoL_EventScript_PainterMenu

QoL_EventScript_PainterCharm::
	showmoneybox 0, 0
	msgbox QoL_Text_PainterCharmPrice, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, QoL_EventScript_PainterNoDeal
	checkmoney QOL_SHINY_CHARM_PRICE
	goto_if_eq VAR_RESULT, FALSE, QoL_EventScript_PainterNoMoney
	removemoney QOL_SHINY_CHARM_PRICE
	updatemoneybox
	playse SE_SHOP
	waitse
	hidemoneybox
	giveitem ITEM_SHINY_CHARM
	msgbox QoL_Text_PainterCharmInfo, MSGBOX_DEFAULT
	goto QoL_EventScript_PainterMenu

QoL_Text_PainterHello::
	.string "Ah, a customer! I'm the SHINY\n"
	.string "PAINTER.\p"
	.string "My star-dust paint makes any\n"
	.string "POKéMON shine like a shiny one.$"
	.string "{JPN}{JPN}おや　おきゃくさん！　わたしは　いろちがい\n"
	.string "ペインター。\p"
	.string "ほしの　こなの　えのぐで　どんな　ポケモンも\n"
	.string "いろちがいみたいに　かがやかせて　あげるわ。$"

QoL_Text_PainterWhat::
	.string "What can I do for you?$"
	.string "{JPN}{JPN}なにに　する？$"

QoL_Text_PainterOptPaint::
	.string "PAINT A POKéMON$"
	.string "{JPN}{JPN}ポケモンを　ぬる$"

QoL_Text_PainterOptCharm::
	.string "SHINY CHARM$"
	.string "{JPN}{JPN}ひかるおまもり$"

QoL_Text_PainterOptBye::
	.string "NO THANKS$"
	.string "{JPN}{JPN}やめておく$"

QoL_Text_PainterWhich::
	.string "Which POKéMON shall I paint?$"
	.string "{JPN}{JPN}どの　ポケモンを　ぬる？$"

QoL_Text_PainterFree::
	.string "Your first one is on the house!\n"
	.string "Paint {STR_VAR_1}?$"
	.string "{JPN}{JPN}さいしょの　1ぴきは　ただよ！\n"
	.string "{STR_VAR_1}を　ぬる？$"

QoL_Text_PainterPrice::
	.string "That will be ¥10,000 to paint\n"
	.string "{STR_VAR_1}. All right?$"
	.string "{JPN}{JPN}{STR_VAR_1}を　ぬるのは\n"
	.string "10000えんよ。\l"
	.string "いい？$"

QoL_Text_PainterWork::
	.string "Hold still, {STR_VAR_1}…\n"
	.string "A little star dust here…$"
	.string "{JPN}{JPN}{STR_VAR_1}　じっとしてて‥\n"
	.string "ほしの　こなを　ちょっと‥$"

QoL_Text_PainterDone::
	.string "There! {STR_VAR_1} is shiny now.\n"
	.string "It suits it!$"
	.string "{JPN}{JPN}できた！　{STR_VAR_1}は　いろちがいに\n"
	.string "なったわ。\l"
	.string "よく　にあってる！$"

QoL_Text_PainterAlready::
	.string "{STR_VAR_1} already shines!\p"
	.string "Shall I wash the shine off?\n"
	.string "That one's free.$"
	.string "{JPN}{JPN}{STR_VAR_1}は　もう　かがやいてるわ！\p"
	.string "かがやきを　あらいおとす？\n"
	.string "それは　ただで　いいわよ。$"

QoL_Text_PainterWashed::
	.string "All washed. {STR_VAR_1} looks just\n"
	.string "like it used to.$"
	.string "{JPN}{JPN}あらいおわったわ。　{STR_VAR_1}は\n"
	.string "もとどおりよ。$"

QoL_Text_PainterNoMoney::
	.string "Oh dear, you don't have enough\n"
	.string "money.$"
	.string "{JPN}{JPN}あら　おかねが　たりないみたい。$"

QoL_Text_PainterCharmPrice::
	.string "The SHINY CHARM makes shiny\n"
	.string "POKéMON easier to find in the wild.\p"
	.string "It's ¥30,000. Would you like it?$"
	.string "{JPN}{JPN}ひかるおまもりが　あると　やせいの　いろちがいに\n"
	.string "であいやすく　なるの。\p"
	.string "30000えんよ。　かう？$"

QoL_Text_PainterCharmInfo::
	.string "Keep it in your BAG and shiny\n"
	.string "POKéMON will turn up more often.$"
	.string "{JPN}{JPN}バッグに　いれて　おけば　いろちがいの\n"
	.string "ポケモンが　よく　でてくるわ。$"

QoL_Text_PainterBye::
	.string "Come back when you want some\n"
	.string "sparkle!$"
	.string "{JPN}{JPN}かがやきが　ほしく　なったら　また　きてね！$"

@ [QoL] The Star Collector, by the museum in Pewter City: counts the kinds of
@ shiny POKéMON you have (party and Boxes) and gives a prize at 1, 3, 6, 10
@ and 15 kinds (QoL_CountShinyKinds in src/qol_shiny.c).
QoL_EventScript_StarCollector::
	lock
	faceplayer
	goto_if_set FLAG_QOL_STAR_PRIZE_1, QoL_EventScript_StarCollectorCount
	msgbox QoL_Text_StarHello, MSGBOX_DEFAULT
QoL_EventScript_StarCollectorCount::
	special QoL_CountShinyKinds
	copyvar VAR_TEMP_1, VAR_RESULT
	goto_if_eq VAR_TEMP_1, 0, QoL_EventScript_StarNone
	msgbox QoL_Text_StarCount, MSGBOX_DEFAULT
	call_if_unset FLAG_QOL_STAR_PRIZE_1, QoL_EventScript_StarPrize1
	call_if_unset FLAG_QOL_STAR_PRIZE_3, QoL_EventScript_StarPrize3
	call_if_unset FLAG_QOL_STAR_PRIZE_6, QoL_EventScript_StarPrize6
	call_if_unset FLAG_QOL_STAR_PRIZE_10, QoL_EventScript_StarPrize10
	call_if_unset FLAG_QOL_STAR_PRIZE_15, QoL_EventScript_StarPrize15
	goto_if_set FLAG_QOL_STAR_PRIZE_15, QoL_EventScript_StarAll
	setvar VAR_0x8004, 1
	call_if_set FLAG_QOL_STAR_PRIZE_1, QoL_EventScript_StarNext3
	call_if_set FLAG_QOL_STAR_PRIZE_3, QoL_EventScript_StarNext6
	call_if_set FLAG_QOL_STAR_PRIZE_6, QoL_EventScript_StarNext10
	call_if_set FLAG_QOL_STAR_PRIZE_10, QoL_EventScript_StarNext15
	buffernumberstring STR_VAR_2, VAR_0x8004
	msgbox QoL_Text_StarNext, MSGBOX_DEFAULT
	release
	end

QoL_EventScript_StarNone::
	msgbox QoL_Text_StarNone, MSGBOX_DEFAULT
	release
	end

QoL_EventScript_StarAll::
	msgbox QoL_Text_StarAll, MSGBOX_DEFAULT
	release
	end

QoL_EventScript_StarNoRoom::
	msgbox QoL_Text_StarNoRoom, MSGBOX_DEFAULT
	release
	end

QoL_EventScript_StarNext3::
	setvar VAR_0x8004, 3
	return

QoL_EventScript_StarNext6::
	setvar VAR_0x8004, 6
	return

QoL_EventScript_StarNext10::
	setvar VAR_0x8004, 10
	return

QoL_EventScript_StarNext15::
	setvar VAR_0x8004, 15
	return

QoL_EventScript_StarPrize1::
	goto_if_lt VAR_TEMP_1, 1, Common_EventScript_NopReturn
	msgbox QoL_Text_StarPrize, MSGBOX_DEFAULT
	giveitem ITEM_RARE_CANDY, 5
	goto_if_eq VAR_RESULT, FALSE, QoL_EventScript_StarNoRoom
	setflag FLAG_QOL_STAR_PRIZE_1
	return

QoL_EventScript_StarPrize3::
	goto_if_lt VAR_TEMP_1, 3, Common_EventScript_NopReturn
	msgbox QoL_Text_StarPrize, MSGBOX_DEFAULT
	giveitem ITEM_BOTTLE_CAP, 3
	goto_if_eq VAR_RESULT, FALSE, QoL_EventScript_StarNoRoom
	setflag FLAG_QOL_STAR_PRIZE_3
	return

QoL_EventScript_StarPrize6::
	goto_if_lt VAR_TEMP_1, 6, Common_EventScript_NopReturn
	msgbox QoL_Text_StarPrize, MSGBOX_DEFAULT
	giveitem ITEM_ABILITY_PATCH, 1
	goto_if_eq VAR_RESULT, FALSE, QoL_EventScript_StarNoRoom
	setflag FLAG_QOL_STAR_PRIZE_6
	return

QoL_EventScript_StarPrize10::
	goto_if_lt VAR_TEMP_1, 10, Common_EventScript_NopReturn
	msgbox QoL_Text_StarPrize, MSGBOX_DEFAULT
	giveitem ITEM_GOLD_BOTTLE_CAP, 2
	goto_if_eq VAR_RESULT, FALSE, QoL_EventScript_StarNoRoom
	setflag FLAG_QOL_STAR_PRIZE_10
	return

QoL_EventScript_StarPrize15::
	goto_if_lt VAR_TEMP_1, 15, Common_EventScript_NopReturn
	msgbox QoL_Text_StarPrize, MSGBOX_DEFAULT
	giveitem ITEM_MASTER_BALL, 1
	goto_if_eq VAR_RESULT, FALSE, QoL_EventScript_StarNoRoom
	setflag FLAG_QOL_STAR_PRIZE_15
	return

QoL_Text_StarHello::
	.string "I collect falling stars. And shiny\n"
	.string "POKéMON are stars that fell into the\l"
	.string "tall grass!\p"
	.string "Do you know how to spot one? It has\n"
	.string "a gold star over its head, and it\l"
	.string "waits for you until you battle it.\p"
	.string "Show me yours! Every kind counts,\n"
	.string "in your party or your BOXES.$"

QoL_Text_StarNone::
	.string "No shiny POKéMON yet? Keep an ear\n"
	.string "out. They chime!$"

QoL_Text_StarCount::
	.string "Let me see... You have {STR_VAR_1}\n"
	.string "kind(s) of shiny POKéMON!$"

QoL_Text_StarPrize::
	.string "That deserves a prize!$"

QoL_Text_StarNext::
	.string "My next prize is for {STR_VAR_2} kinds.\n"
	.string "Happy hunting!$"

QoL_Text_StarAll::
	.string "You've got a whole night sky there!\n"
	.string "I have no prizes left to give you.$"

QoL_Text_StarNoRoom::
	.string "Your BAG is full! Make some room and\n"
	.string "come back.$"
