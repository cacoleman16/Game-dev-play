Veiled_Manor_2F_MapScripts::
	.byte 0

Veiled_Manor_2F_EventScript_Diary::
	msgbox Veiled_Manor_2F_Text_Diary, MSGBOX_SIGN
	end

Veiled_Manor_2F_Text_Diary::
	.string "LILAC'S DIARY\p"
	.string "“Papa says music is best. Mama says\n"
	.string "flowers. They are WRONG! SNOW is\l"
	.string "best! I want to live in it.”$"
	.string "{JPN}{JPN}ライラの　にっき\p"
	.string "「パパは　おんがく　ママは　おはなが\n"
	.string "いちばんって。　ちがうもん！　いちばんは　ゆき！\l"
	.string "ゆきの　なかに　すみたい！」$"

Veiled_Manor_2F_EventScript_Letter::
	msgbox Veiled_Manor_2F_Text_Letter, MSGBOX_SIGN
	end

Veiled_Manor_2F_Text_Letter::
	.string "A fresh letter, still smelling of\n"
	.string "perfume:\p"
	.string "“SLATE, scare them all you like,\n"
	.string "but finish before the CUP. - O.”$"
	.string "{JPN}{JPN}あたらしい　てがみ。　こうすいの　においが\n"
	.string "する。\p"
	.string "「スレート　おどかすのは　かまわないが\n"
	.string "カップまでに　おわらせなさい。　O」$"

Veiled_Manor_2F_EventScript_Statue2::
	msgbox Veiled_Manor_2F_Text_Statue2, MSGBOX_SIGN
	end

Veiled_Manor_2F_Text_Statue2::
	.string "A stone MEOWTH chasing a stone\n"
	.string "butterfly.$"
	.string "{JPN}{JPN}ちょうを　おいかける　ニャースの　せきぞう。$"

Veiled_Manor_2F_EventScript_Item::
	finditem ITEM_DUSK_STONE
	end
