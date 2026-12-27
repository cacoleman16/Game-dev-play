Tidal_SunkenVault_MapScripts::
	.byte 0

Tidal_SunkenVault_EventScript_Log2::
	msgbox Tidal_SunkenVault_Text_Log2, MSGBOX_SIGN
	end

Tidal_SunkenVault_Text_Log2::
	.string "VEGA'S LAST RECORD HERE\p"
	.string "The sea rose in one night. SIRIUS\n"
	.string "carried us out, one by one.\p"
	.string "Something opened space itself to\n"
	.string "hold the water back. It saved us.\p"
	.string "I have searched the sky for it\n"
	.string "ever since. I was looking the\l"
	.string "wrong way.$"
	.string "{JPN}{JPN}ここでの　さいごの　きろく\p"
	.string "ひとばんで　うみが　あがった。　シリウスが\n"
	.string "みんなを　はこびだした。\p"
	.string "なにかが　くうかんを　ひらき　みずを　とめて\n"
	.string "くれた。\p"
	.string "それから　ずっと　そらを　さがしてきた。　さがす\n"
	.string "ばしょを　まちがえて　いたのだ。$"

QoL_Tidal_Sunken_EventScript_Item::
	finditem ITEM_LUSTROUS_ORB
	end

QoL_Tidal_Sunken_EventScript_Palkia::
	lock
	faceplayer
	msgbox QoL_Tidal_Sunken_Text_Palkia, MSGBOX_DEFAULT
	playmoncry SPECIES_PALKIA, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_PALKIA, 80
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, QoL_Tidal_Sunken_Caught
	msgbox QoL_Tidal_Sunken_Text_PalkiaStays, MSGBOX_DEFAULT
	release
	end

QoL_Tidal_Sunken_Caught::
	setflag FLAG_QOL_TIDAL_PALKIA
	removeobject LOCALID_TIDAL_PALKIA
	msgbox QoL_Tidal_Sunken_Text_PalkiaGone, MSGBOX_DEFAULT
	release
	end

QoL_Tidal_Sunken_Text_Palkia::
	.string "The air folds like paper.\p"
	.string "The keeper of this place turns its\n"
	.string "pearl-bright eyes on you!$"
	.string "{JPN}{JPN}くうかんが　かみの　ように　おれまがる。\p"
	.string "この　ばしょの　まもりぬしが　こちらを　むいた！$"

QoL_Tidal_Sunken_Text_PalkiaStays::
	.string "It folded back into place, still\n"
	.string "holding up the sea.$"
	.string "{JPN}{JPN}また　もとの　ばしょで　うみを　ささえている。$"

QoL_Tidal_Sunken_Text_PalkiaGone::
	.string "The walls creak... but they hold.\n"
	.string "It left the space sealed behind it.$"
	.string "{JPN}{JPN}かべが　きしむ‥　だが　もちこたえた。\n"
	.string "くうかんは　とじられた　ままだ。$"
