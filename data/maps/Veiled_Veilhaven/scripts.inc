Veiled_Veilhaven_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, QoL_Night_Veilhaven_OnTransition
	.byte 0

Veiled_Veilhaven_EventScript_SignManor::
	msgbox Veiled_Veilhaven_Text_SignManor, MSGBOX_SIGN
	end

Veiled_Veilhaven_Text_SignManor::
	.string "THE OLD MANOR\n"
	.string "Empty for sixty years. KEEP OUT!$"
	.string "{JPN}{JPN}ふるい　おやしき\n"
	.string "60ねん　あきや。　たちいり　きんし！$"

Veiled_Veilhaven_EventScript_SignCup::
	msgbox Veiled_Veilhaven_Text_SignCup, MSGBOX_SIGN
	end

Veiled_Veilhaven_Text_SignCup::
	.string "CHAMPIONS' CUP STADIUM\n"
	.string "Proud sponsor: MADAM ONYX$"
	.string "{JPN}{JPN}チャンピオンズカップ　スタジアム\n"
	.string "スポンサー:　マダム・オニキス$"

Veiled_Veilhaven_EventScript_SignPeak::
	msgbox Veiled_Veilhaven_Text_SignPeak, MSGBOX_SIGN
	end

Veiled_Veilhaven_Text_SignPeak::
	.string "NORTH: FROSTVEIL PEAK\n"
	.string "Beware of the ice!$"
	.string "{JPN}{JPN}きた:　こおりベールやま\n"
	.string "こおりに　ちゅうい！$"

Veiled_Veilhaven_EventScript_SignTown::
	msgbox Veiled_Veilhaven_Text_SignTown, MSGBOX_SIGN
	end

Veiled_Veilhaven_Text_SignTown::
	.string "VEILHAVEN\n"
	.string "The harbor behind the mist\p"
	.string "EAST: SAFARI RESERVE$"
	.string "{JPN}{JPN}ベールみなと\n"
	.string "きりの　むこうの　みなとまち\p"
	.string "ひがし:　サファリほごく$"

Veiled_Veilhaven_EventScript_Fisher::
	msgbox Veiled_Veilhaven_Text_Fisher, MSGBOX_NPC
	end

Veiled_Veilhaven_Text_Fisher::
	.string "The mist here hides a lot. Ghosts\n"
	.string "in the manor, ice on the peak...\p"
	.string "And people in violet coats who\n"
	.string "never say hello.$"
	.string "{JPN}{JPN}ここの　きりは　いろいろ　かくしてる。　やしきの\n"
	.string "ゆうれい　やまの　こおり‥\p"
	.string "それに　あいさつも　しない　むらさきの　コートの\n"
	.string "れんちゅう。$"

Veiled_Veilhaven_EventScript_Boy::
	msgbox Veiled_Veilhaven_Text_Boy, MSGBOX_NPC
	end

Veiled_Veilhaven_Text_Boy::
	.string "My LILLIPUP went missing at the\n"
	.string "RESERVE. Lots of POKéMON have!$"
	.string "{JPN}{JPN}ぼくの　ヨーテリーが　ほごくで　いなくなった。\n"
	.string "みんなの　ポケモンも　だよ！$"

Veiled_Veilhaven_EventScript_OldWoman::
	msgbox Veiled_Veilhaven_Text_OldWoman, MSGBOX_NPC
	end

Veiled_Veilhaven_Text_OldWoman::
	.string "Sixty years ago a little girl\n"
	.string "lived in the manor. She loved\l"
	.string "snow. She loved it too much.$"
	.string "{JPN}{JPN}60ねんまえ　あの　やしきに　ちいさな\n"
	.string "おんなのこが　いた。　ゆきが　だいすきでね。\l"
	.string "すきすぎたのよ。$"

Veiled_Veilhaven_OnTransition::
	setflag FLAG_QOL_VEILED_FLY
	call_if_ge VAR_QOL_UMBRA, 1, Veiled_Veilhaven_ManorOpen
	end

Veiled_Veilhaven_ManorOpen::
	setflag FLAG_TEMP_1
	return

Veiled_Veilhaven_EventScript_Guard::
	msgbox Veiled_Veilhaven_Text_Guard, MSGBOX_NPC
	end

Veiled_Veilhaven_Text_Guard::
	.string "The manor is off limits. People\n"
	.string "hear a ghost crying in there!\p"
	.string "If you want to help, POKéMON are\n"
	.string "vanishing in the SAFARI RESERVE,\l"
	.string "east of town.$"
	.string "{JPN}{JPN}やしきは　たちいり　きんしです。　ゆうれいの\n"
	.string "なきごえが　するんです！\p"
	.string "まちの　ひがしの　サファリほごくで　ポケモンが\n"
	.string "きえています。　そちらを　たすけてください。$"

