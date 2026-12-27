Tidal_BossTower_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, QoL_Tidal_Tower_OnTransition
	.byte 0

QoL_Tidal_Tower_OnTransition::
	setflag FLAG_TEMP_11
	clearflag FLAG_QOL_TIDAL_NO_WHITEOUT
	end

QoL_Tidal_Tower_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

QoL_Tidal_Tower_EventScript_Guide::
	lock
	faceplayer
	goto_if_unset FLAG_QOL_SEIKA_CHAMPION, QoL_Tidal_Tower_Closed
	msgbox QoL_Tidal_Tower_Text_Hello, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, QoL_Tidal_Tower_Bye
	setvar VAR_TEMP_1, 0
	special HealPlayerParty
QoL_Tidal_Tower_Round::
	copyvar VAR_0x8004, VAR_TEMP_1
	special QoL_BossTowerPick
	copyvar VAR_TEMP_2, VAR_0x8005
	copyvar VAR_TEMP_3, VAR_0x8006
	switch VAR_TEMP_2
	case 0, QoL_Tidal_Tower_Boss0
	case 1, QoL_Tidal_Tower_Boss1
	case 2, QoL_Tidal_Tower_Boss2
	case 3, QoL_Tidal_Tower_Boss3
	case 4, QoL_Tidal_Tower_Boss4
	case 5, QoL_Tidal_Tower_Boss5
	case 6, QoL_Tidal_Tower_Boss6
	case 7, QoL_Tidal_Tower_Boss7
	case 8, QoL_Tidal_Tower_Boss8
	case 9, QoL_Tidal_Tower_Boss9
	case 10, QoL_Tidal_Tower_Boss10
	case 11, QoL_Tidal_Tower_Boss11
	case 12, QoL_Tidal_Tower_Boss12
	case 13, QoL_Tidal_Tower_Boss13
	case 14, QoL_Tidal_Tower_Boss14
	case 16, QoL_Tidal_Tower_Boss16
	case 17, QoL_Tidal_Tower_Boss17
	case 18, QoL_Tidal_Tower_Boss18
	case 19, QoL_Tidal_Tower_Boss19
	case 20, QoL_Tidal_Tower_Boss20
	case 21, QoL_Tidal_Tower_Boss21
	case 22, QoL_Tidal_Tower_Boss22
	case 23, QoL_Tidal_Tower_Boss23
	case 24, QoL_Tidal_Tower_Boss24
	end

QoL_Tidal_Tower_Boss0::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_BROCK
	call QoL_Tidal_Tower_Enter
	trainerbattle_no_intro TRAINER_LEADER_BROCK, QoL_Tidal_Tower_Text_Lose
	goto QoL_Tidal_Tower_After

QoL_Tidal_Tower_Boss1::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_MISTY
	call QoL_Tidal_Tower_Enter
	trainerbattle_no_intro TRAINER_LEADER_MISTY, QoL_Tidal_Tower_Text_Lose
	goto QoL_Tidal_Tower_After

QoL_Tidal_Tower_Boss2::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_LT_SURGE
	call QoL_Tidal_Tower_Enter
	trainerbattle_no_intro TRAINER_LEADER_LT_SURGE, QoL_Tidal_Tower_Text_Lose
	goto QoL_Tidal_Tower_After

QoL_Tidal_Tower_Boss3::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_ERIKA
	call QoL_Tidal_Tower_Enter
	trainerbattle_no_intro TRAINER_LEADER_ERIKA, QoL_Tidal_Tower_Text_Lose
	goto QoL_Tidal_Tower_After

QoL_Tidal_Tower_Boss4::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_KOGA
	call QoL_Tidal_Tower_Enter
	trainerbattle_no_intro TRAINER_LEADER_KOGA, QoL_Tidal_Tower_Text_Lose
	goto QoL_Tidal_Tower_After

