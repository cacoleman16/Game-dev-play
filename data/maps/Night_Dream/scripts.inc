Night_Dream_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Night_Dream_OnTransition
	.byte 0

Night_Dream_OnTransition::
	setflag FLAG_TEMP_2
	setflag FLAG_TEMP_3
	setflag FLAG_TEMP_4
	end

Night_Dream_EventScript_Papa::
	msgbox Night_Dream_Text_Papa, MSGBOX_NPC
	end

Night_Dream_Text_Papa::
	.string "Is that music? Our clock plays at a\n"
	.string "quarter past NINE. It must be\l"
	.string "bedtime soon.\p"
	.string "It has been bedtime soon for ever\n"
	.string "so long.$"
	.string "{JPN}{JPN}おんがくが　きこえるかね？　うちの　とけいは\n"
	.string "9じ15ふんに　なる。　もうすぐ　ねる\l"
	.string "じかんだ。\p"
	.string "ずっと　ずっと　もうすぐ　なんだ。$"

Night_Dream_EventScript_Mama::
	msgbox Night_Dream_Text_Mama, MSGBOX_NPC
	end

Night_Dream_Text_Mama::
	.string "WREN is counting, dear. It wouldn't\n"
	.string "be fair to call him in before he's\l"
	.string "finished.$"
	.string "{JPN}{JPN}レンが　かぞえてるの。　おわるまで　よんだら\n"
	.string "かわいそうでしょ。$"

Night_Dream_EventScript_Margo::
	msgbox Night_Dream_Text_Margo, MSGBOX_NPC
	end

Night_Dream_Text_Margo::
	.string "I'm MARGO! I'm nine. I wanted to\n"
	.string "play too, but I had to go home for\l"
	.string "dinner.\p"
	.string "I should've stayed. I should've\n"
	.string "looked, too.$"
	.string "{JPN}{JPN}わたし　マーゴ！　9さい。　いっしょに\n"
	.string "あそびたかったけど　ごはんだから　かえったの。\p"
	.string "かえらなければ　よかった。　いっしょに　さがせば\n"
	.string "よかった。$"

Night_Dream_EventScript_Lilac0::
	lock
	faceplayer
	msgbox Night_Dream_Text_Lilac0, MSGBOX_DEFAULT
	closemessage
	playse SE_WARP_IN
	setflag FLAG_TEMP_1
	removeobject LOCALID_NIGHT_LILAC_0
	clearflag FLAG_TEMP_2
	addobject LOCALID_NIGHT_LILAC_1
	msgbox Night_Dream_Text_Hint0, MSGBOX_DEFAULT
	release
	end

Night_Dream_EventScript_Lilac1::
	lock
	faceplayer
	msgbox Night_Dream_Text_Lilac1, MSGBOX_DEFAULT
	closemessage
	playse SE_WARP_IN
	setflag FLAG_TEMP_2
	removeobject LOCALID_NIGHT_LILAC_1
	clearflag FLAG_TEMP_3
	addobject LOCALID_NIGHT_LILAC_2
	msgbox Night_Dream_Text_Hint1, MSGBOX_DEFAULT
	release
	end

Night_Dream_EventScript_Lilac2::
	lock
	faceplayer
	msgbox Night_Dream_Text_Lilac2, MSGBOX_DEFAULT
	closemessage
	playse SE_WARP_IN
	setflag FLAG_TEMP_3
	removeobject LOCALID_NIGHT_LILAC_2
	clearflag FLAG_TEMP_4
	addobject LOCALID_NIGHT_WREN
	msgbox Night_Dream_Text_Hint2, MSGBOX_DEFAULT
	release
	end

Night_Dream_Text_Lilac0::
	.string "LILAC: You found me! Shh, WREN's\n"
	.string "it.\p"
	.string "He always lets me win. He closes\n"
	.string "his eyes for SO long.$"
	.string "{JPN}{JPN}ライラ「みつかっちゃった！　しーっ　レンが\n"
	.string "おにだよ。\p"
	.string "いつも　かたせて　くれるの。　ずーっと　めを\n"
	.string "つぶっててくれる。$"

