Night_Lullwater_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Night_Lullwater_OnTransition
	.byte 0

Night_Lullwater_OnTransition::
	setflag FLAG_QOL_NIGHT_FLY
	setvar VAR_0x8004, 0
	setvar VAR_0x8005, 0
	setvar VAR_0x8006, FLAG_TEMP_1
	special QoL_NightStage
	call_if_ge VAR_QOL_NIGHT, 6, Night_Lullwater_Dawn
	end

Night_Lullwater_Dawn::
	setweather WEATHER_SUNNY
	return

Night_Lullwater_EventScript_SignHouse::
	msgbox Night_Lullwater_Text_SignHouse, MSGBOX_SIGN
	end

Night_Lullwater_Text_SignHouse::
	.string "MARGO, lamplighter$"
	.string "{JPN}{JPN}てんとうし　マーゴの　いえ$"

Night_Lullwater_EventScript_SignTown::
	msgbox Night_Lullwater_Text_SignTown, MSGBOX_SIGN
	end

Night_Lullwater_Text_SignTown::
	.string "LULLWATER\n"
	.string "The harbor that never sleeps\p"
	.string "Someone has crossed out “never”.$"
	.string "{JPN}{JPN}ララバイみなと\n"
	.string "ねむらない　みなとまち\p"
	.string "「ない」の　じが　けされている。$"

Night_Lullwater_EventScript_SignFen::
	msgbox Night_Lullwater_Text_SignFen, MSGBOX_SIGN
	end

Night_Lullwater_Text_SignFen::
	.string "NORTH: GLOAMFEN\n"
	.string "Follow the lamps.$"
	.string "{JPN}{JPN}きた:　うすやみのぬま\n"
	.string "ランプを　たどること。$"

Night_Lullwater_EventScript_Locked::
	msgbox Night_Lullwater_Text_Locked, MSGBOX_SIGN
	end

Night_Lullwater_Text_Locked::
	.string "Snoring comes through the door, in\n"
	.string "perfect time with the waves.$"
	.string "{JPN}{JPN}ドアの　むこうから　いびきが　きこえる。　なみの\n"
	.string "おとと　ぴったり　おなじだ。$"

Night_Lullwater_EventScript_Margo::
	lock
	faceplayer
	msgbox Night_Lullwater_Text_Margo, MSGBOX_DEFAULT
	closemessage
	setvar VAR_QOL_NIGHT, 1
	fadescreenswapbuffers FADE_TO_BLACK
	setflag FLAG_TEMP_1
	removeobject LOCALID_NIGHT_MARGO
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

Night_Lullwater_Text_Margo::
	.string "You're awake! Oh, thank goodness.\p"
	.string "I'm MARGO. I light the lamps in the\n"
	.string "fen. Three weeks ago, every one of\l"
	.string "them fell asleep, and the town\l"
	.string "after.\p"
	.string "I know that voice they mumble with.\p"
	.string "I had a friend once. LILAC. The\n"
	.string "snow took her when we were nine.\l"
	.string "Her big brother WREN rowed here to\l"
	.string "beg the moon to give her back.\p"
	.string "He climbed the SPIRE, lay down, and\n"
	.string "never woke. That was sixty years\l"
	.string "ago. And now he's counting out\l"
	.string "loud.\p"
	.string "Light my five lamps, and the way to\n"
	.string "the SPIRE will open. Please.$"
	.string "{JPN}{JPN}おきてる　ひとが　いた！　ああ　よかった。\p"
	.string "わたしは　マーゴ。　ぬまの　ランプの\n"
	.string "てんとうしだよ。　3しゅうかんまえ　ランプが\l"
	.string "みんな　ねむって　それから　まちも　ねむったの。\p"
	.string "みんなの　ねごとの　こえ‥　しってる\n"
	.string "こえなのよ。\p"
	.string "むかし　ライラという　ともだちが　いた。\n"
	.string "9さいの　とき　ゆきに　つれていかれた。\l"
	.string "おにいさんの　レンは　つきに　おねがいしに\l"
	.string "ここまで　ふねを　こいできた。\p"
	.string "とうに　のぼって　よこに　なって　それきり\n"
	.string "おきなかった。　60ねんまえの　ことよ。　その\l"
	.string "こが　いま　こえに　だして　かぞえてる。\p"
	.string "5つの　ランプを　ともせば　とうへの　みちが\n"
	.string "ひらく。　おねがい。$"

Night_Lullwater_EventScript_Fisher::
	lock
	goto_if_ge VAR_QOL_NIGHT, 6, Night_Lullwater_FisherAwake
	msgbox Night_Lullwater_Text_Fisher, MSGBOX_DEFAULT
	release
	end

Night_Lullwater_FisherAwake::
	faceplayer
	msgbox Night_Lullwater_Text_FisherAwake, MSGBOX_DEFAULT
	release
	end

Night_Lullwater_Text_Fisher::
	.string "He's asleep on his feet, line still\n"
	.string "in the water.\p"
	.string "“...forty-one... forty-two...”$"
	.string "{JPN}{JPN}たったまま　ねむっている。　つりいとは　うみの\n"
	.string "なか。\p"
	.string "「‥41‥　42‥」$"

