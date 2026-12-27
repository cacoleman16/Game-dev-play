@ [QoL] The Evolution Expert, in the hub Pokémon Centers. He explains how any
@ party Pokémon evolves (src/qol_evolution.c reads the evolution tables),
@ explains trade evolutions, and sells the items that replace trading.

QoL_EventScript_EvolutionExpert::
	lock
	faceplayer
	msgbox QoL_Text_EvoHello, MSGBOX_DEFAULT
	setvar VAR_TEMP_1, 0
QoL_EventScript_EvoMenu::
	message QoL_Text_EvoWhat
	waitmessage
	dynmultipush QoL_Text_EvoOptCheck, 0
	dynmultipush QoL_Text_EvoOptTrade, 1
	dynmultipush QoL_Text_EvoOptOther, 2
	dynmultipush QoL_Text_EvoOptShop, 3
	dynmultipush QoL_Text_EvoOptBye, 4
	dynmultistack 0, 0, FALSE, 5, FALSE, VAR_TEMP_1, DYN_MULTICHOICE_CB_NONE
	copyvar VAR_TEMP_1, VAR_RESULT
	switch VAR_RESULT
	case 0, QoL_EventScript_EvoCheck
	case 1, QoL_EventScript_EvoTrade
	case 2, QoL_EventScript_EvoOther
	case 3, QoL_EventScript_EvoShop
	msgbox QoL_Text_EvoBye, MSGBOX_DEFAULT
	release
	end

QoL_EventScript_EvoCheck::
	msgbox QoL_Text_EvoWhich, MSGBOX_DEFAULT
	special ChoosePartyMon
	waitstate
	special QoL_PainterCheck @ also finds Eggs and an empty choice
	goto_if_eq VAR_RESULT, 2, QoL_EventScript_EvoMenu
	setvar VAR_0x8005, 0
QoL_EventScript_EvoCheckNext::
	special QoL_EvolutionInfo
	goto_if_eq VAR_RESULT, FALSE, QoL_EventScript_EvoCheckDone
	msgbox gStringVar4, MSGBOX_DEFAULT
	addvar VAR_0x8005, 1
	goto QoL_EventScript_EvoCheckNext

QoL_EventScript_EvoCheckDone::
	goto_if_ne VAR_0x8005, 0, QoL_EventScript_EvoMenu
	msgbox QoL_Text_EvoNone, MSGBOX_DEFAULT
	goto QoL_EventScript_EvoMenu

QoL_EventScript_EvoTrade::
	msgbox QoL_Text_EvoTrade, MSGBOX_DEFAULT
	goto QoL_EventScript_EvoMenu

QoL_EventScript_EvoOther::
	msgbox QoL_Text_EvoOther, MSGBOX_DEFAULT
	goto QoL_EventScript_EvoMenu

QoL_EventScript_EvoShop::
	closemessage
	pokemart QoL_EvolutionExpert_Items
	goto QoL_EventScript_EvoMenu

	.align 2
QoL_EvolutionExpert_Items::
	.2byte ITEM_LINKING_CORD
	.2byte ITEM_KINGS_ROCK
	.2byte ITEM_METAL_COAT
	.2byte ITEM_DRAGON_SCALE
	.2byte ITEM_UPGRADE
	.2byte ITEM_DUBIOUS_DISC
	.2byte ITEM_PROTECTOR
	.2byte ITEM_ELECTIRIZER
	.2byte ITEM_MAGMARIZER
	.2byte ITEM_REAPER_CLOTH
	.2byte ITEM_PRISM_SCALE
	.2byte ITEM_DEEP_SEA_TOOTH
	.2byte ITEM_DEEP_SEA_SCALE
	.2byte ITEM_SACHET
	.2byte ITEM_WHIPPED_DREAM
	.2byte ITEM_NONE
	.align 2

QoL_Text_EvoHello::
	.string "I'm the EVOLUTION EXPERT.\n"
	.string "No POKéMON is a mystery to me!$"
	.string "{JPN}{JPN}わたしは　しんか　はかせ。　ポケモンの\n"
	.string "しんかなら　なんでも　わかるぞ！$"

QoL_Text_EvoWhat::
	.string "What would you like to know?$"
	.string "{JPN}{JPN}なにが　しりたい？$"

QoL_Text_EvoOptCheck::
	.string "CHECK A POKéMON$"
	.string "{JPN}{JPN}ポケモンを　みせる$"

QoL_Text_EvoOptTrade::
	.string "TRADE EVOLUTIONS$"
	.string "{JPN}{JPN}こうかんの　しんか$"

QoL_Text_EvoOptOther::
	.string "STONES AND ITEMS$"
	.string "{JPN}{JPN}いしと　どうぐ$"

QoL_Text_EvoOptShop::
	.string "SHOP$"
	.string "{JPN}{JPN}かいもの$"

QoL_Text_EvoOptBye::
	.string "BYE$"
	.string "{JPN}{JPN}やめる$"

QoL_Text_EvoWhich::
	.string "Show me a POKéMON and I'll tell\n"
	.string "you how it evolves.$"
	.string "{JPN}{JPN}ポケモンを　みせて　ごらん。　しんかの\n"
	.string "ほうほうを　おしえよう。$"

QoL_Text_EvoNone::
	.string "{STR_VAR_1} doesn't evolve any\n"
	.string "further.$"
	.string "{JPN}{JPN}{STR_VAR_1}は　これいじょう　しんか\n"
	.string "しないようだ。$"

QoL_Text_EvoTrade::
	.string "You never need to trade!\p"
	.string "KADABRA, MACHOKE, GRAVELER,\n"
	.string "HAUNTER and others like them\l"
	.string "evolve at Lv. 40, or right away\l"
	.string "with a LINKING CORD.\p"
	.string "Those that were traded holding an\n"
	.string "item just need it used on them.\p"
	.string "Use a METAL COAT on ONIX from your\n"
	.string "BAG, for example.\p"
	.string "I sell all of those items.$"
	.string "{JPN}{JPN}こうかんは　しなくても　いいんだ！\p"
	.string "ユンゲラー　ゴーリキー　ゴローン　ゴーストなどは\n"
	.string "レベル40で　しんかする。\p"
	.string "つながりのヒモを　つかえば　すぐに\n"
	.string "しんかするぞ。\p"
	.string "どうぐを　もたせて　こうかんする　ポケモンは\n"
	.string "その　どうぐを　つかうだけで　いい。\p"
	.string "たとえば　イワークには　バッグから\n"
	.string "メタルコートを　つかうんだ。\p"
	.string "どれも　わたしが　うっているぞ。$"

QoL_Text_EvoOther::
	.string "The 4F of CELADON's DEPT. STORE\n"
	.string "sells every stone and evolution\l"
	.string "item.\p"
	.string "Some POKéMON want friendship, a\n"
	.string "time of day, a move or a place.\p"
	.string "Show me one, and I'll tell you\n"
	.string "exactly what it needs.$"
	.string "{JPN}{JPN}いしや　しんかの　どうぐは　タマムシデパートの\n"
	.string "4かいで　ぜんぶ　うっている。\p"
	.string "なつきぐあいや　じかん　わざや　ばしょで\n"
	.string "しんかする　ポケモンも　いる。\p"
	.string "みせて　くれれば　くわしく　おしえよう。$"

QoL_Text_EvoBye::
	.string "Happy evolving!$"
	.string "{JPN}{JPN}よい　しんかを！$"