QoL_Tidal_Tower_Boss5::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_SABRINA
	call QoL_Tidal_Tower_Enter
	trainerbattle_no_intro TRAINER_LEADER_SABRINA, QoL_Tidal_Tower_Text_Lose
	goto QoL_Tidal_Tower_After

QoL_Tidal_Tower_Boss6::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_BLAINE
	call QoL_Tidal_Tower_Enter
	trainerbattle_no_intro TRAINER_LEADER_BLAINE, QoL_Tidal_Tower_Text_Lose
	goto QoL_Tidal_Tower_After

QoL_Tidal_Tower_Boss7::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_GIOVANNI
	call QoL_Tidal_Tower_Enter
	trainerbattle_no_intro TRAINER_LEADER_GIOVANNI, QoL_Tidal_Tower_Text_Lose
	goto QoL_Tidal_Tower_After

QoL_Tidal_Tower_Boss8::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_ROXANNE
	call QoL_Tidal_Tower_Enter
	trainerbattle_no_intro TRAINER_ROXANNE_5, QoL_Tidal_Tower_Text_Lose
	goto QoL_Tidal_Tower_After

QoL_Tidal_Tower_Boss9::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_BRAWLY
	call QoL_Tidal_Tower_Enter
	trainerbattle_no_intro TRAINER_BRAWLY_5, QoL_Tidal_Tower_Text_Lose
	goto QoL_Tidal_Tower_After

QoL_Tidal_Tower_Boss10::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_WATTSON
	call QoL_Tidal_Tower_Enter
	trainerbattle_no_intro TRAINER_WATTSON_5, QoL_Tidal_Tower_Text_Lose
	goto QoL_Tidal_Tower_After

QoL_Tidal_Tower_Boss11::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_FLANNERY
	call QoL_Tidal_Tower_Enter
	trainerbattle_no_intro TRAINER_FLANNERY_5, QoL_Tidal_Tower_Text_Lose
	goto QoL_Tidal_Tower_After

QoL_Tidal_Tower_Boss12::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_NORMAN
	call QoL_Tidal_Tower_Enter
	trainerbattle_no_intro TRAINER_NORMAN_5, QoL_Tidal_Tower_Text_Lose
	goto QoL_Tidal_Tower_After

QoL_Tidal_Tower_Boss13::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_WINONA
	call QoL_Tidal_Tower_Enter
	trainerbattle_no_intro TRAINER_WINONA_5, QoL_Tidal_Tower_Text_Lose
	goto QoL_Tidal_Tower_After

QoL_Tidal_Tower_Boss14::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_JUAN
	call QoL_Tidal_Tower_Enter
	trainerbattle_no_intro TRAINER_JUAN_5, QoL_Tidal_Tower_Text_Lose
	goto QoL_Tidal_Tower_After

QoL_Tidal_Tower_Boss16::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_COOLTRAINER_M
	call QoL_Tidal_Tower_Enter
	trainerbattle_no_intro TRAINER_SEIKA_LEADER_WICK, QoL_Tidal_Tower_Text_Lose
	goto QoL_Tidal_Tower_After

QoL_Tidal_Tower_Boss17::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_EXPERT_F
	call QoL_Tidal_Tower_Enter
	trainerbattle_no_intro TRAINER_SEIKA_LEADER_SUMI, QoL_Tidal_Tower_Text_Lose
	goto QoL_Tidal_Tower_After

QoL_Tidal_Tower_Boss18::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_WOMAN_3_FRLG
	call QoL_Tidal_Tower_Enter
	trainerbattle_no_intro TRAINER_SEIKA_LEADER_KAYA, QoL_Tidal_Tower_Text_Lose
	goto QoL_Tidal_Tower_After

QoL_Tidal_Tower_Boss19::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_EXPERT_M
	call QoL_Tidal_Tower_Enter
	trainerbattle_no_intro TRAINER_SEIKA_LEADER_TOBIN, QoL_Tidal_Tower_Text_Lose
	goto QoL_Tidal_Tower_After

