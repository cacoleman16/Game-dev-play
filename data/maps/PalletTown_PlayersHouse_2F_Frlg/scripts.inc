PalletTown_PlayersHouse_2F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PalletTown_PlayersHouse_2F_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, PalletTown_PlayersHouse_2F_OnWarp
	.byte 0

PalletTown_PlayersHouse_2F_OnTransition::
	call_if_eq VAR_MAP_SCENE_PALLET_TOWN_PLAYERS_HOUSE_2F, 0, PalletTown_PlayersHouse_2F_EventScript_SetRespawn
	end

PalletTown_PlayersHouse_2F_EventScript_SetRespawn::
	setrespawn HEAL_LOCATION_PALLET_TOWN
	return

PalletTown_PlayersHouse_2F_OnWarp::
	map_script_2 VAR_MAP_SCENE_PALLET_TOWN_PLAYERS_HOUSE_2F, 0, PalletTown_PlayersHouse_2F_FirstWarpIn
	.2byte 0

PalletTown_PlayersHouse_2F_FirstWarpIn::
	turnobject LOCALID_PLAYER, DIR_NORTH
	setvar VAR_MAP_SCENE_PALLET_TOWN_PLAYERS_HOUSE_2F, 1
	end

@ [QoL] Challenge settings: the NES in your bedroom opens a menu that switches
@ the optional rules on and off. Each entry shows its current state; pick one
@ to flip it, or DONE / B to leave. The
@ GAME SETTINGS key item opens the same menu anywhere (so no VAR_TEMPs here).
PalletTown_PlayersHouse_2F_EventScript_NES::
	lockall
	msgbox PalletTown_PlayersHouse_2F_Text_PlayedWithNES, MSGBOX_DEFAULT
	setvar VAR_0x8009, 0 @ the menu reopens on the last setting picked
PalletTown_PlayersHouse_2F_EventScript_NESMenu::
	message PalletTown_PlayersHouse_2F_Text_PickSetting
	waitmessage
	call_if_set FLAG_QOL_NUZLOCKE, PalletTown_PlayersHouse_2F_EventScript_PushNuzlockeOn
	call_if_unset FLAG_QOL_NUZLOCKE, PalletTown_PlayersHouse_2F_EventScript_PushNuzlockeOff
	call_if_set FLAG_QOL_RANDOMIZER, PalletTown_PlayersHouse_2F_EventScript_PushRandomizerOn
	call_if_unset FLAG_QOL_RANDOMIZER, PalletTown_PlayersHouse_2F_EventScript_PushRandomizerOff
	call_if_eq VAR_QOL_DIFFICULTY, QOL_DIFFICULTY_HARD, PalletTown_PlayersHouse_2F_EventScript_PushHardOn
	call_if_ne VAR_QOL_DIFFICULTY, QOL_DIFFICULTY_HARD, PalletTown_PlayersHouse_2F_EventScript_PushHardOff
	call_if_set FLAG_QOL_LEVEL_CAPS, PalletTown_PlayersHouse_2F_EventScript_PushCapsOn
	call_if_unset FLAG_QOL_LEVEL_CAPS, PalletTown_PlayersHouse_2F_EventScript_PushCapsOff
	call_if_unset FLAG_QOL_FOLLOWERS_OFF, PalletTown_PlayersHouse_2F_EventScript_PushFollowersOn
	call_if_set FLAG_QOL_FOLLOWERS_OFF, PalletTown_PlayersHouse_2F_EventScript_PushFollowersOff
	call_if_set FLAG_QOL_VISIBLE_WILD, PalletTown_PlayersHouse_2F_EventScript_PushVisibleWildOn
	call_if_unset FLAG_QOL_VISIBLE_WILD, PalletTown_PlayersHouse_2F_EventScript_PushVisibleWildOff
	call PalletTown_PlayersHouse_2F_EventScript_PushShiny
	call QoL_EventScript_PushExpSpeed
	call QoL_EventScript_PushMatch
	dynmultipush PalletTown_PlayersHouse_2F_Text_Done, 9
	dynmultistack 0, 0, FALSE, 6, FALSE, VAR_0x8009, DYN_MULTICHOICE_CB_NONE
	copyvar VAR_0x8009, VAR_RESULT
	switch VAR_RESULT
	case 0, PalletTown_PlayersHouse_2F_EventScript_ToggleNuzlocke
	case 1, PalletTown_PlayersHouse_2F_EventScript_ToggleCaps
	case 2, PalletTown_PlayersHouse_2F_EventScript_ToggleFollowers
	case 3, PalletTown_PlayersHouse_2F_EventScript_ToggleRandomizer
	case 4, PalletTown_PlayersHouse_2F_EventScript_ToggleHard
	case 5, PalletTown_PlayersHouse_2F_EventScript_ToggleVisibleWild
	case 6, PalletTown_PlayersHouse_2F_EventScript_ToggleShiny
	case 7, PalletTown_PlayersHouse_2F_EventScript_ExpSpeed
	case 8, PalletTown_PlayersHouse_2F_EventScript_Match
	msgbox PalletTown_PlayersHouse_2F_Text_SettingsSaved, MSGBOX_DEFAULT
	releaseall
	end