Night_Dream_Text_Hint0::
	.string "“...ninety-six...”\p"
	.string "Giggling drifts from the middle of\n"
	.string "town, below the crossroads.$"
	.string "{JPN}{JPN}「‥96‥」\p"
	.string "まちの　まんなか　よつかどの　したから\n"
	.string "わらいごえが　する。$"

Night_Dream_Text_Lilac1::
	.string "LILAC: This is that day, you know.\n"
	.string "I wanted to see if the snow was\l"
	.string "taller up the hill.\p"
	.string "He was only at forty. He didn't see\n"
	.string "me go.$"
	.string "{JPN}{JPN}ライラ「これね　あのひ　なの。　おかの　うえの\n"
	.string "ゆきは　もっと　たかいかなって　みに　いったの。\p"
	.string "レンは　まだ　40だった。　いくの\n"
	.string "みてなかったの。$"

Night_Dream_Text_Hint1::
	.string "“...ninety-seven...”\p"
	.string "Small footprints lead west, toward\n"
	.string "the boulders.$"
	.string "{JPN}{JPN}「‥97‥」\p"
	.string "ちいさな　あしあとが　にしの　いわの　ほうへ\n"
	.string "つづいている。$"

Night_Dream_Text_Lilac2::
	.string "LILAC: I said bye-bye to the house.\n"
	.string "I said it to the mountain. But I\l"
	.string "can't say it to him.\p"
	.string "He won't stop counting. He thinks\n"
	.string "if he never opens his eyes, then\l"
	.string "I'm still hiding.\p"
	.string "Will you tell him it's okay to\n"
	.string "look?$"
	.string "{JPN}{JPN}ライラ「おうちにも　おやまにも　ばいばい\n"
	.string "したの。　でも　レンには　いえない。\p"
	.string "かぞえるのを　やめないんだもん。　めを\n"
	.string "あけなければ　わたしは　まだ\l"
	.string "かくれてるんだって。\p"
	.string "もう　みて　いいよって　いってあげて？$"

Night_Dream_Text_Hint2::
	.string "“...ninety-eight...”\p"
	.string "A boy stands at the manor door with\n"
	.string "his face in his arms.$"
	.string "{JPN}{JPN}「‥98‥」\p"
	.string "やしきの　ドアの　まえで　おとこのこが　うでに\n"
	.string "かおを　うずめている。$"

Night_Dream_EventScript_Wren::
	lock
	playbgm MUS_RG_POKE_TOWER, FALSE
	msgbox Night_Dream_Text_WrenIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_NIGHT_WREN, Night_Dream_Text_WrenDefeat
	playbgm MUS_RG_SLOW_PALLET, FALSE
	message Night_Dream_Text_WrenAsk
	waitmessage
	dynmultipush Night_Dream_Text_ChoiceWake, 0
	dynmultipush Night_Dream_Text_ChoiceStay, 1
	dynmultistack 0, 0, TRUE, 2, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, 1, Night_Dream_WrenStay
	faceplayer
	msgbox Night_Dream_Text_Wake, MSGBOX_DEFAULT
	goto Night_Dream_WrenEnd

Night_Dream_WrenStay::
	setvar VAR_0x8004, 6
	special QoL_NightSet
	msgbox Night_Dream_Text_Stay, MSGBOX_DEFAULT
Night_Dream_WrenEnd::
	closemessage
	setvar VAR_QOL_NIGHT, 6
	fadescreen FADE_TO_WHITE
	delay 60
	special HealPlayerParty
	setvar VAR_0x8004, 6
	specialvar VAR_RESULT, QoL_NightTest
	goto_if_eq VAR_RESULT, TRUE, Night_Dream_EndStay
	msgbox Night_Dream_Text_EndWake, MSGBOX_DEFAULT
	goto Night_Dream_Leave

Night_Dream_EndStay::
	msgbox Night_Dream_Text_EndStay, MSGBOX_DEFAULT
Night_Dream_Leave::
	closemessage
	warpwhitefade MAP_NIGHT_SPIRE_2F, 7, 10
	waitstate
	release
	end

Night_Dream_Text_WrenIntro::
	.string "WREN: ...ninety-nine.\p"
	.string "...ninety-nine.\p"
	.string "...ninety-nine.\p"
	.string "Go away. If I say the next one, I\n"
	.string "have to look. And if I look...\p"
	.string "I WON'T LOOK!$"
	.string "{JPN}{JPN}レン「‥99。\p"
	.string "‥99。\p"
	.string "‥99。\p"
	.string "あっち　いって。　つぎを　いったら　みなきゃ\n"
	.string "いけない。　もし　みて‥\p"
	.string "ぼくは　みない！$"

