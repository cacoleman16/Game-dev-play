Veiled_CupArena_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Veiled_CupArena_OnTransition
	.byte 0

Veiled_CupArena_OnTransition::
	setflag FLAG_TEMP_11
	clearflag FLAG_QOL_TIDAL_NO_WHITEOUT
	call_if_ge VAR_QOL_UMBRA, 3, Veiled_CupArena_NoOnyx
	call_if_lt VAR_QOL_UMBRA, 5, Veiled_CupArena_NoHost
	call_if_ge VAR_QOL_UMBRA, 4, Veiled_CupArena_NoBarrier
	end

Veiled_CupArena_NoOnyx::
	setflag FLAG_TEMP_1
	return

Veiled_CupArena_NoHost::
	setflag FLAG_TEMP_2
	return

Veiled_CupArena_NoBarrier::
	setflag FLAG_TEMP_3
	return

Veiled_CupArena_EventScript_Onyx::
	msgbox Veiled_CupArena_Text_Onyx, MSGBOX_NPC
	end

Veiled_CupArena_Text_Onyx::
	.string "Oh! A CHAMPION, here already? I'm\n"
	.string "MADAM ONYX. The CUP is my little\l"
	.string "gift to the world of TRAINERS.\p"
	.string "Eight CHAMPIONS and their very best\n"
	.string "POKéMON, all under one roof. I can\l"
	.string "hardly sleep!\p"
	.string "We're not open yet. Do enjoy the\n"
	.string "islands, won't you?$"
	.string "{JPN}{JPN}あら！　もう　チャンピオンが？　わたくしは\n"
	.string "マダム・オニキス。　この　カップは　トレーナーの\l"
	.string "みなさまへの　おくりもの。\p"
	.string "8にんの　チャンピオンと　さいこうの　ポケモンが\n"
	.string "ひとつ　やねの　したに。　ねむれませんわ！\p"
	.string "まだ　じゅんびちゅうですの。　しまの　かんこうを\n"
	.string "どうぞ。$"

Veiled_CupArena_EventScript_Barrier::
	lockall
	playse SE_BOO
	call_if_lt VAR_QOL_UMBRA, 3, Veiled_CupArena_BarrierEarly
	call_if_eq VAR_QOL_UMBRA, 3, Veiled_CupArena_BarrierLate
	releaseall
	end

Veiled_CupArena_BarrierEarly::
	msgbox Veiled_CupArena_Text_BarrierEarly, MSGBOX_DEFAULT
	return

Veiled_CupArena_BarrierLate::
	msgbox Veiled_CupArena_Text_BarrierLate, MSGBOX_DEFAULT
	return

Veiled_CupArena_Text_BarrierEarly::
	.string "“STAFF ONLY.” Violet light shimmers\n"
	.string "in front of the door.$"
	.string "{JPN}{JPN}「かんけいしゃ　いがい　たちいり　きんし」\n"
	.string "ドアの　まえで　むらさきの　ひかりが\l"
	.string "ゆれている。$"

Veiled_CupArena_Text_BarrierLate::
	.string "ONYX is gone. A wall of rift light\n"
	.string "seals the door behind the arena.\p"
	.string "The SCHOLAR by the MIRAGE DUNGEON\n"
	.string "studies light like this.$"
	.string "{JPN}{JPN}オニキスは　いない。　ドアは　さけめの　ひかりで\n"
	.string "ふさがれている。\p"
	.string "まぼろしダンジョンの　がくしゃなら　くわしい\n"
	.string "はずだ。$"

Veiled_CupArena_EventScript_Host::
	lock
	faceplayer
	special QoL_CupRule
	copyvar VAR_TEMP_5, VAR_0x8005
	copyvar VAR_TEMP_6, VAR_RESULT
	msgbox Veiled_CupArena_Text_Host, MSGBOX_DEFAULT
	switch VAR_TEMP_6
	case 0, Veiled_CupArena_Rule0
	case 1, Veiled_CupArena_Rule1
	case 2, Veiled_CupArena_Rule2
	case 3, Veiled_CupArena_Rule3
	case 4, Veiled_CupArena_Rule4
	end