QoL_Tidal_Tower_Boss20::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_SWIMMER_F_LAND
	call QoL_Tidal_Tower_Enter
	trainerbattle_no_intro TRAINER_SEIKA_LEADER_NAGI, QoL_Tidal_Tower_Text_Lose
	goto QoL_Tidal_Tower_After

QoL_Tidal_Tower_Boss21::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_BEAUTY
	call QoL_Tidal_Tower_Enter
	trainerbattle_no_intro TRAINER_SEIKA_LEADER_AYAME, QoL_Tidal_Tower_Text_Lose
	goto QoL_Tidal_Tower_After

QoL_Tidal_Tower_Boss22::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_EXPERT_M
	call QoL_Tidal_Tower_Enter
	trainerbattle_no_intro TRAINER_SEIKA_LEADER_RIME, QoL_Tidal_Tower_Text_Lose
	goto QoL_Tidal_Tower_After

QoL_Tidal_Tower_Boss23::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_CHANNELER
	call QoL_Tidal_Tower_Enter
	trainerbattle_no_intro TRAINER_SEIKA_LEADER_TOMOE, QoL_Tidal_Tower_Text_Lose
	goto QoL_Tidal_Tower_After

QoL_Tidal_Tower_Boss24::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_EXPERT_M
	call QoL_Tidal_Tower_Enter
	trainerbattle_no_intro TRAINER_SEIKA_CHAMPION_SEIJI, QoL_Tidal_Tower_Text_Lose
	goto QoL_Tidal_Tower_After

QoL_Tidal_Tower_Enter::
	closemessage
	playse SE_WARP_IN
	clearflag FLAG_TEMP_11
	addobject LOCALID_TIDAL_BOSS
	delay 20
	turnobject LOCALID_PLAYER, DIR_EAST
	msgbox QoL_Tidal_Tower_Text_Next, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_QOL_TIDAL_NO_WHITEOUT
	return

QoL_Tidal_Tower_After::
	clearflag FLAG_QOL_TIDAL_NO_WHITEOUT
	specialvar VAR_TEMP_4, GetBattleOutcome
	copyvar VAR_0x8006, VAR_TEMP_3
	special QoL_BossTowerAfter
	removeobject LOCALID_TIDAL_BOSS
	turnobject LOCALID_PLAYER, DIR_NORTH
	goto_if_ne VAR_TEMP_4, B_OUTCOME_WON, QoL_Tidal_Tower_Lost
	addvar VAR_TEMP_1, 1
	goto_if_eq VAR_TEMP_1, 3, QoL_Tidal_Tower_Landing1
	goto_if_eq VAR_TEMP_1, 6, QoL_Tidal_Tower_Landing2
	goto_if_eq VAR_TEMP_1, 9, QoL_Tidal_Tower_Landing3
	goto_if_eq VAR_TEMP_1, 10, QoL_Tidal_Tower_Top
	goto QoL_Tidal_Tower_Round

QoL_Tidal_Tower_Landing1::
	giveitem ITEM_BOTTLE_CAP
	goto QoL_Tidal_Tower_Rest

QoL_Tidal_Tower_Landing2::
	giveitem ITEM_GOLD_BOTTLE_CAP
	goto QoL_Tidal_Tower_Rest

QoL_Tidal_Tower_Landing3::
	giveitem ITEM_RARE_CANDY, 5
QoL_Tidal_Tower_Rest::
	special HealPlayerParty
	playfanfare MUS_HEAL
	waitfanfare
	msgbox QoL_Tidal_Tower_Text_Rest, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, QoL_Tidal_Tower_Round
QoL_Tidal_Tower_Bye::
	msgbox QoL_Tidal_Tower_Text_Bye, MSGBOX_DEFAULT
	release
	end