QoL_Veiled_EventScript_Sailor::
	lock
	faceplayer
	message QoL_Skyrift_Ferry_Text_Where
	waitmessage
	dynmultipush QoL_Skyrift_Ferry_Text_Vermilion, 0
	call_if_set FLAG_QOL_STARFALL_DONE, QoL_Tidal_PushLanternport
	dynmultipush QoL_Tidal_Text_Dest, 3
	call QoL_Tidal_PushSkyrift
	dynmultipush QoL_Text_DestCancel, 9
	dynmultistack 0, 0, FALSE, 5, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, QoL_EventScript_SailToKanto
	case 1, QoL_EventScript_SailToSeika
	case 2, QoL_EventScript_SailToSkyrift
	case 3, QoL_EventScript_SailToTidal
	msgbox QoL_Text_TidalComeBack, MSGBOX_DEFAULT
	release
	end

QoL_EventScript_PushVeiled::
	goto_if_unset FLAG_SYS_GAME_CLEAR, Common_EventScript_NopReturn
	dynmultipush QoL_Veiled_Text_Dest, 10
	return

QoL_EventScript_SailToVeiled::
	call QoL_EventScript_SetSail
	warp MAP_VEILED_VEILHAVEN, 22, 34
	waitstate
	release
	end

QoL_Veiled_Text_Dest::
	.string "VEILED ISLES$"
	.string "{JPN}{JPN}ベールしょとう$"

QoL_Veiled_Gate_Text_Prize0::
	.string "EXP. CANDY XL: 6$"
	.string "{JPN}{JPN}けいけんアメXL　6$"

QoL_Veiled_Gate_Text_Prize1::
	.string "BOTTLE CAP: 10$"
	.string "{JPN}{JPN}ぎんのおうかん　10$"

QoL_Veiled_Gate_Text_Prize2::
	.string "ABILITY CAPSULE: 14$"
	.string "{JPN}{JPN}とくせいカプセル　14$"

QoL_Veiled_Gate_Text_Prize3::
	.string "ABILITY PATCH: 20$"
	.string "{JPN}{JPN}とくせいパッチ　20$"

QoL_Veiled_Gate_Text_Prize4::
	.string "GOLD BOTTLE CAP: 30$"
	.string "{JPN}{JPN}きんのおうかん　30$"

QoL_Veiled_Gate_Text_Prize5::
	.string "MASTER BALL: 50$"
	.string "{JPN}{JPN}マスターボール　50$"

QoL_Veiled_Gate_EventScript_Gate::
	lock
	special QoL_MirageInfo
	msgbox QoL_Veiled_Gate_Text_Gate, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, QoL_Veiled_Gate_Close
	special QoL_MirageStart
	goto QoL_Veiled_Mirage_Deeper

QoL_Veiled_Gate_Close::
	closemessage
	release
	end

QoL_Veiled_Gate_EventScript_Scholar::
	lock
	faceplayer
	special QoL_MirageInfo
	goto_if_ne VAR_QOL_UMBRA, 3, QoL_Veiled_Gate_Shop
	goto_if_lt VAR_0x8005, 5, QoL_Veiled_Gate_NeedPrism
	setvar VAR_QOL_UMBRA, 4
	msgbox QoL_Veiled_Gate_Text_Prism, MSGBOX_DEFAULT
	playfanfare MUS_RG_OBTAIN_KEY_ITEM
	message QoL_Veiled_Gate_Text_GotPrism
	waitmessage
	waitfanfare
	waitbuttonpress
	goto QoL_Veiled_Gate_Shop

QoL_Veiled_Gate_NeedPrism::
	msgbox QoL_Veiled_Gate_Text_NeedPrism, MSGBOX_DEFAULT
QoL_Veiled_Gate_Shop::
	special QoL_MirageInfo
	message QoL_Veiled_Gate_Text_Shop
	waitmessage
	dynmultipush QoL_Veiled_Gate_Text_Prize0, 0
	dynmultipush QoL_Veiled_Gate_Text_Prize1, 1
	dynmultipush QoL_Veiled_Gate_Text_Prize2, 2
	dynmultipush QoL_Veiled_Gate_Text_Prize3, 3
	dynmultipush QoL_Veiled_Gate_Text_Prize4, 4
	dynmultipush QoL_Veiled_Gate_Text_Prize5, 5
	dynmultipush QoL_Text_DestCancel, 9
	dynmultistack 0, 0, FALSE, 5, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, QoL_Veiled_Gate_Buy0
	case 1, QoL_Veiled_Gate_Buy1
	case 2, QoL_Veiled_Gate_Buy2
	case 3, QoL_Veiled_Gate_Buy3
	case 4, QoL_Veiled_Gate_Buy4
	case 5, QoL_Veiled_Gate_Buy5
	msgbox QoL_Veiled_Gate_Text_Bye, MSGBOX_DEFAULT
	release
	end

