Night_Spire_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Night_Spire_1F_OnTransition
	.byte 0

Night_Spire_1F_OnTransition::
	setvar VAR_0x8004, 4
	setvar VAR_0x8005, 4
	setvar VAR_0x8006, FLAG_TEMP_1
	special QoL_NightStage
	setvar VAR_0x8004, 12
	setvar VAR_0x8005, FLAG_TEMP_2
	special QoL_NightHide
	setvar VAR_TEMP_2, 0
	end

Night_Spire_1F_EventScript_Block::
	msgbox Night_Spire_1F_Text_Block, MSGBOX_SIGN
	end

Night_Spire_1F_Text_Block::
	.string "A round stone fills the stairway\n"
	.string "like a closed eye.$"
	.string "{JPN}{JPN}まるい　いしが　とじた　めの　ように　かいだんを\n"
	.string "ふさいでいる。$"

Night_Spire_1F_EventScript_Verse5::
	msgbox Night_Spire_1F_Text_Verse5, MSGBOX_SIGN
	end

Night_Spire_1F_Text_Verse5::
	.string "Carved under the statue:\p"
	.string "“The moon wakes slowly. First she\n"
	.string "is not there. Then a thread. Then\l"
	.string "half a coin. Then she opens her\l"
	.string "eye.”$"
	.string "{JPN}{JPN}せきぞうの　したに　ほられている。\p"
	.string "「つきは　ゆっくり　めざめる。　さいしょは\n"
	.string "いない。　つぎに　いと。　つぎに　はんぶんの\l"
	.string "コイン。　そして　めを　ひらく。」$"

Night_Spire_1F_EventScript_Verse9::
	msgbox Night_Spire_1F_Text_Verse9, MSGBOX_SIGN
	end

Night_Spire_1F_Text_Verse9::
	.string "Carved under the statue:\p"
	.string "“The moon wakes slowly. First she\n"
	.string "is not there. Then a thread. Then\l"
	.string "half a coin. Then she opens her\l"
	.string "eye.”$"
	.string "{JPN}{JPN}せきぞうの　したに　ほられている。\p"
	.string "「つきは　ゆっくり　めざめる。　さいしょは\n"
	.string "いない。　つぎに　いと。　つぎに　はんぶんの\l"
	.string "コイン。　そして　めを　ひらく。」$"

Night_Spire_1F_EventScript_Moon0::
	lock
	msgbox Night_Spire_1F_Text_Moon0, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Night_Spire_1F_MoonNo
	goto_if_ge VAR_QOL_NIGHT, 5, Night_Spire_1F_MoonLit
	goto_if_ne VAR_TEMP_2, 0, Night_Spire_1F_MoonWrong
	addvar VAR_TEMP_2, 1
	playse SE_SHINY
	goto_if_eq VAR_TEMP_2, 4, Night_Spire_1F_MoonSolved
	goto Night_Spire_1F_MoonLit

Night_Spire_1F_Text_Moon0::
	.string "A smooth stone carved with\n"
	.string "a dark, empty disc. Touch it?$"
	.string "{JPN}{JPN}つるつるの　いしに　まっくらな　まるが\n"
	.string "ほられている。　さわる？$"

Night_Spire_1F_EventScript_Moon1::
	lock
	msgbox Night_Spire_1F_Text_Moon1, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Night_Spire_1F_MoonNo
	goto_if_ge VAR_QOL_NIGHT, 5, Night_Spire_1F_MoonLit
	goto_if_ne VAR_TEMP_2, 1, Night_Spire_1F_MoonWrong
	addvar VAR_TEMP_2, 1
	playse SE_SHINY
	goto_if_eq VAR_TEMP_2, 4, Night_Spire_1F_MoonSolved
	goto Night_Spire_1F_MoonLit

Night_Spire_1F_Text_Moon1::
	.string "A smooth stone carved with\n"
	.string "a thin bright thread. Touch it?$"
	.string "{JPN}{JPN}つるつるの　いしに　ほそい　ひかりの　いとが\n"
	.string "ほられている。　さわる？$"

Night_Spire_1F_EventScript_Moon2::
	lock
	msgbox Night_Spire_1F_Text_Moon2, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Night_Spire_1F_MoonNo
	goto_if_ge VAR_QOL_NIGHT, 5, Night_Spire_1F_MoonLit
	goto_if_ne VAR_TEMP_2, 2, Night_Spire_1F_MoonWrong
	addvar VAR_TEMP_2, 1
	playse SE_SHINY
	goto_if_eq VAR_TEMP_2, 4, Night_Spire_1F_MoonSolved
	goto Night_Spire_1F_MoonLit

Night_Spire_1F_Text_Moon2::
	.string "A smooth stone carved with\n"
	.string "half a coin. Touch it?$"
	.string "{JPN}{JPN}つるつるの　いしに　はんぶんの　コインが\n"
	.string "ほられている。　さわる？$"