Veiled_CupArena_Rule0::
	msgbox Veiled_CupArena_Text_Rule0, MSGBOX_DEFAULT
	goto Veiled_CupArena_Ask

Veiled_CupArena_Rule1::
	msgbox Veiled_CupArena_Text_Rule1, MSGBOX_DEFAULT
	goto Veiled_CupArena_Ask

Veiled_CupArena_Rule2::
	msgbox Veiled_CupArena_Text_Rule2, MSGBOX_DEFAULT
	goto Veiled_CupArena_Ask

Veiled_CupArena_Rule3::
	msgbox Veiled_CupArena_Text_Rule3, MSGBOX_DEFAULT
	goto Veiled_CupArena_Ask

Veiled_CupArena_Rule4::
	msgbox Veiled_CupArena_Text_Rule4, MSGBOX_DEFAULT
	goto Veiled_CupArena_Ask

Veiled_CupArena_Ask::
	goto_if_eq VAR_TEMP_5, FALSE, Veiled_CupArena_CantEnter
	msgbox Veiled_CupArena_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Veiled_CupArena_Bye
	special QoL_CupDraw
	setvar VAR_TEMP_1, 0
Veiled_CupArena_Round::
	special HealPlayerParty
	copyvar VAR_0x8004, VAR_TEMP_1
	special QoL_CupPick
	copyvar VAR_TEMP_2, VAR_0x8005
	copyvar VAR_TEMP_3, VAR_0x8006
	switch VAR_TEMP_1
	case 0, Veiled_CupArena_Quarter
	case 1, Veiled_CupArena_Semi
	msgbox Veiled_CupArena_Text_Final, MSGBOX_DEFAULT
	goto Veiled_CupArena_Enter
Veiled_CupArena_Quarter::
	msgbox Veiled_CupArena_Text_Quarter, MSGBOX_DEFAULT
	goto Veiled_CupArena_Enter
Veiled_CupArena_Semi::
	msgbox Veiled_CupArena_Text_Semi, MSGBOX_DEFAULT
Veiled_CupArena_Enter::
	closemessage
	switch VAR_TEMP_2
	case 0, Veiled_CupArena_Cup0
	case 1, Veiled_CupArena_Cup1
	case 2, Veiled_CupArena_Cup2
	case 3, Veiled_CupArena_Cup3
	case 4, Veiled_CupArena_Cup4
	case 5, Veiled_CupArena_Cup5
	case 6, Veiled_CupArena_Cup6
	case 7, Veiled_CupArena_Cup7
	case 8, Veiled_CupArena_Cup8
	case 9, Veiled_CupArena_Cup9
	case 10, Veiled_CupArena_Cup10
	case 11, Veiled_CupArena_Cup11
	case 12, Veiled_CupArena_Cup12
	case 13, Veiled_CupArena_Cup13
	case 14, Veiled_CupArena_Cup14
	case 15, Veiled_CupArena_Cup15
	case 16, Veiled_CupArena_Cup16
	case 17, Veiled_CupArena_Cup17
	end

Veiled_CupArena_Cup0::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_BLUE
	call Veiled_CupArena_Show
	trainerbattle_no_intro TRAINER_CHAMPION_REMATCH_SQUIRTLE, Veiled_CupArena_Text_CupLose
	goto Veiled_CupArena_After

Veiled_CupArena_Cup1::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_STEVEN
	call Veiled_CupArena_Show
	trainerbattle_no_intro TRAINER_STEVEN, Veiled_CupArena_Text_CupLose
	goto Veiled_CupArena_After

Veiled_CupArena_Cup2::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_WALLACE
	call Veiled_CupArena_Show
	trainerbattle_no_intro TRAINER_WALLACE, Veiled_CupArena_Text_CupLose
	goto Veiled_CupArena_After

