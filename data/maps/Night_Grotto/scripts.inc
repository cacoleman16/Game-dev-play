Night_Grotto_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Night_Grotto_OnTransition
	.byte 0

Night_Grotto_OnTransition::
	setvar VAR_0x8004, 3
	setvar VAR_0x8005, 3
	setvar VAR_0x8006, FLAG_TEMP_1
	special QoL_NightStage
	setvar VAR_0x8004, 5
	specialvar VAR_RESULT, QoL_NightTest
	call_if_ne VAR_RESULT, FALSE, Night_Grotto_OtherRoad
	setvar VAR_0x8004, 10
	setvar VAR_0x8005, FLAG_TEMP_2
	special QoL_NightHide
	end

Night_Grotto_OtherRoad::
	setflag FLAG_TEMP_1
	return

Night_Grotto_EventScript_Nightmare::
	lock
	playbgm MUS_RG_ENCOUNTER_ROCKET, FALSE
	msgbox Night_Grotto_Text_Look, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_NIGHT_SLATE, Night_Grotto_Text_Defeat
	closemessage
	setvar VAR_QOL_NIGHT, 4
	playse SE_WARP_IN
	removeobject LOCALID_NIGHT_MARE_SLATE
	fadedefaultbgm
	msgbox Night_Grotto_Text_After, MSGBOX_DEFAULT
	giveitem ITEM_ABILITY_PATCH
	special HealPlayerParty
	msgbox Night_Grotto_Text_Heal, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	setflag FLAG_TEMP_1
	removeobject LOCALID_NIGHT_GUIDE_SLATE
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

Night_Grotto_Text_Look::
	.string "SLATE: ...That's me. That's my\n"
	.string "coat.\p"
	.string "“Shadows don't sleep,” it says, in\n"
	.string "my voice. “Shadows don't say sorry,\l"
	.string "either.”\p"
	.string "SLATE: I can't lift my arm. Do it\n"
	.string "for me!$"
	.string "{JPN}{JPN}スレート「‥おれだ。　おれの　コートだ。\p"
	.string "「かげは　ねむらない」と　おれの　こえで　いう。\n"
	.string "「かげは　あやまりも　しない。」\p"
	.string "スレート「うでが　あがらない。　かわりに\n"
	.string "やってくれ！$"

Night_Grotto_Text_Defeat::
	.string "Eighty-four... eighty-five...$"
	.string "{JPN}{JPN}84‥　85‥$"

Night_Grotto_Text_After::
	.string "SLATE: I don't sleep because I hear\n"
	.string "the cages. Every night. I never\l"
	.string "told anybody that.\p"
	.string "I've said it now. It got smaller.\p"
	.string "Here. I was saving this for a day I\n"
	.string "deserved it. You take it.$"
	.string "{JPN}{JPN}スレート「ねむらないのは　おりの　おとが\n"
	.string "きこえるからだ。　まいばん。　だれにも\l"
	.string "いったことは　ない。\p"
	.string "いま　いった。　すこし　ちいさく　なった。\p"
	.string "これを。　いつか　じぶんに　ふさわしい　ひが\n"
	.string "きたらと　とっておいた。　おまえが　つかえ。$"

Night_Grotto_Text_Heal::
	.string "SLATE patched up your POKéMON!\p"
	.string "SLATE: Go on up. I need a minute.\n"
	.string "Maybe a nap. Imagine that.$"
	.string "{JPN}{JPN}スレートが　ポケモンを　かいふくしてくれた！\p"
	.string "スレート「さきに　いけ。　すこし　やすむ。\n"
	.string "ひるねでも　するか。　このおれが。$"

Night_Grotto_EventScript_Maud::
	trainerbattle_single TRAINER_NIGHT_GROTTO_MAUD, Night_Grotto_Text_MaudIntro, Night_Grotto_Text_MaudDefeat
	msgbox Night_Grotto_Text_MaudPost, MSGBOX_AUTOCLOSE
	end

Night_Grotto_Text_MaudIntro::
	.string "...seventy-eight... hush now...$"
	.string "{JPN}{JPN}‥78‥　しずかに‥$"

Night_Grotto_Text_MaudDefeat::
	.string "...oh, my candles went out.$"
	.string "{JPN}{JPN}‥あら　ロウソクが　きえてる。$"

Night_Grotto_Text_MaudPost::
	.string "Ghosts can't sleep in here either.\n"
	.string "They keep asking who's counting.$"
	.string "{JPN}{JPN}ここでは　ゆうれいも　ねむれないの。　だれが\n"
	.string "かぞえてるのかって　きくのよ。$"

Night_Grotto_EventScript_Fletch::
	trainerbattle_single TRAINER_NIGHT_GROTTO_FLINT, Night_Grotto_Text_FletchIntro, Night_Grotto_Text_FletchDefeat
	msgbox Night_Grotto_Text_FletchPost, MSGBOX_AUTOCLOSE
	end

Night_Grotto_Text_FletchIntro::
	.string "...eighty-one... dig...\n"
	.string "eighty-two...$"
	.string "{JPN}{JPN}‥81‥　ほる‥　82‥$"

Night_Grotto_Text_FletchDefeat::
	.string "...what am I digging?$"
	.string "{JPN}{JPN}‥おれは　なにを　ほってるんだ？$"

Night_Grotto_Text_FletchPost::
	.string "I dug right through my lunch break.\n"
	.string "For three weeks!$"
	.string "{JPN}{JPN}おひるやすみも　わすれて　3しゅうかん\n"
	.string "ほってた！$"

Night_Grotto_EventScript_Item10::
	finditem ITEM_SHINY_STONE
	goto_if_unset FLAG_TEMP_2, Night_Grotto_EventScript_Item10Left
	setvar VAR_0x8004, 10
	special QoL_NightSet
	end

Night_Grotto_EventScript_Item10Left::
	end