PalletTown_PlayersHouse_2F_EventScript_ExpSpeed::
	call QoL_EventScript_NextExpSpeed
	goto PalletTown_PlayersHouse_2F_EventScript_NESMenu

PalletTown_PlayersHouse_2F_EventScript_Match::
	call QoL_EventScript_NextMatch
	goto PalletTown_PlayersHouse_2F_EventScript_NESMenu

PalletTown_PlayersHouse_2F_EventScript_PushNuzlockeOn::
	dynmultipush PalletTown_PlayersHouse_2F_Text_NuzlockeOn, 0
	return

PalletTown_PlayersHouse_2F_EventScript_PushNuzlockeOff::
	dynmultipush PalletTown_PlayersHouse_2F_Text_NuzlockeOff, 0
	return

PalletTown_PlayersHouse_2F_EventScript_PushRandomizerOn::
	dynmultipush PalletTown_PlayersHouse_2F_Text_RandomizerOn, 3
	return

PalletTown_PlayersHouse_2F_EventScript_PushRandomizerOff::
	dynmultipush PalletTown_PlayersHouse_2F_Text_RandomizerOff, 3
	return

PalletTown_PlayersHouse_2F_EventScript_PushHardOn::
	dynmultipush PalletTown_PlayersHouse_2F_Text_HardOn, 4
	return

PalletTown_PlayersHouse_2F_EventScript_PushHardOff::
	dynmultipush PalletTown_PlayersHouse_2F_Text_HardOff, 4
	return

PalletTown_PlayersHouse_2F_EventScript_PushCapsOn::
	dynmultipush PalletTown_PlayersHouse_2F_Text_CapsOn, 1
	return

PalletTown_PlayersHouse_2F_EventScript_PushCapsOff::
	dynmultipush PalletTown_PlayersHouse_2F_Text_CapsOff, 1
	return

PalletTown_PlayersHouse_2F_EventScript_PushFollowersOn::
	dynmultipush PalletTown_PlayersHouse_2F_Text_FollowersOn, 2
	return

PalletTown_PlayersHouse_2F_EventScript_PushFollowersOff::
	dynmultipush PalletTown_PlayersHouse_2F_Text_FollowersOff, 2
	return

@ Nuzlocke: explain the rules before turning it on.
PalletTown_PlayersHouse_2F_EventScript_ToggleNuzlocke::
	goto_if_set FLAG_QOL_NUZLOCKE, PalletTown_PlayersHouse_2F_EventScript_NuzlockeOff
	msgbox PalletTown_PlayersHouse_2F_Text_NuzlockeRules, MSGBOX_DEFAULT
	msgbox PalletTown_PlayersHouse_2F_Text_TurnNuzlockeOn, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PalletTown_PlayersHouse_2F_EventScript_NESMenu
	setflag FLAG_QOL_NUZLOCKE
	goto PalletTown_PlayersHouse_2F_EventScript_NESMenu

PalletTown_PlayersHouse_2F_EventScript_NuzlockeOff::
	msgbox PalletTown_PlayersHouse_2F_Text_TurnNuzlockeOff, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PalletTown_PlayersHouse_2F_EventScript_NESMenu
	clearflag FLAG_QOL_NUZLOCKE
	goto PalletTown_PlayersHouse_2F_EventScript_NESMenu

