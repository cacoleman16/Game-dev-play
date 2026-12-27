Veiled_Mirage_Ice_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, QoL_Veiled_Mirage_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, QoL_Veiled_Mirage_OnFrame
	.byte 0

QoL_Veiled_Mirage_OnTransition::
	special QoL_MirageInfo
	setflag FLAG_TEMP_4
	call_if_ne VAR_0x8006, 0, QoL_Veiled_Mirage_SetBoss
	random 4
	call_if_eq VAR_RESULT, 0, QoL_Veiled_Mirage_Hide1
	random 3
	call_if_eq VAR_RESULT, 0, QoL_Veiled_Mirage_Hide2
	random 2
	call_if_eq VAR_RESULT, 0, QoL_Veiled_Mirage_Hide3
	end

QoL_Veiled_Mirage_SetBoss::
	clearflag FLAG_TEMP_4
	copyvar VAR_OBJ_GFX_ID_0, VAR_0x8006
	addvar VAR_OBJ_GFX_ID_0, 0x4000
	return

QoL_Veiled_Mirage_Hide1::
	setflag FLAG_TEMP_1
	return

QoL_Veiled_Mirage_Hide2::
	setflag FLAG_TEMP_2
	return

QoL_Veiled_Mirage_Hide3::
	setflag FLAG_TEMP_3
	return

	.align 2
QoL_Veiled_Mirage_OnFrame::
	map_script_2 VAR_TEMP_1, 0, QoL_Veiled_Mirage_Arrive
	.2byte 0

QoL_Veiled_Mirage_Arrive::
	lockall
	setvar VAR_TEMP_1, 1
	special QoL_MirageInfo
	goto_if_ne VAR_0x8006, 0, QoL_Veiled_Mirage_ArriveBoss
	msgbox QoL_Veiled_Mirage_Text_Floor, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

QoL_Veiled_Mirage_ArriveBoss::
	msgbox QoL_Veiled_Mirage_Text_FloorBoss, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

QoL_Veiled_Mirage_EventScript_Loot0::
	setvar VAR_TEMP_2, 1
	goto QoL_Veiled_Mirage_Loot
QoL_Veiled_Mirage_EventScript_Loot1::
	setvar VAR_TEMP_2, 2
	goto QoL_Veiled_Mirage_Loot
QoL_Veiled_Mirage_EventScript_Loot2::
	setvar VAR_TEMP_2, 3
QoL_Veiled_Mirage_Loot::
	lock
	setvar VAR_0x8004, 1
	special QoL_MirageLoot
	playfanfare MUS_OBTAIN_ITEM
	message QoL_Veiled_Mirage_Text_Loot
	waitmessage
	waitfanfare
	waitbuttonpress
	closemessage
	removeobject VAR_LAST_TALKED
	release
	end

QoL_Veiled_Mirage_EventScript_Boss::
	lock
	faceplayer
	special QoL_MirageInfo
	copyvar VAR_TEMP_3, VAR_0x8006
	copyvar VAR_TEMP_4, VAR_0x8007
	bufferspeciesname STR_VAR_1, VAR_TEMP_3
	msgbox QoL_Veiled_Mirage_Text_Boss, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, QoL_Veiled_Mirage_Stay
	playmoncry VAR_TEMP_3, CRY_MODE_ENCOUNTER
	waitmoncry
	copyvar VAR_0x8005, VAR_TEMP_3
	copyvar VAR_0x8006, VAR_TEMP_4
	special QoL_DenMon
	settotemboost B_POSITION_OPPONENT_LEFT, 1, 1, 1, 1, 1
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, QoL_Veiled_Mirage_BossDown
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, QoL_Veiled_Mirage_BossDown
QoL_Veiled_Mirage_Stay::
	closemessage
	release
	end

QoL_Veiled_Mirage_BossDown::
	setflag FLAG_TEMP_4
	removeobject VAR_LAST_TALKED
	setvar VAR_0x8004, 2
	special QoL_MirageLoot
	playfanfare MUS_OBTAIN_ITEM
	message QoL_Veiled_Mirage_Text_BossLoot
	waitmessage
	waitfanfare
	waitbuttonpress
	closemessage
	release
	end

QoL_Veiled_Mirage_EventScript_Portal::
	lock
	goto_if_unset FLAG_TEMP_4, QoL_Veiled_Mirage_PortalShut
	special QoL_MirageInfo
	message QoL_Veiled_Mirage_Text_Portal
	waitmessage
	dynmultipush QoL_Veiled_Mirage_Text_Deeper, 0
	dynmultipush QoL_Veiled_Mirage_Text_Leave, 1
	dynmultipush QoL_Veiled_Mirage_Text_StayHere, 2
	dynmultistack 0, 0, FALSE, 3, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, 0, QoL_Veiled_Mirage_Deeper
	goto_if_eq VAR_RESULT, 1, QoL_Veiled_Mirage_Out
	goto QoL_Veiled_Mirage_Stay

QoL_Veiled_Mirage_PortalShut::
	msgbox QoL_Veiled_Mirage_Text_PortalShut, MSGBOX_DEFAULT
	release
	end