QoL_Veiled_Gate_Poor::
	msgbox QoL_Veiled_Gate_Text_Poor, MSGBOX_DEFAULT
	goto QoL_Veiled_Gate_Shop

QoL_Veiled_Gate_Buy0::
	setvar VAR_0x8004, 6
	special QoL_MiragePay
	goto_if_eq VAR_RESULT, FALSE, QoL_Veiled_Gate_Poor
	giveitem ITEM_EXP_CANDY_XL
	goto QoL_Veiled_Gate_Shop

QoL_Veiled_Gate_Buy1::
	setvar VAR_0x8004, 10
	special QoL_MiragePay
	goto_if_eq VAR_RESULT, FALSE, QoL_Veiled_Gate_Poor
	giveitem ITEM_BOTTLE_CAP
	goto QoL_Veiled_Gate_Shop

QoL_Veiled_Gate_Buy2::
	setvar VAR_0x8004, 14
	special QoL_MiragePay
	goto_if_eq VAR_RESULT, FALSE, QoL_Veiled_Gate_Poor
	giveitem ITEM_ABILITY_CAPSULE
	goto QoL_Veiled_Gate_Shop

QoL_Veiled_Gate_Buy3::
	setvar VAR_0x8004, 20
	special QoL_MiragePay
	goto_if_eq VAR_RESULT, FALSE, QoL_Veiled_Gate_Poor
	giveitem ITEM_ABILITY_PATCH
	goto QoL_Veiled_Gate_Shop

QoL_Veiled_Gate_Buy4::
	setvar VAR_0x8004, 30
	special QoL_MiragePay
	goto_if_eq VAR_RESULT, FALSE, QoL_Veiled_Gate_Poor
	giveitem ITEM_GOLD_BOTTLE_CAP
	goto QoL_Veiled_Gate_Shop

QoL_Veiled_Gate_Buy5::
	setvar VAR_0x8004, 50
	special QoL_MiragePay
	goto_if_eq VAR_RESULT, FALSE, QoL_Veiled_Gate_Poor
	giveitem ITEM_MASTER_BALL
	goto QoL_Veiled_Gate_Shop

QoL_Veiled_Gate_Text_Gate::
	.string "The MIRAGE DUNGEON. Its floors are\n"
	.string "never the same twice. A guardian\l"
	.string "waits on every fifth.\p"
	.string "Step inside?$"
	.string "{JPN}{JPN}まぼろしダンジョン。　はいるたびに　かたちが\n"
	.string "かわる。　5かいごとに　まもりぬしが　いる。\p"
	.string "はいる？$"

QoL_Veiled_Gate_Text_Shop::
	.string "SCHOLAR: SHARDS, please! You have\n"
	.string "{STR_VAR_3}. What would you like?$"
	.string "{JPN}{JPN}がくしゃ「カケラを　こうかんしよう！　いま\n"
	.string "{STR_VAR_3}こ。　なにが　いい？$"

QoL_Veiled_Gate_Text_Poor::
	.string "Not enough SHARDS for that. Leave\n"
	.string "the dungeon on your feet and you\l"
	.string "keep what you carry!$"
	.string "{JPN}{JPN}カケラが　たりないね。　たおれずに　でれば\n"
	.string "もちかえれるよ！$"

QoL_Veiled_Gate_Text_Bye::
	.string "Dream safely!$"
	.string "{JPN}{JPN}よい　ゆめを！$"

QoL_Veiled_Gate_Text_NeedPrism::
	.string "SCHOLAR: A violet barrier in the\n"
	.string "stadium? Rift energy, like this!\p"
	.string "The guardian on FLOOR 5 has a PRISM\n"
	.string "that cuts through it. Reach FLOOR\l"
	.string "5 and come back out!$"
	.string "{JPN}{JPN}がくしゃ「スタジアムに　むらさきの　バリア？\n"
	.string "これと　おなじ　ちからだ！\p"
	.string "5かいの　まもりぬしが　プリズムを　もっている。\n"
	.string "5かいまで　いって　もどっておいで！$"

