Veiled_UmbraBase_MapScripts::
	.byte 0

Veiled_UmbraBase_EventScript_Grunt1::
	trainerbattle_single TRAINER_VEILED_BASE_GRUNT_1, Veiled_UmbraBase_Text_Grunt1Intro, Veiled_UmbraBase_Text_Grunt1Defeat
	msgbox Veiled_UmbraBase_Text_Grunt1Post, MSGBOX_AUTOCLOSE
	end

Veiled_UmbraBase_Text_Grunt1Intro::
	.string "The barrier! How did you...?$"
	.string "{JPN}{JPN}バリアが！　どうやって‥？$"

Veiled_UmbraBase_Text_Grunt1Defeat::
	.string "MADAM will dock my pay!$"
	.string "{JPN}{JPN}きゅうりょう　へらされちゃう！$"

Veiled_UmbraBase_Text_Grunt1Post::
	.string "There are cages for every\n"
	.string "CHAMPION's team. Tonight was the\l"
	.string "night.$"
	.string "{JPN}{JPN}チャンピオンの　ポケモンよう　おりが　ある。\n"
	.string "きょうが　ほんばんだったのに。$"

Veiled_UmbraBase_EventScript_Grunt2::
	trainerbattle_single TRAINER_VEILED_BASE_GRUNT_2, Veiled_UmbraBase_Text_Grunt2Intro, Veiled_UmbraBase_Text_Grunt2Defeat
	msgbox Veiled_UmbraBase_Text_Grunt2Post, MSGBOX_AUTOCLOSE
	end

Veiled_UmbraBase_Text_Grunt2Intro::
	.string "Stadium staff only! And you're not\n"
	.string "on the list!$"
	.string "{JPN}{JPN}かんけいしゃ　いがい　たちいり　きんし！\n"
	.string "リストに　ないぞ！$"

Veiled_UmbraBase_Text_Grunt2Defeat::
	.string "You're on the list now.$"
	.string "{JPN}{JPN}リストに　いれておく‥$"

Veiled_UmbraBase_Text_Grunt2Post::
	.string "I only joined for the coat.$"
	.string "{JPN}{JPN}コートが　ほしくて　はいったんだ。$"

Veiled_UmbraBase_EventScript_Grunt3::
	trainerbattle_single TRAINER_VEILED_BASE_GRUNT_3, Veiled_UmbraBase_Text_Grunt3Intro, Veiled_UmbraBase_Text_Grunt3Defeat
	msgbox Veiled_UmbraBase_Text_Grunt3Post, MSGBOX_AUTOCLOSE
	end

Veiled_UmbraBase_Text_Grunt3Intro::
	.string "Not one step closer to MADAM!$"
	.string "{JPN}{JPN}マダムには　ちかづかせない！$"

Veiled_UmbraBase_Text_Grunt3Defeat::
	.string "One step closer...$"
	.string "{JPN}{JPN}ちかづかれた‥$"

Veiled_UmbraBase_Text_Grunt3Post::
	.string "She talks to someone in the dark.\n"
	.string "Nobody answers. I think.$"
	.string "{JPN}{JPN}マダムは　くらやみと　はなしてる。　だれも\n"
	.string "こたえない。　たぶん。$"

Veiled_UmbraBase_EventScript_Item::
	finditem ITEM_LIFE_ORB
	end

Veiled_UmbraBase_EventScript_Machine::
	msgbox Veiled_UmbraBase_Text_Machine, MSGBOX_SIGN
	end

Veiled_UmbraBase_Text_Machine::
	.string "SWARM CALLER, MARK III\p"
	.string "“Range: WORLD. Fuel: DRAGON ICE.\n"
	.string "Status: FUEL MISSING.”$"
	.string "{JPN}{JPN}たいりょうはっせい　3ごうき\p"
	.string "「はんい:　せかい。　ねんりょう:　ドラゴンの\n"
	.string "こおり。　じょうたい:　ねんりょう　なし」$"