QoL_Veiled_Mirage_Deeper::
	special QoL_MirageNext
	copyvar VAR_TEMP_2, VAR_RESULT
	goto_if_eq VAR_TEMP_2, 5, QoL_Veiled_Mirage_Bottom
	closemessage
	playse SE_WARP_IN
	fadescreen FADE_TO_WHITE
	switch VAR_TEMP_2
	case 0, QoL_Veiled_Mirage_Go0
	case 1, QoL_Veiled_Mirage_Go1
	case 2, QoL_Veiled_Mirage_Go2
	case 3, QoL_Veiled_Mirage_Go3
	goto QoL_Veiled_Mirage_Go4

QoL_Veiled_Mirage_Bottom::
	msgbox QoL_Veiled_Mirage_Text_Bottom, MSGBOX_DEFAULT
QoL_Veiled_Mirage_Out::
	special QoL_MirageLeave
	msgbox QoL_Veiled_Mirage_Text_Out, MSGBOX_DEFAULT
	closemessage
	playse SE_WARP_OUT
	fadescreen FADE_TO_WHITE
	warp MAP_VEILED_VEILHAVEN, 8, 26
	waitstate
	end

QoL_Veiled_Mirage_Go0::
	warp MAP_VEILED_MIRAGE_ICE, 9, 14
	waitstate
	end

QoL_Veiled_Mirage_Go1::
	warp MAP_VEILED_MIRAGE_GRAVES, 7, 16
	waitstate
	end

QoL_Veiled_Mirage_Go2::
	warp MAP_VEILED_MIRAGE_RUINS, 11, 14
	waitstate
	end

QoL_Veiled_Mirage_Go3::
	warp MAP_VEILED_MIRAGE_LAB, 11, 13
	waitstate
	end

QoL_Veiled_Mirage_Go4::
	warp MAP_VEILED_MIRAGE_GLADE, 12, 16
	waitstate
	end

QoL_Veiled_Mirage_Text_Floor::
	.string "MIRAGE DUNGEON, FLOOR {STR_VAR_1}\n"
	.string "SHARDS CARRIED: {STR_VAR_2}$"
	.string "{JPN}{JPN}まぼろしダンジョン　{STR_VAR_1}かい\n"
	.string "もっている　カケラ　{STR_VAR_2}$"

QoL_Veiled_Mirage_Text_FloorBoss::
	.string "MIRAGE DUNGEON, FLOOR {STR_VAR_1}\n"
	.string "SHARDS CARRIED: {STR_VAR_2}\p"
	.string "Something strong guards the way\n"
	.string "down!$"
	.string "{JPN}{JPN}まぼろしダンジョン　{STR_VAR_1}かい\n"
	.string "もっている　カケラ　{STR_VAR_2}\p"
	.string "つよい　なにかが　みちを　まもっている！$"

QoL_Veiled_Mirage_Text_Loot::
	.string "You found MIRAGE SHARDS!\n"
	.string "+{STR_VAR_1}$"
	.string "{JPN}{JPN}まぼろしの　カケラを　みつけた！\n"
	.string "+{STR_VAR_1}$"

QoL_Veiled_Mirage_Text_Boss::
	.string "{STR_VAR_1} blocks the portal, blazing\n"
	.string "with strange light!\p"
	.string "Fight it?$"
	.string "{JPN}{JPN}{STR_VAR_1}が　ふしぎな　ひかりを\n"
	.string "まとって　たちふさがる！\p"
	.string "たたかう？$"

QoL_Veiled_Mirage_Text_BossLoot::
	.string "The guardian's light broke into\n"
	.string "MIRAGE SHARDS! +{STR_VAR_1}$"
	.string "{JPN}{JPN}まもりぬしの　ひかりが　カケラに　なった！\n"
	.string "+{STR_VAR_1}$"

QoL_Veiled_Mirage_Text_Portal::
	.string "FLOOR {STR_VAR_1}. You carry {STR_VAR_2} SHARDS.\n"
	.string "If you faint, they are lost.$"
	.string "{JPN}{JPN}{STR_VAR_1}かい。　カケラ\n"
	.string "{STR_VAR_2}こ。\l"
	.string "たおれたら　なくなってしまう。$"

QoL_Veiled_Mirage_Text_PortalShut::
	.string "The guardian holds the portal shut.$"
	.string "{JPN}{JPN}まもりぬしが　いりぐちを　とじている。$"

QoL_Veiled_Mirage_Text_Deeper::
	.string "GO DEEPER$"
	.string "{JPN}{JPN}もっと　したへ$"

QoL_Veiled_Mirage_Text_Leave::
	.string "LEAVE WITH SHARDS$"
	.string "{JPN}{JPN}カケラを　もって　でる$"

QoL_Veiled_Mirage_Text_StayHere::
	.string "STAY HERE$"
	.string "{JPN}{JPN}まだ　ここに　いる$"

QoL_Veiled_Mirage_Text_Bottom::
	.string "There is no floor below this one.\n"
	.string "You have seen the whole dream!$"
	.string "{JPN}{JPN}この　したは　もう　ない。　ゆめの　すべてを\n"
	.string "みたのだ！$"

QoL_Veiled_Mirage_Text_Out::
	.string "You carried out {STR_VAR_2} SHARDS.\n"
	.string "You have {STR_VAR_3} in all.$"
	.string "{JPN}{JPN}カケラを　{STR_VAR_2}こ　もちかえった。\n"
	.string "ぜんぶで　{STR_VAR_3}こ。$"