@ Randomizer: best switched on before choosing a starter.
PalletTown_PlayersHouse_2F_EventScript_ToggleRandomizer::
	goto_if_set FLAG_QOL_RANDOMIZER, PalletTown_PlayersHouse_2F_EventScript_RandomizerOff
	msgbox PalletTown_PlayersHouse_2F_Text_RandomizerRules, MSGBOX_DEFAULT
	msgbox PalletTown_PlayersHouse_2F_Text_TurnRandomizerOn, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PalletTown_PlayersHouse_2F_EventScript_NESMenu
	setflag FLAG_QOL_RANDOMIZER
	goto PalletTown_PlayersHouse_2F_EventScript_NESMenu

PalletTown_PlayersHouse_2F_EventScript_RandomizerOff::
	msgbox PalletTown_PlayersHouse_2F_Text_TurnRandomizerOff, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PalletTown_PlayersHouse_2F_EventScript_NESMenu
	clearflag FLAG_QOL_RANDOMIZER
	goto PalletTown_PlayersHouse_2F_EventScript_NESMenu

@ Hard mode: gym leaders, the Elite Four and the Champion use their HARD MODE
@ teams from src/data/trainers_frlg.party.
PalletTown_PlayersHouse_2F_EventScript_ToggleHard::
	goto_if_eq VAR_QOL_DIFFICULTY, QOL_DIFFICULTY_HARD, PalletTown_PlayersHouse_2F_EventScript_HardOff
	msgbox PalletTown_PlayersHouse_2F_Text_HardRules, MSGBOX_DEFAULT
	msgbox PalletTown_PlayersHouse_2F_Text_TurnHardOn, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PalletTown_PlayersHouse_2F_EventScript_NESMenu
	setvar VAR_QOL_DIFFICULTY, QOL_DIFFICULTY_HARD
	goto PalletTown_PlayersHouse_2F_EventScript_NESMenu

PalletTown_PlayersHouse_2F_EventScript_HardOff::
	setvar VAR_QOL_DIFFICULTY, QOL_DIFFICULTY_NORMAL
	goto PalletTown_PlayersHouse_2F_EventScript_NESMenu

PalletTown_PlayersHouse_2F_EventScript_ToggleCaps::
	goto_if_set FLAG_QOL_LEVEL_CAPS, PalletTown_PlayersHouse_2F_EventScript_CapsOff
	msgbox PalletTown_PlayersHouse_2F_Text_CapsExplain, MSGBOX_DEFAULT
	setflag FLAG_QOL_LEVEL_CAPS
	goto PalletTown_PlayersHouse_2F_EventScript_NESMenu

PalletTown_PlayersHouse_2F_EventScript_CapsOff::
	clearflag FLAG_QOL_LEVEL_CAPS
	goto PalletTown_PlayersHouse_2F_EventScript_NESMenu

PalletTown_PlayersHouse_2F_EventScript_ToggleFollowers::
	goto_if_set FLAG_QOL_FOLLOWERS_OFF, PalletTown_PlayersHouse_2F_EventScript_FollowersOn
	setflag FLAG_QOL_FOLLOWERS_OFF
	updatefollowingmon
	goto PalletTown_PlayersHouse_2F_EventScript_NESMenu

PalletTown_PlayersHouse_2F_EventScript_FollowersOn::
	clearflag FLAG_QOL_FOLLOWERS_OFF
	updatefollowingmon
	goto PalletTown_PlayersHouse_2F_EventScript_NESMenu

PalletTown_PlayersHouse_2F_EventScript_PushVisibleWildOn::
	dynmultipush PalletTown_PlayersHouse_2F_Text_VisibleWildOn, 5
	return

PalletTown_PlayersHouse_2F_EventScript_PushVisibleWildOff::
	dynmultipush PalletTown_PlayersHouse_2F_Text_VisibleWildOff, 5
	return

@ Visible wild POKéMON: they walk around in the grass, caves and water, and
@ you battle the ones you touch. No random battles while it's on.
@ STARFALL ISLE always works this way.
PalletTown_PlayersHouse_2F_EventScript_ToggleVisibleWild::
	goto_if_set FLAG_QOL_VISIBLE_WILD, PalletTown_PlayersHouse_2F_EventScript_VisibleWildOff
	msgbox PalletTown_PlayersHouse_2F_Text_VisibleWildExplain, MSGBOX_DEFAULT
	setflag FLAG_QOL_VISIBLE_WILD
	goto PalletTown_PlayersHouse_2F_EventScript_NESMenu

PalletTown_PlayersHouse_2F_EventScript_VisibleWildOff::
	clearflag FLAG_QOL_VISIBLE_WILD
	goto PalletTown_PlayersHouse_2F_EventScript_NESMenu