Night_Lullwater_Text_FisherAwake::
	.string "I dreamed I was counting! I got to\n"
	.string "ninety-nine and caught a MAGIKARP.$"
	.string "{JPN}{JPN}かぞえる　ゆめを　みたよ！　99まで　いったら\n"
	.string "コイキングが　つれた。$"

Night_Lullwater_EventScript_Girl::
	lock
	goto_if_ge VAR_QOL_NIGHT, 6, Night_Lullwater_GirlAwake
	msgbox Night_Lullwater_Text_Girl, MSGBOX_DEFAULT
	release
	end

Night_Lullwater_GirlAwake::
	faceplayer
	msgbox Night_Lullwater_Text_GirlAwake, MSGBOX_DEFAULT
	release
	end

Night_Lullwater_Text_Girl::
	.string "She's curled around a doll.\p"
	.string "“...forty-three... no peeking...”$"
	.string "{JPN}{JPN}にんぎょうを　だいて　ねむっている。\p"
	.string "「‥43‥　みちゃ　だめ‥」$"

Night_Lullwater_Text_GirlAwake::
	.string "Wanna play hide and seek? You're\n"
	.string "it! But only count to TEN, okay?$"
	.string "{JPN}{JPN}かくれんぼ　しよ！　あなたが　おに！　でも\n"
	.string "10までしか　かぞえちゃ　だめだよ？$"

Night_Lullwater_EventScript_Gent::
	lock
	goto_if_ge VAR_QOL_NIGHT, 6, Night_Lullwater_GentAwake
	msgbox Night_Lullwater_Text_Gent, MSGBOX_DEFAULT
	release
	end

Night_Lullwater_GentAwake::
	faceplayer
	msgbox Night_Lullwater_Text_GentAwake, MSGBOX_DEFAULT
	release
	end

Night_Lullwater_Text_Gent::
	.string "He dozes against his cane.\p"
	.string "“...forty-four... it's so cold...”$"
	.string "{JPN}{JPN}つえに　もたれて　ねむっている。\p"
	.string "「‥44‥　さむい‥」$"

Night_Lullwater_Text_GentAwake::
	.string "Three weeks of sleep and I'm still\n"
	.string "tired. Typical.$"
	.string "{JPN}{JPN}3しゅうかんも　ねたのに　まだ　ねむい。\n"
	.string "いつもの　ことだ。$"

Night_Lullwater_EventScript_Grunt::
	lock
	goto_if_ge VAR_QOL_NIGHT, 6, Night_Lullwater_GruntAwake
	msgbox Night_Lullwater_Text_Grunt, MSGBOX_DEFAULT
	release
	end

Night_Lullwater_GruntAwake::
	faceplayer
	msgbox Night_Lullwater_Text_GruntAwake, MSGBOX_DEFAULT
	release
	end

Night_Lullwater_Text_Grunt::
	.string "Somebody in a violet coat, snoring.\p"
	.string "“...forty-five... it's velvet...”$"
	.string "{JPN}{JPN}むらさきの　コートの　ひとが　いびきを\n"
	.string "かいている。\p"
	.string "「‥45‥　ベルベットだぞ‥」$"

Night_Lullwater_Text_GruntAwake::
	.string "I quit UMBRA. I kept the coat. It\n"
	.string "has really good pockets.$"
	.string "{JPN}{JPN}アンブラだんは　やめた。　コートは　もらった。\n"
	.string "ポケットが　べんりなんだ。$"

Night_Lullwater_EventScript_Slate::
	lock
	faceplayer
	goto_if_ge VAR_QOL_NIGHT, 6, Night_Lullwater_SlateAfter
	msgbox Night_Lullwater_Text_Slate, MSGBOX_YESNO
	goto Night_Lullwater_SlateChoice

Night_Lullwater_SlateAfter::
	msgbox Night_Lullwater_Text_SlateAfter, MSGBOX_YESNO
Night_Lullwater_SlateChoice::
	goto_if_eq VAR_RESULT, NO, Night_Lullwater_SlateStay
	closemessage
	playse SE_SHIP
	fadescreen FADE_TO_BLACK
	delay 60
	warp MAP_VEILED_VEILHAVEN, 18, 31
	waitstate
	release
	end

Night_Lullwater_SlateStay::
	closemessage
	release
	end

Night_Lullwater_Text_Slate::
	.string "SLATE: JET went ahead to look at\n"
	.string "the fen. I'm minding the boat.\p"
	.string "Back to VEILHAVEN?$"
	.string "{JPN}{JPN}スレート「ジェットは　さきに　ぬまを　みに\n"
	.string "いった。　おれは　ふねの　ばんだ。\p"
	.string "ベールみなとへ　もどるか？$"

Night_Lullwater_Text_SlateAfter::
	.string "SLATE: They wave at me here. Every\n"
	.string "morning. I don't know what to do\l"
	.string "with my face.\p"
	.string "Back to VEILHAVEN?$"
	.string "{JPN}{JPN}スレート「ここの　れんちゅうは　まいあさ　てを\n"
	.string "ふってくる。　どんな　かおを　すれば　いいんだ。\p"
	.string "ベールみなとへ　もどるか？$"
