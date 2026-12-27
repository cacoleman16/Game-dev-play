Tidal_NightMarket_MapScripts::
	.byte 0

QoL_Tidal_Market_EventScript_Leave::
	lock
	faceplayer
	msgbox QoL_Tidal_Market_Text_Leave, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, QoL_Tidal_Market_Close
	closemessage
	fadescreen FADE_TO_BLACK
	warp MAP_SEIKA_LANTERNPORT, 15, 15
	waitstate
	end

QoL_Tidal_Market_EventScript_Rare::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart QoL_Tidal_Market_RareItems
	msgbox gText_PleaseComeAgain
	release
	end

	.align 2
QoL_Tidal_Market_RareItems::
	.2byte ITEM_RARE_CANDY
	.2byte ITEM_EXP_CANDY_XL
	.2byte ITEM_PP_UP
	.2byte ITEM_PP_MAX
	.2byte ITEM_BOTTLE_CAP
	.2byte ITEM_GOLD_BOTTLE_CAP
	.2byte ITEM_ABILITY_CAPSULE
	.2byte ITEM_ABILITY_PATCH
	.2byte ITEM_LUCKY_EGG
	.2byte ITEM_NONE
	release
	end

QoL_Tidal_Market_EventScript_Battle::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart QoL_Tidal_Market_BattleItems
	msgbox gText_PleaseComeAgain
	release
	end

	.align 2
QoL_Tidal_Market_BattleItems::
	.2byte ITEM_CHOICE_BAND
	.2byte ITEM_CHOICE_SPECS
	.2byte ITEM_CHOICE_SCARF
	.2byte ITEM_LIFE_ORB
	.2byte ITEM_LEFTOVERS
	.2byte ITEM_FOCUS_SASH
	.2byte ITEM_ASSAULT_VEST
	.2byte ITEM_EVIOLITE
	.2byte ITEM_NONE
	release
	end

QoL_Tidal_Market_EventScript_Mystery::
	lock
	faceplayer
	showmoneybox 0, 0
	msgbox QoL_Tidal_Market_Text_Mystery, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, QoL_Tidal_Market_NoDeal
	checkmoney 20000
	goto_if_eq VAR_RESULT, FALSE, QoL_Tidal_Market_NoMoney
	special QoL_MysteryMon
	givemon VAR_0x8006, 30
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, QoL_Tidal_Market_NoRoom
	removemoney 20000
	updatemoneybox
	bufferspeciesname STR_VAR_1, VAR_0x8006
	playfanfare MUS_RG_OBTAIN_KEY_ITEM
	message QoL_Tidal_Market_Text_MysteryGot
	waitmessage
	waitfanfare
	waitbuttonpress
QoL_Tidal_Market_NoDeal::
	hidemoneybox
	closemessage
	release
	end

QoL_Tidal_Market_NoMoney::
	hidemoneybox
	msgbox QoL_Tidal_Market_Text_NoMoney, MSGBOX_DEFAULT
	release
	end

QoL_Tidal_Market_NoRoom::
	hidemoneybox
	msgbox QoL_Tidal_Market_Text_NoRoom, MSGBOX_DEFAULT
	release
	end

QoL_Tidal_Market_EventScript_Game::
	lock
	faceplayer
	showmoneybox 0, 0
	msgbox QoL_Tidal_Market_Text_Game, MSGBOX_YESNO
QoL_Tidal_Market_GameAsk::
	goto_if_eq VAR_RESULT, NO, QoL_Tidal_Market_NoDeal
	checkmoney 1000
	goto_if_eq VAR_RESULT, FALSE, QoL_Tidal_Market_NoMoney
	removemoney 1000
	updatemoneybox
	playse SE_SHOP
	message QoL_Tidal_Market_Text_GamePick
	waitmessage
	dynmultipush QoL_Tidal_Market_Text_Left, 0
	dynmultipush QoL_Tidal_Market_Text_Middle, 1
	dynmultipush QoL_Tidal_Market_Text_Right, 2
	dynmultistack 20, 0, TRUE, 3, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	copyvar VAR_TEMP_1, VAR_RESULT
	playse SE_BIKE_HOP
	delay 20
	playse SE_BIKE_HOP
	delay 20
	random 3
	goto_if_ne VAR_RESULT, VAR_TEMP_1, QoL_Tidal_Market_GameLose
	msgbox QoL_Tidal_Market_Text_GameWin, MSGBOX_DEFAULT
	random 5
	switch VAR_RESULT
	case 0, QoL_Tidal_Market_Prize0
	case 1, QoL_Tidal_Market_Prize1
	case 2, QoL_Tidal_Market_Prize2
	giveitem ITEM_BIG_NUGGET
	goto QoL_Tidal_Market_GameAgain