@ [QoL] SHINY ODDS: NORMAL (1 in 4096) -> x8 (about 1 in 512) -> x32 (about
@ 1 in 128) -> NORMAL. The SHINY CHARM and the other boosts stack on top.
PalletTown_PlayersHouse_2F_EventScript_PushShiny::
	goto_if_set FLAG_QOL_SHINY_X32, PalletTown_PlayersHouse_2F_EventScript_PushShinyX32
	goto_if_set FLAG_QOL_SHINY_X8, PalletTown_PlayersHouse_2F_EventScript_PushShinyX8
	dynmultipush PalletTown_PlayersHouse_2F_Text_ShinyNormal, 6
	return

PalletTown_PlayersHouse_2F_EventScript_PushShinyX8::
	dynmultipush PalletTown_PlayersHouse_2F_Text_ShinyX8, 6
	return

PalletTown_PlayersHouse_2F_EventScript_PushShinyX32::
	dynmultipush PalletTown_PlayersHouse_2F_Text_ShinyX32, 6
	return

PalletTown_PlayersHouse_2F_EventScript_ToggleShiny::
	goto_if_set FLAG_QOL_SHINY_X32, PalletTown_PlayersHouse_2F_EventScript_ShinyNormal
	goto_if_set FLAG_QOL_SHINY_X8, PalletTown_PlayersHouse_2F_EventScript_ShinyX32
	msgbox PalletTown_PlayersHouse_2F_Text_ShinyExplain, MSGBOX_DEFAULT
	setflag FLAG_QOL_SHINY_X8
	goto PalletTown_PlayersHouse_2F_EventScript_NESMenu

PalletTown_PlayersHouse_2F_EventScript_ShinyX32::
	clearflag FLAG_QOL_SHINY_X8
	setflag FLAG_QOL_SHINY_X32
	goto PalletTown_PlayersHouse_2F_EventScript_NESMenu

PalletTown_PlayersHouse_2F_EventScript_ShinyNormal::
	clearflag FLAG_QOL_SHINY_X8
	clearflag FLAG_QOL_SHINY_X32
	goto PalletTown_PlayersHouse_2F_EventScript_NESMenu

PalletTown_PlayersHouse_2F_EventScript_Sign::
	msgbox PalletTown_PlayersHouse_2F_Text_PressLRForHelp, MSGBOX_SIGN
	end

PalletTown_PlayersHouse_2F_Text_PlayedWithNES::
	.string "{PLAYER} played with the NES.\p"
	.string "…Okay!\n"
	.string "It's time to go!$"
	.string "{JPN}{JPN}{PLAYER}は　ファミコンで　あそんだ！\p"
	.string "‥よし！　そろそろ　でかけよう！$"

PalletTown_PlayersHouse_2F_Text_PressLRForHelp::
	.string "It's a posted notice…\p"
	.string "L Button: auto-run on/off.\n"
	.string "R Button: DexNav search.\p"
	.string "Challenge settings are on the NES.$"
	.string "{JPN}{JPN}なにか　はりがみが　してある‥\p"
	.string "Lボタン:オートダッシュ　オン/オフ\n"
	.string "Rボタン:ずかんナビで　さがす\p"
	.string "チャレンジの　せっていは　ファミコンで\n"
	.string "できます。$"

PalletTown_PlayersHouse_2F_Text_PickSetting::
	.string "Challenge settings.\n"
	.string "Pick one to switch it ON or OFF.$"
	.string "{JPN}{JPN}チャレンジの　せってい。　えらんだ　ものの\n"
	.string "オンと　オフを　きりかえます。$"

PalletTown_PlayersHouse_2F_Text_NuzlockeOn::
	.string "NUZLOCKE: ON$"
	.string "{JPN}{JPN}ナズロック:オン$"

PalletTown_PlayersHouse_2F_Text_NuzlockeOff::
	.string "NUZLOCKE: OFF$"
	.string "{JPN}{JPN}ナズロック:オフ$"

PalletTown_PlayersHouse_2F_Text_RandomizerOn::
	.string "RANDOMIZER: ON$"
	.string "{JPN}{JPN}ランダマイザー:オン$"

PalletTown_PlayersHouse_2F_Text_RandomizerOff::
	.string "RANDOMIZER: OFF$"
	.string "{JPN}{JPN}ランダマイザー:オフ$"