Night_Spire_1F_EventScript_Moon3::
	lock
	msgbox Night_Spire_1F_Text_Moon3, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Night_Spire_1F_MoonNo
	goto_if_ge VAR_QOL_NIGHT, 5, Night_Spire_1F_MoonLit
	goto_if_ne VAR_TEMP_2, 3, Night_Spire_1F_MoonWrong
	addvar VAR_TEMP_2, 1
	playse SE_SHINY
	goto_if_eq VAR_TEMP_2, 4, Night_Spire_1F_MoonSolved
	goto Night_Spire_1F_MoonLit

Night_Spire_1F_Text_Moon3::
	.string "A smooth stone carved with\n"
	.string "a wide open eye. Touch it?$"
	.string "{JPN}{JPN}つるつるの　いしに　おおきく　ひらいた　めが\n"
	.string "ほられている。　さわる？$"

Night_Spire_1F_MoonNo::
	closemessage
	release
	end

Night_Spire_1F_MoonLit::
	msgbox Night_Spire_1F_Text_MoonLit, MSGBOX_DEFAULT
	release
	end

Night_Spire_1F_MoonWrong::
	setvar VAR_TEMP_2, 0
	playse SE_BOO
	msgbox Night_Spire_1F_Text_MoonWrong, MSGBOX_DEFAULT
	closemessage
	setwildbattle SPECIES_DUSCLOPS, 70
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	release
	end

Night_Spire_1F_MoonSolved::
	setvar VAR_QOL_NIGHT, 5
	msgbox Night_Spire_1F_Text_MoonSolved, MSGBOX_DEFAULT
	closemessage
	playse SE_M_ROCK_THROW
	setflag FLAG_TEMP_1
	removeobject LOCALID_NIGHT_BLOCK
	release
	end

Night_Spire_1F_Text_MoonLit::
	.string "It glows with a cold light.$"
	.string "{JPN}{JPN}つめたい　ひかりを　はなっている。$"

Night_Spire_1F_Text_MoonWrong::
	.string "The stones went dark. Something\n"
	.string "woke up annoyed!$"
	.string "{JPN}{JPN}いしの　ひかりが　きえた。　なにかが　おこって\n"
	.string "おきてきた！$"

Night_Spire_1F_Text_MoonSolved::
	.string "All four moons shine! The stone eye\n"
	.string "on the stairs rolls open.$"
	.string "{JPN}{JPN}4つの　つきが　かがやいた！　かいだんの　いしが\n"
	.string "ころがって　ひらいた。$"

Night_Spire_1F_EventScript_Vesper::
	trainerbattle_single TRAINER_NIGHT_SPIRE_VESPER, Night_Spire_1F_Text_VesperIntro, Night_Spire_1F_Text_VesperDefeat
	msgbox Night_Spire_1F_Text_VesperPost, MSGBOX_AUTOCLOSE
	end

Night_Spire_1F_Text_VesperIntro::
	.string "...ninety-one... he's so tired...$"
	.string "{JPN}{JPN}‥91‥　あのこ　つかれてる‥$"

Night_Spire_1F_Text_VesperDefeat::
	.string "...ninety-two... wake him gently...$"
	.string "{JPN}{JPN}‥92‥　やさしく　おこして‥$"

Night_Spire_1F_Text_VesperPost::
	.string "I came to read the boy's dream. It\n"
	.string "read me instead.$"
	.string "{JPN}{JPN}ゆめを　よみに　きたのに　わたしが\n"
	.string "よまれちゃった。$"

Night_Spire_1F_EventScript_Morris::
	trainerbattle_single TRAINER_NIGHT_SPIRE_MORRIS, Night_Spire_1F_Text_MorrisIntro, Night_Spire_1F_Text_MorrisDefeat
	msgbox Night_Spire_1F_Text_MorrisPost, MSGBOX_AUTOCLOSE
	end

Night_Spire_1F_Text_MorrisIntro::
	.string "...ninety-three... keep the door\n"
	.string "shut...$"
	.string "{JPN}{JPN}‥93‥　とびらを　しめておけ‥$"

Night_Spire_1F_Text_MorrisDefeat::
	.string "...ninety-four... it's holding...$"
	.string "{JPN}{JPN}‥94‥　もちこたえてる‥$"

Night_Spire_1F_Text_MorrisPost::
	.string "There's a shadow upstairs. I ran\n"
	.string "from it. But it never chased me. It\l"
	.string "never left his side.$"
	.string "{JPN}{JPN}うえに　かげが　いる。　わたしは　にげた。　だが\n"
	.string "おってこなかった。　あのこの　そばを\l"
	.string "はなれないんだ。$"

Night_Spire_1F_EventScript_Item12::
	finditem ITEM_REAPER_CLOTH
	goto_if_unset FLAG_TEMP_2, Night_Spire_1F_EventScript_Item12Left
	setvar VAR_0x8004, 12
	special QoL_NightSet
	end

Night_Spire_1F_EventScript_Item12Left::
	end