QoL_Tidal_Market_Prize0::
	giveitem ITEM_RARE_CANDY
	goto QoL_Tidal_Market_GameAgain
QoL_Tidal_Market_Prize1::
	giveitem ITEM_BOTTLE_CAP
	goto QoL_Tidal_Market_GameAgain
QoL_Tidal_Market_Prize2::
	giveitem ITEM_PP_UP
	goto QoL_Tidal_Market_GameAgain
QoL_Tidal_Market_GameLose::
	msgbox QoL_Tidal_Market_Text_GameLose, MSGBOX_DEFAULT
QoL_Tidal_Market_GameAgain::
	msgbox QoL_Tidal_Market_Text_GameAgain, MSGBOX_YESNO
	goto QoL_Tidal_Market_GameAsk

QoL_Tidal_Market_Text_Leave::
	.string "Back to LANTERNPORT?$"
	.string "{JPN}{JPN}トモシビタウンに　もどるかい？$"

QoL_Tidal_Market_Text_Mystery::
	.string "A POKéMON sleeps in this box. Even\n"
	.string "I don't know which one!\p"
	.string "¥20,000, and it's yours. Dare you?$"
	.string "{JPN}{JPN}この　はこに　ポケモンが　ねむっておる。　なにが\n"
	.string "でるかは　わしも　しらん！\p"
	.string "20000えんで　おまえさんの　ものじゃ。\n"
	.string "どうする？$"

QoL_Tidal_Market_Text_MysteryGot::
	.string "The box springs open...\n"
	.string "It's {STR_VAR_1}!$"
	.string "{JPN}{JPN}はこが　ひらいた‥\n"
	.string "{STR_VAR_1}だ！$"

QoL_Tidal_Market_Text_NoMoney::
	.string "You're short on money, friend.$"
	.string "{JPN}{JPN}おかねが　たりないよ。$"

QoL_Tidal_Market_Text_NoRoom::
	.string "You have no room for it!$"
	.string "{JPN}{JPN}もう　もてないようじゃ！$"

QoL_Tidal_Market_Text_Game::
	.string "Find the flame! One of three\n"
	.string "lanterns stays lit. ¥1,000 a try.\p"
	.string "Want to play?$"
	.string "{JPN}{JPN}ひを　さがせ！　3つの　ランタンの　ひとつに\n"
	.string "ひが　ともってる。　1かい　1000えん！\p"
	.string "やるかい？$"

QoL_Tidal_Market_Text_GamePick::
	.string "Round and round they go...\n"
	.string "Which one?$"
	.string "{JPN}{JPN}ぐるぐる　まわして‥\n"
	.string "どれだ？$"

QoL_Tidal_Market_Text_Left::
	.string "LEFT$"
	.string "{JPN}{JPN}ひだり$"

QoL_Tidal_Market_Text_Middle::
	.string "MIDDLE$"
	.string "{JPN}{JPN}まんなか$"

QoL_Tidal_Market_Text_Right::
	.string "RIGHT$"
	.string "{JPN}{JPN}みぎ$"

QoL_Tidal_Market_Text_GameWin::
	.string "There's the flame! Sharp eyes!$"
	.string "{JPN}{JPN}あたり！　いい　めを　してるね！$"

QoL_Tidal_Market_Text_GameLose::
	.string "Dark as the sea. Bad luck!$"
	.string "{JPN}{JPN}はずれ！　ざんねん！$"

QoL_Tidal_Market_Text_GameAgain::
	.string "Another round for ¥1,000?$"
	.string "{JPN}{JPN}もういちど　1000えんで　やるかい？$"

Tidal_NightMarket_EventScript_Girl::
	msgbox Tidal_NightMarket_Text_Girl, MSGBOX_NPC
	end

Tidal_NightMarket_Text_Girl::
	.string "I come here every night!\n"
	.string "Don't tell my mom.$"
	.string "{JPN}{JPN}まいばん　きてるの！　ママには　ないしょよ。$"

Tidal_NightMarket_EventScript_OldMan::
	msgbox Tidal_NightMarket_Text_OldMan, MSGBOX_NPC
	end

Tidal_NightMarket_Text_OldMan::
	.string "Everything here fell from the sky\n"
	.string "or off a ship. Ask no questions!$"
	.string "{JPN}{JPN}ここの　しなは　そらから　おちたか　ふねから\n"
	.string "おちたか‥　きくんじゃ　ないぞ！$"