PalletTown_PlayersHouse_2F_Text_HardOn::
	.string "HARD MODE: ON$"
	.string "{JPN}{JPN}ハードモード:オン$"

PalletTown_PlayersHouse_2F_Text_HardOff::
	.string "HARD MODE: OFF$"
	.string "{JPN}{JPN}ハードモード:オフ$"

PalletTown_PlayersHouse_2F_Text_CapsOn::
	.string "LEVEL CAPS: ON$"
	.string "{JPN}{JPN}レベルキャップ:オン$"

PalletTown_PlayersHouse_2F_Text_CapsOff::
	.string "LEVEL CAPS: OFF$"
	.string "{JPN}{JPN}レベルキャップ:オフ$"

PalletTown_PlayersHouse_2F_Text_FollowersOn::
	.string "FOLLOWERS: ON$"
	.string "{JPN}{JPN}つれあるき:オン$"

PalletTown_PlayersHouse_2F_Text_FollowersOff::
	.string "FOLLOWERS: OFF$"
	.string "{JPN}{JPN}つれあるき:オフ$"

PalletTown_PlayersHouse_2F_Text_VisibleWildOn::
	.string "VISIBLE WILD: ON$"
	.string "{JPN}{JPN}シンボル:オン$"

PalletTown_PlayersHouse_2F_Text_VisibleWildOff::
	.string "VISIBLE WILD: OFF$"
	.string "{JPN}{JPN}シンボル:オフ$"

PalletTown_PlayersHouse_2F_Text_VisibleWildExplain::
	.string "With VISIBLE WILD ON, wild POKéMON\n"
	.string "roam the grass, caves and water.\p"
	.string "Walk into one to battle it, or walk\n"
	.string "around it. No surprise battles!$"
	.string "{JPN}{JPN}やせいシンボルが　オンだと　やせいの　ポケモンが\n"
	.string "くさむらや　どうくつ　みずの　うえを\l"
	.string "うろつきます。\p"
	.string "ふれると　バトル！　よければ　たたかわずに\n"
	.string "すみます。$"

PalletTown_PlayersHouse_2F_Text_ShinyNormal::
	.string "SHINY ODDS: NORMAL$"
	.string "{JPN}{JPN}いろちがい:ふつう$"

PalletTown_PlayersHouse_2F_Text_ShinyX8::
	.string "SHINY ODDS: x8$"
	.string "{JPN}{JPN}いろちがい:8ばい$"

PalletTown_PlayersHouse_2F_Text_ShinyX32::
	.string "SHINY ODDS: x32$"
	.string "{JPN}{JPN}いろちがい:32ばい$"

PalletTown_PlayersHouse_2F_Text_ShinyExplain::
	.string "SHINY ODDS makes shiny POKéMON\n"
	.string "easier to find in the wild.\p"
	.string "NORMAL is 1 in 4096, x8 about 1 in\n"
	.string "512, and x32 about 1 in 128.\p"
	.string "Pick it again to change the odds.$"
	.string "{JPN}{JPN}いろちがいの　かくりつを　あげると　やせいで\n"
	.string "いろちがいの　ポケモンに　であいやすく\l"
	.string "なります。\p"
	.string "ふつうは　4096ぶんの1　8ばいで　やく\n"
	.string "512ぶんの1　32ばいで　やく\l"
	.string "128ぶんの1です。\p"
	.string "もういちど　えらぶと　きりかわります。$"

PalletTown_PlayersHouse_2F_Text_Done::
	.string "DONE$"
	.string "{JPN}{JPN}おわる$"

PalletTown_PlayersHouse_2F_Text_NuzlockeRules::
	.string "NUZLOCKE rules start once PROF.\n"
	.string "OAK gives you POKé BALLS.\p"
	.string "You may catch only the first wild\n"
	.string "POKéMON you meet in each area.\p"
	.string "Species you already caught and\n"
	.string "shiny POKéMON don't count, and\l"
	.string "special encounters are free.\p"
	.string "A POKéMON that faints is gone:\n"
	.string "it can't be healed or revived.\l"
	.string "Put it in a BOX to say goodbye.$"
	.string "{JPN}{JPN}ナズロックの　ルールは　オーキドはかせから\n"
	.string "モンスターボールを　もらうと　はじまります。\p"
	.string "つかまえて　いいのは　それぞれの　ばしょで\n"
	.string "さいしょに　であった　やせいの　ポケモン　1ぴき\l"
	.string "だけです。\p"
	.string "もう　つかまえた　しゅるいと　いろちがいの\n"
	.string "ポケモンは　かぞえません。　とくべつな　であいも\l"
	.string "じゆうです。\p"
	.string "ひんしに　なった　ポケモンは　かいふくも\n"
	.string "ふっかつも　できません。　ボックスに　あずけて\l"
	.string "おわかれ　しましょう。$"