QoL_Veiled_Gate_Text_Prism::
	.string "SCHOLAR: You've been to FLOOR 5!\n"
	.string "That glow on you is no ordinary\l"
	.string "light. Hold still...$"
	.string "{JPN}{JPN}がくしゃ「5かいまで　いったんだね！　その\n"
	.string "ひかり‥　うごかないで‥$"

QoL_Veiled_Gate_Text_GotPrism::
	.string "{PLAYER} received the RIFT PRISM!\n"
	.string "It will break the stadium barrier.$"
	.string "{JPN}{JPN}{PLAYER}は　さけめの　プリズムを\n"
	.string "もらった！\l"
	.string "スタジアムの　バリアを　やぶれる。$"

QoL_Night_Veilhaven_OnTransition::
	call_if_lt VAR_QOL_UMBRA, 5, QoL_Night_NotYet
	goto Veiled_Veilhaven_OnTransition

QoL_Night_NotYet::
	setflag FLAG_TEMP_2
	return

QoL_Night_EventScript_Slate::
	lock
	faceplayer
	goto_if_ge VAR_QOL_NIGHT, 1, QoL_Night_SlateAgain
	msgbox QoL_Night_Text_Slate, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, QoL_Night_SlateNo
	goto QoL_Night_Sail

QoL_Night_SlateAgain::
	msgbox QoL_Night_Text_SlateAgain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, QoL_Night_SlateNo
QoL_Night_Sail::
	closemessage
	playse SE_SHIP
	fadescreen FADE_TO_BLACK
	delay 60
	warp MAP_NIGHT_LULLWATER, 20, 32
	waitstate
	release
	end

QoL_Night_SlateNo::
	msgbox QoL_Night_Text_SlateNo, MSGBOX_DEFAULT
	release
	end

QoL_Night_EventScript_Jet::
	lock
	faceplayer
	goto_if_ge VAR_QOL_NIGHT, 6, QoL_Night_JetAfter
	msgbox QoL_Night_Text_Jet, MSGBOX_DEFAULT
	release
	end

QoL_Night_JetAfter::
	msgbox QoL_Night_Text_JetAfter, MSGBOX_DEFAULT
	release
	end

QoL_Night_Text_Slate::
	.string "SLATE: Don't reach for your BALLS.\n"
	.string "We're done with all that.\p"
	.string "MADAM used to talk to the dark. We\n"
	.string "thought she was lonely. But JET and\l"
	.string "I heard it too. The dark was\l"
	.string "counting.\p"
	.string "“...thirty-nine. Forty.”\p"
	.string "There's a town across the water\n"
	.string "that counts along with it, fast\l"
	.string "asleep. We can't fix it alone.\p"
	.string "Will you sail to LULLWATER with us?$"
	.string "{JPN}{JPN}スレート「ボールは　しまえ。　もう　わるさは\n"
	.string "しない。\p"
	.string "マダムは　くらやみと　はなしてた。\n"
	.string "さびしいんだと　おもってた。　だが　おれたちにも\l"
	.string "きこえた。　くらやみは　かぞえてたんだ。\p"
	.string "「‥39。　40。」\p"
	.string "うみの　むこうに　ねむったまま　いっしょに\n"
	.string "かぞえる　まちが　ある。　おれたちだけじゃ\l"
	.string "むりだ。\p"
	.string "ララバイみなとへ　いっしょに　いくか？$"

QoL_Night_Text_SlateAgain::
	.string "SLATE: The boat's ready. LULLWATER?$"
	.string "{JPN}{JPN}スレート「ふねは　だせる。　ララバイみなとか？$"

QoL_Night_Text_SlateNo::
	.string "SLATE: Then sleep on it. While you\n"
	.string "still wake up afterwards.$"
	.string "{JPN}{JPN}スレート「なら　ひとばん　ねて　かんがえろ。\n"
	.string "めが　さめる　うちにな。$"

QoL_Night_Text_Jet::
	.string "JET: I gave back the POKéMON. All\n"
	.string "of them. It took nine days.\p"
	.string "I thought I'd sleep better.$"
	.string "{JPN}{JPN}ジェット「ポケモンは　ぜんぶ　かえしたわ。\n"
	.string "9にち　かかった。\p"
	.string "これで　よく　ねむれると　おもったのに。$"

QoL_Night_Text_JetAfter::
	.string "JET: I slept eleven hours. SLATE\n"
	.string "thought I was cursed again!$"
	.string "{JPN}{JPN}ジェット「11じかんも　ねちゃった。　スレートが\n"
	.string "また　のろいかと　おもったって！$"