Night_Dream_Text_WrenDefeat::
	.string "...one hundred.$"
	.string "{JPN}{JPN}‥100。$"

Night_Dream_Text_WrenAsk::
	.string "WREN: I said it. I said a hundred.\p"
	.string "I don't know how to do the next\n"
	.string "part.$"
	.string "{JPN}{JPN}レン「いっちゃった。　100って　いっちゃった。\p"
	.string "このあと　どうすれば　いいか　わからない。$"

Night_Dream_Text_ChoiceWake::
	.string "“Open your eyes.”$"
	.string "{JPN}{JPN}「めを　あけて。」$"

Night_Dream_Text_ChoiceStay::
	.string "“She's behind you.”$"
	.string "{JPN}{JPN}「うしろに　いるよ。」$"

Night_Dream_Text_Wake::
	.string "WREN opens his eyes. The town is\n"
	.string "empty. The snow is coming down.\p"
	.string "WREN: ...She's not here, is she?\p"
	.string "...\p"
	.string "WREN: MARGO still lights the lamps?\n"
	.string "Every night? For me?\p"
	.string "Then somebody ought to tell her I'm\n"
	.string "up.\p"
	.string "A small voice, far away: “You're\n"
	.string "the BEST at counting, WREN!\l"
	.string "Bye-bye!”$"
	.string "{JPN}{JPN}レンは　めを　あけた。　まちには　だれも\n"
	.string "いない。　ゆきが　ふっている。\p"
	.string "レン「‥いないんだね。\p"
	.string "‥‥‥\p"
	.string "レン「マーゴが　まいばん　ランプを？　ぼくの\n"
	.string "ために？\p"
	.string "じゃあ　おきたって　いわなきゃ。\p"
	.string "とおくで　ちいさな　こえが　する。　「レンは\n"
	.string "かぞえるの　せかいいち！　ばいばい！」$"

Night_Dream_Text_Stay::
	.string "WREN turns around.\p"
	.string "LILAC is standing right there, up\n"
	.string "to her knees in snow, trying not to\l"
	.string "laugh.\p"
	.string "WREN: ...Found you.\p"
	.string "LILAC: You took FOREVER!\p"
	.string "He takes her hand. They look up the\n"
	.string "hill, where the snow is taller.\p"
	.string "WREN: Tell MARGO she can go home.\n"
	.string "We're not lost any more.$"
	.string "{JPN}{JPN}レンは　ふりむいた。\p"
	.string "ひざまで　ゆきに　うもれて　わらうのを　こらえた\n"
	.string "ライラが　いた。\p"
	.string "レン「‥みーつけた。\p"
	.string "ライラ「おそいよ！\p"
	.string "てを　つないで　ふたりは　おかを　みあげた。\n"
	.string "ゆきが　もっと　たかい　ところを。\p"
	.string "レン「マーゴに　かえって　いいよって　つたえて。\n"
	.string "もう　まいごじゃ　ないから。$"

Night_Dream_Text_EndWake::
	.string "An old man sits up on the stone,\n"
	.string "very slowly, and looks at the\l"
	.string "window.\p"
	.string "“Is that... the sun?”\p"
	.string "The LONG NIGHT is over.$"
	.string "{JPN}{JPN}いしの　うえで　おじいさんが　ゆっくり\n"
	.string "おきあがり　まどを　みた。\p"
	.string "「あれは‥　おひさま？」\p"
	.string "ながい　よるが　おわった。$"

Night_Dream_Text_EndStay::
	.string "The stone is empty, except for a\n"
	.string "little snow. It doesn't melt.\p"
	.string "Outside the window, the sun comes\n"
	.string "up.\p"
	.string "The LONG NIGHT is over.$"
	.string "{JPN}{JPN}いしの　うえには　すこしの　ゆきだけ。　とけない\n"
	.string "ゆきだ。\p"
	.string "まどの　そとに　おひさまが　のぼる。\p"
	.string "ながい　よるが　おわった。$"
