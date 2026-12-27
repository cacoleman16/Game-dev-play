Tidal_SunkenHall_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, QoL_Tidal_Sunken_OnTransition
	.byte 0

QoL_Tidal_Sunken_OnTransition::
	setvar VAR_TEMP_2, 0
	end

QoL_Tidal_Sunken_EventScript_Up::
	lock
	faceplayer
	msgbox QoL_Tidal_Sunken_Text_Up, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, QoL_Tidal_Sunken_BellNo
	closemessage
	playse SE_M_DIVE
	fadescreen FADE_TO_BLACK
	warp MAP_SKYRIFT_RIFTWAKE_HARBOR, 12, 23
	waitstate
	end

QoL_Tidal_Sunken_EventScript_Rubble::
	msgbox QoL_Tidal_Sunken_Text_Rubble, MSGBOX_SIGN
	end

QoL_Tidal_Sunken_Text_Up::
	.string "Ready to go back up?$"
	.string "{JPN}{JPN}うえに　もどるか？$"

QoL_Tidal_Sunken_Text_Rubble::
	.string "A boulder blocks the stairs. Thin\n"
	.string "lines of light run from it to the\l"
	.string "four star-stones.$"
	.string "{JPN}{JPN}いわが　かいだんを　ふさいでいる。　ひかりの\n"
	.string "すじが　4つの　ほしいしへ　のびている。$"

QoL_Tidal_Sunken_EventScript_Stone0::
	lock
	msgbox QoL_Tidal_Sunken_Text_Stone0, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, QoL_Tidal_Sunken_BellNo
	goto_if_set FLAG_QOL_TIDAL_LAMPS, QoL_Tidal_Sunken_Lit
	goto_if_ne VAR_TEMP_2, 0, QoL_Tidal_Sunken_Wrong
	addvar VAR_TEMP_2, 1
	playse SE_SHINY
	goto_if_eq VAR_TEMP_2, 4, QoL_Tidal_Sunken_Solved
	goto QoL_Tidal_Sunken_Lit

QoL_Tidal_Sunken_Text_Stone0::
	.string "A star-stone. The name SIRIUS\n"
	.string "is carved on it. Touch it?$"
	.string "{JPN}{JPN}ほしいしだ。　シリウスと　きざまれている。\n"
	.string "さわる？$"

QoL_Tidal_Sunken_EventScript_Stone1::
	lock
	msgbox QoL_Tidal_Sunken_Text_Stone1, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, QoL_Tidal_Sunken_BellNo
	goto_if_set FLAG_QOL_TIDAL_LAMPS, QoL_Tidal_Sunken_Lit
	goto_if_ne VAR_TEMP_2, 1, QoL_Tidal_Sunken_Wrong
	addvar VAR_TEMP_2, 1
	playse SE_SHINY
	goto_if_eq VAR_TEMP_2, 4, QoL_Tidal_Sunken_Solved
	goto QoL_Tidal_Sunken_Lit

QoL_Tidal_Sunken_Text_Stone1::
	.string "A star-stone. The name VEGA\n"
	.string "is carved on it. Touch it?$"
	.string "{JPN}{JPN}ほしいしだ。　ベガと　きざまれている。　さわる？$"

QoL_Tidal_Sunken_EventScript_Stone2::
	lock
	msgbox QoL_Tidal_Sunken_Text_Stone2, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, QoL_Tidal_Sunken_BellNo
	goto_if_set FLAG_QOL_TIDAL_LAMPS, QoL_Tidal_Sunken_Lit
	goto_if_ne VAR_TEMP_2, 2, QoL_Tidal_Sunken_Wrong
	addvar VAR_TEMP_2, 1
	playse SE_SHINY
	goto_if_eq VAR_TEMP_2, 4, QoL_Tidal_Sunken_Solved
	goto QoL_Tidal_Sunken_Lit

QoL_Tidal_Sunken_Text_Stone2::
	.string "A star-stone. The name ALTAIR\n"
	.string "is carved on it. Touch it?$"
	.string "{JPN}{JPN}ほしいしだ。　アルタイルと　きざまれている。\n"
	.string "さわる？$"