QoL_Tidal_Tower_Top::
	special HealPlayerParty
	playfanfare MUS_OBTAIN_BADGE
	msgbox QoL_Tidal_Tower_Text_Top, MSGBOX_DEFAULT
	waitfanfare
	giveitem ITEM_ABILITY_PATCH
	goto_if_set FLAG_QOL_TIDAL_TOWER_WON, QoL_Tidal_Tower_Bye
	setflag FLAG_QOL_TIDAL_TOWER_WON
	giveitem ITEM_MASTER_BALL
	goto QoL_Tidal_Tower_Bye

QoL_Tidal_Tower_Lost::
	special HealPlayerParty
	msgbox QoL_Tidal_Tower_Text_Lost, MSGBOX_DEFAULT
	release
	end

QoL_Tidal_Tower_Closed::
	msgbox QoL_Tidal_Tower_Text_Closed, MSGBOX_DEFAULT
	release
	end

QoL_Tidal_Tower_Text_Hello::
	.string "Welcome to the BOSS TOWER!\p"
	.string "Ten battles: three LEADERS each\n"
	.string "from KANTO, HOENN and SEIKA, then\l"
	.string "the CHAMPION.\p"
	.string "They start at Lv. 70 and get\n"
	.string "stronger. You rest every third\l"
	.string "win. Your partner may join you.\p"
	.string "Will you climb?$"
	.string "{JPN}{JPN}ボスタワーへ　ようこそ！\p"
	.string "カントー　ホウエン　セイカの　リーダー\n"
	.string "3にんずつ　さいごに　チャンピオン。　ぜんぶで\l"
	.string "10せんです。\p"
	.string "レベル70から　だんだん　つよく　なります。\n"
	.string "3せんごとに　かいふくします。\p"
	.string "のぼりますか？$"

QoL_Tidal_Tower_Text_Closed::
	.string "Welcome to the BOSS TOWER!\p"
	.string "Only the CHAMPION of KANTO, HOENN\n"
	.string "and SEIKA may climb. Come back\l"
	.string "when that's you!$"
	.string "{JPN}{JPN}ボスタワーへ　ようこそ！\p"
	.string "カントーと　ホウエンと　セイカの\n"
	.string "チャンピオンだけが　のぼれます。　また　どうぞ！$"

QoL_Tidal_Tower_Text_Next::
	.string "Battle {STR_VAR_2}!\n"
	.string "Here comes {STR_VAR_1}!$"
	.string "{JPN}{JPN}だい{STR_VAR_2}せん！\n"
	.string "{STR_VAR_1}の　とうじょう！$"

QoL_Tidal_Tower_Text_Lose::
	.string "Magnificent! Go on, climb higher!$"
	.string "{JPN}{JPN}みごと！　もっと　うえへ　すすめ！$"

QoL_Tidal_Tower_Text_Rest::
	.string "Your POKéMON are rested.\n"
	.string "Keep climbing?$"
	.string "{JPN}{JPN}ポケモンは　かいふくしました。\n"
	.string "つづけますか？$"

QoL_Tidal_Tower_Text_Top::
	.string "You reached the top! Three regions\n"
	.string "of LEADERS, and a CHAMPION!\p"
	.string "The tower salutes you!$"
	.string "{JPN}{JPN}ちょうじょうです！　3つの　ちほうの　リーダーと\n"
	.string "チャンピオンに　かちました！\p"
	.string "おめでとうございます！$"

QoL_Tidal_Tower_Text_Lost::
	.string "So close! Your POKéMON are healed.\n"
	.string "The tower will be waiting.$"
	.string "{JPN}{JPN}おしかった！　ポケモンは　かいふくしました。\n"
	.string "また　ちょうせんしてください。$"

QoL_Tidal_Tower_Text_Bye::
	.string "The BOSS TOWER is always open to\n"
	.string "you.$"
	.string "{JPN}{JPN}いつでも　おまちしております。$"