Veiled_CupArena_Cup3::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_WALLY
	call Veiled_CupArena_Show
	trainerbattle_no_intro TRAINER_WALLY_VR_5, Veiled_CupArena_Text_CupLose
	goto Veiled_CupArena_After

Veiled_CupArena_Cup4::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_EXPERT_M
	call Veiled_CupArena_Show
	trainerbattle_no_intro TRAINER_SEIKA_CHAMPION_SEIJI, Veiled_CupArena_Text_CupLose
	goto Veiled_CupArena_After

Veiled_CupArena_Cup5::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_BEAUTY
	call Veiled_CupArena_Show
	trainerbattle_no_intro TRAINER_SKYRIFT_VEGA, Veiled_CupArena_Text_CupLose
	goto Veiled_CupArena_After

Veiled_CupArena_Cup6::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_COOLTRAINER_M
	call Veiled_CupArena_Show
	trainerbattle_no_intro TRAINER_SKYRIFT_SIRIUS, Veiled_CupArena_Text_CupLose
	goto Veiled_CupArena_After

Veiled_CupArena_Cup7::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_HIKER_FRLG
	call Veiled_CupArena_Show
	trainerbattle_no_intro TRAINER_NOVA_ALTAIR_BIRTH_ISLAND, Veiled_CupArena_Text_CupLose
	goto Veiled_CupArena_After

Veiled_CupArena_Cup8::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_HEX_MANIAC
	call Veiled_CupArena_Show
	trainerbattle_no_intro TRAINER_NOVA_DENEB_BIRTH_ISLAND, Veiled_CupArena_Text_CupLose
	goto Veiled_CupArena_After

Veiled_CupArena_Cup9::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_LASS_FRLG
	call Veiled_CupArena_Show
	trainerbattle_no_intro TRAINER_VEILED_MIRA, Veiled_CupArena_Text_CupLose
	goto Veiled_CupArena_After

Veiled_CupArena_Cup10::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_MISTY
	call Veiled_CupArena_Show
	trainerbattle_no_intro TRAINER_LEADER_MISTY, Veiled_CupArena_Text_CupLose
	goto Veiled_CupArena_After

Veiled_CupArena_Cup11::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_LT_SURGE
	call Veiled_CupArena_Show
	trainerbattle_no_intro TRAINER_LEADER_LT_SURGE, Veiled_CupArena_Text_CupLose
	goto Veiled_CupArena_After

Veiled_CupArena_Cup12::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_ERIKA
	call Veiled_CupArena_Show
	trainerbattle_no_intro TRAINER_LEADER_ERIKA, Veiled_CupArena_Text_CupLose
	goto Veiled_CupArena_After

Veiled_CupArena_Cup13::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_SABRINA
	call Veiled_CupArena_Show
	trainerbattle_no_intro TRAINER_LEADER_SABRINA, Veiled_CupArena_Text_CupLose
	goto Veiled_CupArena_After

Veiled_CupArena_Cup14::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_BLAINE
	call Veiled_CupArena_Show
	trainerbattle_no_intro TRAINER_LEADER_BLAINE, Veiled_CupArena_Text_CupLose
	goto Veiled_CupArena_After

Veiled_CupArena_Cup15::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_BRAWLY
	call Veiled_CupArena_Show
	trainerbattle_no_intro TRAINER_BRAWLY_5, Veiled_CupArena_Text_CupLose
	goto Veiled_CupArena_After

Veiled_CupArena_Cup16::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_WINONA
	call Veiled_CupArena_Show
	trainerbattle_no_intro TRAINER_WINONA_5, Veiled_CupArena_Text_CupLose
	goto Veiled_CupArena_After

Veiled_CupArena_Cup17::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_FLANNERY
	call Veiled_CupArena_Show
	trainerbattle_no_intro TRAINER_FLANNERY_5, Veiled_CupArena_Text_CupLose
	goto Veiled_CupArena_After