QoL_Tidal_Sunken_EventScript_Stone3::
	lock
	msgbox QoL_Tidal_Sunken_Text_Stone3, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, QoL_Tidal_Sunken_BellNo
	goto_if_set FLAG_QOL_TIDAL_LAMPS, QoL_Tidal_Sunken_Lit
	goto_if_ne VAR_TEMP_2, 3, QoL_Tidal_Sunken_Wrong
	addvar VAR_TEMP_2, 1
	playse SE_SHINY
	goto_if_eq VAR_TEMP_2, 4, QoL_Tidal_Sunken_Solved
	goto QoL_Tidal_Sunken_Lit

QoL_Tidal_Sunken_Text_Stone3::
	.string "A star-stone. The name DENEB\n"
	.string "is carved on it. Touch it?$"
	.string "{JPN}{JPN}ほしいしだ。　デネブと　きざまれている。\n"
	.string "さわる？$"

QoL_Tidal_Sunken_Lit::
	msgbox QoL_Tidal_Sunken_Text_Lit, MSGBOX_DEFAULT
	release
	end

QoL_Tidal_Sunken_Wrong::
	setvar VAR_TEMP_2, 0
	playse SE_BOO
	msgbox QoL_Tidal_Sunken_Text_Wrong, MSGBOX_DEFAULT
	release
	end

QoL_Tidal_Sunken_Solved::
	setflag FLAG_QOL_TIDAL_LAMPS
	msgbox QoL_Tidal_Sunken_Text_Solved, MSGBOX_DEFAULT
	closemessage
	playse SE_M_ROCK_THROW
	removeobject LOCALID_TIDAL_RUBBLE
	release
	end

QoL_Tidal_Sunken_Text_Lit::
	.string "The star-stone glows softly.$"
	.string "{JPN}{JPN}ほしいしが　やさしく　ひかっている。$"

QoL_Tidal_Sunken_Text_Wrong::
	.string "All of the star-stones went dark.$"
	.string "{JPN}{JPN}ほしいしの　ひかりが　ぜんぶ　きえた。$"

QoL_Tidal_Sunken_Text_Solved::
	.string "All four star-stones blaze! The\n"
	.string "boulder by the stairs crumbles.$"
	.string "{JPN}{JPN}4つの　ほしいしが　かがやいた！　かいだんの\n"
	.string "いわが　くずれおちた。$"

Tidal_SunkenHall_EventScript_Log0::
	msgbox Tidal_SunkenHall_Text_Log0, MSGBOX_SIGN
	end

Tidal_SunkenHall_Text_Log0::
	.string "VEGA'S RECORD, YEAR 1\p"
	.string "We built our first OBSERVATORY by\n"
	.string "the sea. ALTAIR laughed at my\l"
	.string "charts. DENEB paid for the roof.\p"
	.string "We only wanted to look up.$"
	.string "{JPN}{JPN}ベガの　きろく　1ねんめ\p"
	.string "うみべに　さいしょの　てんもんだいを　たてた。\n"
	.string "アルタイルは　わらい　デネブは　やねの　おかねを\l"
	.string "だした。\p"
	.string "わたくしたちは　ただ　ほしを　みたかった。$"

Tidal_SunkenHall_EventScript_Log1::
	msgbox Tidal_SunkenHall_Text_Log1, MSGBOX_SIGN
	end

Tidal_SunkenHall_Text_Log1::
	.string "STAR CHART\p"
	.string "“Wake the stones in the order of\n"
	.string "their light, brightest first.”\p"
	.string "SIRIUS outshines every star.\n"
	.string "VEGA is brighter than ALTAIR.\l"
	.string "DENEB looks faintest: she is the\l"
	.string "farthest away.$"
	.string "{JPN}{JPN}ほしの　ず\p"
	.string "「あかるい　じゅんに　ほしいしを　おこせ。」\p"
	.string "シリウスは　どの　ほしより　あかるい。　ベガは\n"
	.string "アルタイルより　あかるい。　デネブは　いちばん\l"
	.string "とおく　いちばん　くらい。$"
