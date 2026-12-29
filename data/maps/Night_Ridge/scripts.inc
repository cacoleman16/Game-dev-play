Night_Ridge_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Night_Ridge_OnTransition
	.byte 0

Night_Ridge_OnTransition::
	setvar VAR_0x8004, 3
	setvar VAR_0x8005, 3
	setvar VAR_0x8006, FLAG_TEMP_1
	special QoL_NightStage
	setvar VAR_0x8004, 5
	specialvar VAR_RESULT, QoL_NightTest
	call_if_ne VAR_RESULT, TRUE, Night_Ridge_OtherRoad
	setvar VAR_0x8004, 11
	setvar VAR_0x8005, FLAG_TEMP_2
	special QoL_NightHide
	end

Night_Ridge_OtherRoad::
	setflag FLAG_TEMP_1
	return

Night_Ridge_EventScript_Nightmare::
	lock
	playbgm MUS_RG_ENCOUNTER_ROCKET, FALSE
	msgbox Night_Ridge_Text_Look, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_NIGHT_JET, Night_Ridge_Text_Defeat
	closemessage
	setvar VAR_QOL_NIGHT, 4
	playse SE_WARP_IN
	removeobject LOCALID_NIGHT_MARE_JET
	fadedefaultbgm
	msgbox Night_Ridge_Text_After, MSGBOX_DEFAULT
	giveitem ITEM_ABILITY_PATCH
	special HealPlayerParty
	msgbox Night_Ridge_Text_Heal, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	setflag FLAG_TEMP_1
	removeobject LOCALID_NIGHT_GUIDE_JET
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

Night_Ridge_Text_Look::
	.string "JET: Hey. Hey! That's my face!\p"
	.string "“Nobody got hurt,” it says. “Nobody\n"
	.string "got hurt. Nobody got hurt.”\p"
	.string "JET: Stop it. STOP it!\n"
	.string "{PLAYER}, shut it up!$"
	.string "{JPN}{JPN}ジェット「ちょっと！　あれ　わたしの\n"
	.string "かおじゃない！\p"
	.string "「だれも　きずつかなかった」と　くりかえす。\n"
	.string "「だれも　きずつかなかった。」\p"
	.string "ジェット「やめて。　やめてよ！　{PLAYER}\n"
	.string "だまらせて！$"

Night_Ridge_Text_Defeat::
	.string "Eighty-six... eighty-seven...$"
	.string "{JPN}{JPN}86‥　87‥$"

Night_Ridge_Text_After::
	.string "JET: ...The dragon got hurt. On the\n"
	.string "peak. I tied the knots myself.\p"
	.string "I went back last week to say sorry.\n"
	.string "It let me sit there. It's so cold,\l"
	.string "up close.\p"
	.string "Take this. I don't want to fly away\n"
	.string "from things any more.$"
	.string "{JPN}{JPN}ジェット「‥ドラゴンは　きずついた。　あの\n"
	.string "やまで。　ロープを　むすんだのは　わたし。\p"
	.string "せんしゅう　あやまりに　いったの。　となりに\n"
	.string "すわらせて　くれた。　ちかくだと　すごく\l"
	.string "さむいの。\p"
	.string "これ　あげる。　もう　なにかから　とんで\n"
	.string "にげるのは　やめる。$"

Night_Ridge_Text_Heal::
	.string "JET patched up your POKéMON!\p"
	.string "JET: You go on. I want to look at\n"
	.string "the stars. The real ones.$"
	.string "{JPN}{JPN}ジェットが　ポケモンを　かいふくしてくれた！\p"
	.string "ジェット「さきに　いって。　わたしは　ほしを\n"
	.string "みてる。　ほんものの　ほしを。$"

Night_Ridge_EventScript_Sign::
	msgbox Night_Ridge_Text_Sign, MSGBOX_SIGN
	end

Night_Ridge_Text_Sign::
	.string "WAKING RIDGE\n"
	.string "Do not sit down.$"
	.string "{JPN}{JPN}めざめのおね\n"
	.string "すわらないこと。$"

Night_Ridge_EventScript_Winka::
	trainerbattle_single TRAINER_NIGHT_RIDGE_WINK, Night_Ridge_Text_WinkaIntro, Night_Ridge_Text_WinkaDefeat
	msgbox Night_Ridge_Text_WinkaPost, MSGBOX_AUTOCLOSE
	end

Night_Ridge_Text_WinkaIntro::
	.string "...seventy-eight... I hear wings...$"
	.string "{JPN}{JPN}‥78‥　はねの　おと‥$"

Night_Ridge_Text_WinkaDefeat::
	.string "...it's only my NOCTOWL.$"
	.string "{JPN}{JPN}‥おれの　ヨルノズクか。$"

Night_Ridge_Text_WinkaPost::
	.string "My birds stayed awake to keep me\n"
	.string "from walking off the edge.$"
	.string "{JPN}{JPN}とりたちが　ねないで　おれが　おちないように\n"
	.string "みてて　くれたんだ。$"

Night_Ridge_EventScript_Roy::
	trainerbattle_single TRAINER_NIGHT_RIDGE_ROY, Night_Ridge_Text_RoyIntro, Night_Ridge_Text_RoyDefeat
	msgbox Night_Ridge_Text_RoyPost, MSGBOX_AUTOCLOSE
	end

Night_Ridge_Text_RoyIntro::
	.string "...eighty-one... don't look yet...$"
	.string "{JPN}{JPN}‥81‥　まだ　みちゃ　だめ‥$"

Night_Ridge_Text_RoyDefeat::
	.string "...can I look now?$"
	.string "{JPN}{JPN}‥もう　みて　いい？$"

Night_Ridge_Text_RoyPost::
	.string "I sat down to tie my shoe. That was\n"
	.string "three weeks ago!$"
	.string "{JPN}{JPN}くつひもを　むすぼうと　すわった。　それが\n"
	.string "3しゅうかんまえ！$"

Night_Ridge_EventScript_Item11::
	finditem ITEM_RAZOR_CLAW
	goto_if_unset FLAG_TEMP_2, Night_Ridge_EventScript_Item11Left
	setvar VAR_0x8004, 11
	special QoL_NightSet
	end

Night_Ridge_EventScript_Item11Left::
	end