Veiled_CupArena_Show::
	playse SE_WARP_IN
	clearflag FLAG_TEMP_11
	addobject LOCALID_VEILED_CUP_RIVAL
	turnobject LOCALID_PLAYER, DIR_EAST
	delay 40
	setflag FLAG_QOL_TIDAL_NO_WHITEOUT
	return

Veiled_CupArena_After::
	clearflag FLAG_QOL_TIDAL_NO_WHITEOUT
	specialvar VAR_TEMP_4, GetBattleOutcome
	copyvar VAR_0x8006, VAR_TEMP_3
	special QoL_CupAfter
	removeobject LOCALID_VEILED_CUP_RIVAL
	setflag FLAG_TEMP_11
	turnobject LOCALID_PLAYER, DIR_NORTH
	goto_if_ne VAR_TEMP_4, B_OUTCOME_WON, Veiled_CupArena_Lost
	addvar VAR_TEMP_1, 1
	goto_if_lt VAR_TEMP_1, 3, Veiled_CupArena_Round
	special HealPlayerParty
	special QoL_CupWon
	playfanfare MUS_OBTAIN_BADGE
	message Veiled_CupArena_Text_Won
	waitmessage
	waitfanfare
	waitbuttonpress
	addmoney 30000
	giveitem ITEM_GOLD_BOTTLE_CAP
	giveitem ITEM_EXP_CANDY_XL, 3
	goto_if_set FLAG_QOL_VEILED_CUP, Veiled_CupArena_Bye
	giveitem ITEM_MASTER_BALL
	msgbox Veiled_CupArena_Text_FirstWin, MSGBOX_DEFAULT
	givemon SPECIES_DREEPY, 30, shinyMode=SHINY_MODE_ALWAYS
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Veiled_CupArena_Bye
	setflag FLAG_QOL_VEILED_CUP
	playfanfare MUS_RG_OBTAIN_KEY_ITEM
	message Veiled_CupArena_Text_GotDreepy
	waitmessage
	waitfanfare
	waitbuttonpress
Veiled_CupArena_Bye::
	msgbox Veiled_CupArena_Text_Bye, MSGBOX_DEFAULT
	release
	end

Veiled_CupArena_CantEnter::
	msgbox Veiled_CupArena_Text_CantEnter, MSGBOX_DEFAULT
	release
	end

Veiled_CupArena_Lost::
	special HealPlayerParty
	msgbox Veiled_CupArena_Text_Lost, MSGBOX_DEFAULT
	release
	end

Veiled_CupArena_Text_Host::
	.string "Welcome to the CHAMPIONS' CUP! The\n"
	.string "real one, this time.\p"
	.string "Eight TRAINERS, three rounds. The\n"
	.string "rules change every time! Today:$"
	.string "{JPN}{JPN}チャンピオンズカップへ　ようこそ！　こんどは\n"
	.string "ほんものです。\p"
	.string "8にん　3かいせん。　ルールは　まいかい\n"
	.string "かわります！　きょうは‥$"

Veiled_CupArena_Text_Rule0::
	.string "OPEN CUP!\p"
	.string "Anything goes!$"
	.string "{JPN}{JPN}オープンカップ\p"
	.string "なんでも　あり！$"

Veiled_CupArena_Text_Rule1::
	.string "LITTLE CUP!\p"
	.string "Only POKéMON that have not evolved,\n"
	.string "but still can.$"
	.string "{JPN}{JPN}リトルカップ\p"
	.string "まだ　しんかして　いないが　しんかできる\n"
	.string "ポケモンだけ。$"

Veiled_CupArena_Text_Rule2::
	.string "ONE-TYPE CUP!\p"
	.string "Your whole team must share a type\n"
	.string "with its first POKéMON.$"
	.string "{JPN}{JPN}タイプカップ\p"
	.string "てもち　ぜんぶが　せんとうの　ポケモンと　おなじ\n"
	.string "タイプを　もつこと。$"

