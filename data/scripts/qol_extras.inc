@ [QoL] Small helpers: the Box Link menu and the Egg helper in every
@ Pokémon Center that has the Evolution Expert (src/qol_extras.c).

QoL_EventScript_BoxLink::
	lockall
	special QoL_BoxLinkCheck
	goto_if_eq VAR_RESULT, 2, QoL_EventScript_BoxLinkNo
	message QoL_Text_BoxLinkWhat
	waitmessage
	dynmultipush QoL_Text_BoxLinkBoxes, 0
	dynmultipush QoL_Text_BoxLinkHeal, 1
	dynmultipush QoL_Text_BoxLinkSwarm, 3
	dynmultipush QoL_Text_BoxLinkCancel, 2
	dynmultistack 0, 0, FALSE, 4, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, QoL_EventScript_BoxLinkBoxes
	case 1, QoL_EventScript_BoxLinkHeal
	case 3, QoL_EventScript_SwarmNews
	closemessage
	releaseall
	end

QoL_EventScript_BoxLinkBoxes::
	playse SE_PC_LOGIN
	special ShowPokemonStorageSystemPC
	waitstate
	playse SE_PC_OFF
	closemessage
	releaseall
	end

QoL_EventScript_BoxLinkHeal::
	special QoL_BoxLinkCheck
	goto_if_eq VAR_RESULT, 1, QoL_EventScript_BoxLinkNuzlocke
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	msgbox QoL_Text_BoxLinkHealed, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

QoL_EventScript_BoxLinkNuzlocke::
	msgbox QoL_Text_BoxLinkNuzlocke, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

QoL_EventScript_BoxLinkNo::
	msgbox QoL_Text_BoxLinkNo, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

QoL_EventScript_EggHelper::
	lock
	faceplayer
	showmoneybox 0, 0
	msgbox QoL_Text_EggHello, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, QoL_EventScript_EggBye
	checkmoney 2000
	goto_if_eq VAR_RESULT, FALSE, QoL_EventScript_EggNoMoney
	hidemoneybox
	closemessage
	special ChoosePartyMon
	waitstate
	special QoL_ReadyEgg
	goto_if_eq VAR_RESULT, FALSE, QoL_EventScript_EggNotEgg
	removemoney 2000
	msgbox QoL_Text_EggReady, MSGBOX_DEFAULT
	closemessage
	special EggHatch
	waitstate
	release
	end

QoL_EventScript_EggNotEgg::
	msgbox QoL_Text_EggNotEgg, MSGBOX_DEFAULT
	release
	end

QoL_EventScript_EggNoMoney::
	hidemoneybox
	msgbox QoL_Text_EggNoMoney, MSGBOX_DEFAULT
	release
	end

QoL_EventScript_EggBye::
	hidemoneybox
	msgbox QoL_Text_EggTip, MSGBOX_DEFAULT
	release
	end

QoL_Text_BoxLinkWhat::
	.string "The BOX LINK hums.\n"
	.string "What should it do?$"
	.string "{JPN}{JPN}ボックスリンクが　うなっている。\n"
	.string "なにを　する？$"

QoL_Text_BoxLinkBoxes::
	.string "POKéMON BOXES$"
	.string "{JPN}{JPN}ポケモンボックス$"

QoL_Text_BoxLinkHeal::
	.string "HEAL PARTY$"
	.string "{JPN}{JPN}かいふく$"

QoL_Text_BoxLinkCancel::
	.string "CANCEL$"
	.string "{JPN}{JPN}やめる$"

QoL_Text_BoxLinkHealed::
	.string "Your POKéMON are fully healed!$"
	.string "{JPN}{JPN}てもちの　ポケモンが　げんきに　なった！$"

QoL_Text_BoxLinkNuzlocke::
	.string "It can't heal your POKéMON under\n"
	.string "NUZLOCKE rules.$"
	.string "{JPN}{JPN}ナズロックの　ルールでは　かいふくに\n"
	.string "つかえない。$"

QoL_Text_BoxLinkNo::
	.string "There's no signal here.$"
	.string "{JPN}{JPN}ここは　でんぱが　とどかない。$"

QoL_Text_EggHello::
	.string "I sing to EGGS, and they hatch\n"
	.string "right away!\p"
	.string "It's ¥2,000. Shall I sing to one\n"
	.string "of yours?$"
	.string "{JPN}{JPN}わたしが　うたうと　タマゴが　すぐに　かえるの！\p"
	.string "2000えんよ。　うたって　あげようか？$"

QoL_Text_EggReady::
	.string "La la la… Oh! It's moving!$"
	.string "{JPN}{JPN}ラララ‥　あっ！　うごいた！$"

QoL_Text_EggNotEgg::
	.string "That's not an EGG, silly!$"
	.string "{JPN}{JPN}それは　タマゴじゃ　ないわ！$"

QoL_Text_EggNoMoney::
	.string "You don't have enough money.$"
	.string "{JPN}{JPN}おかねが　たりないわ。$"

QoL_Text_EggTip::
	.string "Did you know? A POKéMON's SUMMARY\n"
	.string "can do a lot, anywhere.\p"
	.string "Press A on its first page to give\n"
	.string "it a new nickname.\p"
	.string "Press START on its moves page to\n"
	.string "teach it any move it could know!$"
	.string "{JPN}{JPN}しってた？　ポケモンの　つよさの　がめんは\n"
	.string "とても　べんりよ。\p"
	.string "さいしょの　ページで　Aボタンを　おすと\n"
	.string "なまえを　かえられるの。\p"
	.string "わざの　ページで　スタートを　おすと　わざを\n"
	.string "おもいだせるわ！$"
