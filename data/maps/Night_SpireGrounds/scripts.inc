Night_SpireGrounds_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Night_SpireGrounds_OnTransition
	.byte 0

Night_SpireGrounds_OnTransition::
	setvar VAR_0x8004, 0
	setvar VAR_0x8005, 3
	setvar VAR_0x8006, FLAG_TEMP_1
	special QoL_NightStage
	end

Night_SpireGrounds_EventScript_Dark::
	lock
	msgbox Night_SpireGrounds_Text_Dark, MSGBOX_DEFAULT
	release
	end

Night_SpireGrounds_Text_Dark::
	.string "The dark in the doorway is as solid\n"
	.string "as a wall.\p"
	.string "Your guide is still behind you, on\n"
	.string "the other road. Something is wrong\l"
	.string "there.$"
	.string "{JPN}{JPN}いりぐちの　くらやみは　かべの　ように　かたい。\p"
	.string "あんないやくが　まだ　べつの　みちに　いる。\n"
	.string "ようすが　おかしい。$"

Night_SpireGrounds_EventScript_Sign::
	msgbox Night_SpireGrounds_Text_Sign, MSGBOX_SIGN
	end

Night_SpireGrounds_Text_Sign::
	.string "MOONLESS SPIRE Whoever sleeps here\n"
	.string "shall be watched over.$"
	.string "{JPN}{JPN}つきなしのとう\n"
	.string "ここで　ねむる　ものは　みまもられる。$"