Veiled_CupArena_Text_Rule3::
	.string "DOUBLES CUP!\p"
	.string "Two at a time. Bring two or more!$"
	.string "{JPN}{JPN}ダブルカップ\p"
	.string "2ひきずつ　たたかう。　2ひき　いじょう\n"
	.string "ひつよう！$"

Veiled_CupArena_Text_Rule4::
	.string "NO-LEGENDS CUP!\p"
	.string "LEGENDARY, MYTHICAL, ULTRA BEAST\n"
	.string "and PARADOX POKéMON stay home.$"
	.string "{JPN}{JPN}でんせつ　きんしカップ\p"
	.string "でんせつ　まぼろし　ウルトラビースト\n"
	.string "パラドックスは　つかえない。$"

Veiled_CupArena_Text_Ask::
	.string "Your team may enter. Opponents\n"
	.string "match your strongest POKéMON's\l"
	.string "level.\p"
	.string "Will you compete?$"
	.string "{JPN}{JPN}さんかできます。　あいては　あなたの　いちばん\n"
	.string "つよい　ポケモンの　レベルに　あわせます。\p"
	.string "でますか？$"

Veiled_CupArena_Text_CantEnter::
	.string "Your team doesn't fit today's\n"
	.string "rules. Change it with your BOX\l"
	.string "LINK, or try again later!$"
	.string "{JPN}{JPN}いまの　てもちでは　ルールに　あいません。\n"
	.string "ボックスリンクで　かえるか　また　どうぞ！$"

Veiled_CupArena_Text_Quarter::
	.string "QUARTERFINAL!\n"
	.string "Your opponent: {STR_VAR_1}!$"
	.string "{JPN}{JPN}じゅんじゅんけっしょう！\n"
	.string "あいては　{STR_VAR_1}！$"

Veiled_CupArena_Text_Semi::
	.string "SEMIFINAL! {STR_VAR_1}, who beat\n"
	.string "{STR_VAR_2}, steps up!$"
	.string "{JPN}{JPN}じゅんけっしょう！　{STR_VAR_2}を\n"
	.string "やぶった　{STR_VAR_1}の　とうじょう！$"

Veiled_CupArena_Text_Final::
	.string "THE FINAL! {STR_VAR_1} beat\n"
	.string "{STR_VAR_2} to get here!$"
	.string "{JPN}{JPN}けっしょう！　{STR_VAR_2}を　やぶった\n"
	.string "{STR_VAR_1}と　たいせん！$"

Veiled_CupArena_Text_CupLose::
	.string "What a match! Go win this thing!$"
	.string "{JPN}{JPN}いい　しょうぶだった！　ゆうしょう　しろよ！$"

Veiled_CupArena_Text_Lost::
	.string "Out of the bracket! Your POKéMON\n"
	.string "are healed. Next time, CHAMPION.$"
	.string "{JPN}{JPN}ざんねん　はいたいです！　ポケモンは\n"
	.string "かいふくしました。　また　どうぞ。$"

Veiled_CupArena_Text_Won::
	.string "YOU WIN THE CHAMPIONS' CUP!\n"
	.string "CUPS WON: {STR_VAR_1}$"
	.string "{JPN}{JPN}チャンピオンズカップ　ゆうしょう！\n"
	.string "ゆうしょう　{STR_VAR_1}かい$"

Veiled_CupArena_Text_FirstWin::
	.string "And for a first-time winner, a rare\n"
	.string "partner!$"
	.string "{JPN}{JPN}はじめての　ゆうしょうには　めずらしい\n"
	.string "パートナーを！$"

Veiled_CupArena_Text_GotDreepy::
	.string "{PLAYER} received a shiny DREEPY!$"
	.string "{JPN}{JPN}{PLAYER}は　いろちがいの　ドラメシヤを\n"
	.string "もらった！$"

Veiled_CupArena_Text_Bye::
	.string "The CUP will be waiting for you!$"
	.string "{JPN}{JPN}いつでも　おまちしております！$"