PalletTown_PlayersHouse_2F_Text_TurnNuzlockeOn::
	.string "Turn NUZLOCKE ON?$"
	.string "{JPN}{JPN}ナズロックを　オンに　しますか？$"

PalletTown_PlayersHouse_2F_Text_TurnNuzlockeOff::
	.string "Turn NUZLOCKE OFF?\n"
	.string "Fainted POKéMON can heal again.$"
	.string "{JPN}{JPN}ナズロックを　オフに　しますか？　ひんしの\n"
	.string "ポケモンも　また　かいふく　できるように\l"
	.string "なります。$"

PalletTown_PlayersHouse_2F_Text_RandomizerRules::
	.string "The RANDOMIZER swaps every species\n"
	.string "for another of similar strength.\p"
	.string "Wild POKéMON, trainers' teams,\n"
	.string "special encounters and the\l"
	.string "starters all change.\p"
	.string "Each save file has its own mix.\n"
	.string "Turn it on before picking your\l"
	.string "first POKéMON for the full effect.$"
	.string "{JPN}{JPN}ランダマイザーは　すべての　ポケモンを\n"
	.string "おなじくらいの　つよさの　べつの　ポケモンに\l"
	.string "いれかえます。\p"
	.string "やせいの　ポケモン　トレーナーの　てもち\n"
	.string "とくべつな　であい　さいしょの　ポケモンが\l"
	.string "すべて　かわります。\p"
	.string "くみあわせは　レポートごとに　ちがいます。\n"
	.string "さいしょの　ポケモンを　えらぶ　まえに　オンに\l"
	.string "すると　すべてに　こうかが　あります。$"

PalletTown_PlayersHouse_2F_Text_TurnRandomizerOn::
	.string "Turn the RANDOMIZER ON?$"
	.string "{JPN}{JPN}ランダマイザーを　オンに　しますか？$"

PalletTown_PlayersHouse_2F_Text_TurnRandomizerOff::
	.string "Turn the RANDOMIZER OFF?\n"
	.string "Everything goes back to normal.$"
	.string "{JPN}{JPN}ランダマイザーを　オフに　しますか？　すべて\n"
	.string "もとに　もどります。$"

PalletTown_PlayersHouse_2F_Text_HardRules::
	.string "In HARD MODE, GYM LEADERS, the\n"
	.string "ELITE FOUR and the CHAMPION bring\l"
	.string "full teams with held items.\p"
	.string "Some even MEGA EVOLVE!\n"
	.string "Their top POKéMON keep the usual\l"
	.string "levels, so LEVEL CAPS still fit.$"
	.string "{JPN}{JPN}ハードモードでは　ジムリーダー　してんのう\n"
	.string "チャンピオンが　どうぐを　もたせた\l"
	.string "フルメンバーで　いどんで　きます。\p"
	.string "なかには　メガシンカ　する　ものも！　いちばん\n"
	.string "つよい　ポケモンの　レベルは　いつもと\l"
	.string "おなじなので　レベルキャップも　そのまま\l"
	.string "つかえます。$"

PalletTown_PlayersHouse_2F_Text_TurnHardOn::
	.string "Turn HARD MODE ON?$"
	.string "{JPN}{JPN}ハードモードを　オンに　しますか？$"

PalletTown_PlayersHouse_2F_Text_CapsExplain::
	.string "With LEVEL CAPS ON, POKéMON stop\n"
	.string "gaining EXP. at the next GYM\l"
	.string "LEADER's top level.$"
	.string "{JPN}{JPN}レベルキャップが　オンだと　ポケモンは　つぎの\n"
	.string "ジムリーダーの　いちばん　たかい　レベルで\l"
	.string "けいけんちが　もらえなく　なります。$"

PalletTown_PlayersHouse_2F_Text_SettingsSaved::
	.string "Settings updated. Have fun!$"
	.string "{JPN}{JPN}せっていを　かえました。　たのしんでね！$"
