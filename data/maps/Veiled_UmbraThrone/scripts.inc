Veiled_UmbraThrone_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Veiled_UmbraThrone_OnTransition
	.byte 0

Veiled_UmbraThrone_OnTransition::
	call_if_ge VAR_QOL_UMBRA, 5, Veiled_UmbraThrone_Cleared
	end

Veiled_UmbraThrone_Cleared::
	setflag FLAG_TEMP_1
	return

Veiled_UmbraThrone_EventScript_Slate::
	trainerbattle_single TRAINER_VEILED_SLATE_BASE, Veiled_UmbraThrone_Text_SlateIntro, Veiled_UmbraThrone_Text_SlateDefeat
	msgbox Veiled_UmbraThrone_Text_SlatePost, MSGBOX_AUTOCLOSE
	end

Veiled_UmbraThrone_EventScript_Jet::
	trainerbattle_single TRAINER_VEILED_JET_BASE, Veiled_UmbraThrone_Text_JetIntro, Veiled_UmbraThrone_Text_JetDefeat
	msgbox Veiled_UmbraThrone_Text_JetPost, MSGBOX_AUTOCLOSE
	end

Veiled_UmbraThrone_Text_SlateIntro::
	.string "SLATE: No ghosts down here. Only\n"
	.string "me.$"
	.string "{JPN}{JPN}スレート「ここに　ゆうれいは　いない。\n"
	.string "おれだけだ。$"

Veiled_UmbraThrone_Text_SlateDefeat::
	.string "Then the shadow passes to you.$"
	.string "{JPN}{JPN}かげは　おまえに　うつった。$"

Veiled_UmbraThrone_Text_SlatePost::
	.string "SLATE: That girl in the manor... I\n"
	.string "heard her too. I didn't know what\l"
	.string "to do about it.$"
	.string "{JPN}{JPN}スレート「あの　やしきの　こ‥　おれにも\n"
	.string "きこえていた。　どうすれば　いいか\l"
	.string "わからなかった。$"

Veiled_UmbraThrone_Text_JetIntro::
	.string "JET: You owe me a dragon!$"
	.string "{JPN}{JPN}ジェット「ドラゴンを　かえしてよ！$"

Veiled_UmbraThrone_Text_JetDefeat::
	.string "Fine! Keep it!$"
	.string "{JPN}{JPN}もういいわよ！$"

Veiled_UmbraThrone_Text_JetPost::
	.string "JET: MADAM said nobody would get\n"
	.string "hurt. I stopped asking who she\l"
	.string "meant.$"
	.string "{JPN}{JPN}ジェット「だれも　きずつかないって　マダムは\n"
	.string "いった。　だれの　ことか　きくのを　やめてたの。$"

Veiled_UmbraThrone_EventScript_Onyx::
	lock
	faceplayer
	goto_if_not_defeated TRAINER_VEILED_SLATE_BASE, Veiled_UmbraThrone_OnyxGuarded
	goto_if_not_defeated TRAINER_VEILED_JET_BASE, Veiled_UmbraThrone_OnyxGuarded
	playbgm MUS_ENCOUNTER_MAGMA, FALSE
	msgbox Veiled_UmbraThrone_Text_OnyxIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_VEILED_ONYX, Veiled_UmbraThrone_Text_OnyxDefeat
	msgbox Veiled_UmbraThrone_Text_OnyxAfter, MSGBOX_DEFAULT
	closemessage
	setvar VAR_QOL_UMBRA, 5
	fadescreen FADE_TO_BLACK
	setflag FLAG_TEMP_1
	removeobject LOCALID_VEILED_THRONE_ONYX
	removeobject LOCALID_VEILED_THRONE_SLATE
	removeobject LOCALID_VEILED_THRONE_JET
	fadedefaultbgm
	fadescreen FADE_FROM_BLACK
	msgbox Veiled_UmbraThrone_Text_End, MSGBOX_DEFAULT
	giveitem ITEM_MASTER_BALL
	msgbox Veiled_UmbraThrone_Text_End2, MSGBOX_DEFAULT
	release
	end

Veiled_UmbraThrone_OnyxGuarded::
	msgbox Veiled_UmbraThrone_Text_OnyxGuarded, MSGBOX_DEFAULT
	release
	end

Veiled_UmbraThrone_Text_OnyxGuarded::
	.string "ONYX: SLATE. JET. Our guest seems\n"
	.string "lost.$"
	.string "{JPN}{JPN}オニキス「スレート。　ジェット。　おきゃくさまが\n"
	.string "まよって　いらっしゃるわ。$"

Veiled_UmbraThrone_Text_OnyxIntro::
	.string "ONYX: You could have had front-row\n"
	.string "seats, darling.\p"
	.string "I was CHAMPION once. When I lost,\n"
	.string "the crowd left before I'd dried my\l"
	.string "eyes.\p"
	.string "So I'll gather every CHAMPION's\n"
	.string "POKéMON in one room and turn off\l"
	.string "the lights. No more crowds. No more\l"
	.string "CHAMPIONS.\p"
	.string "Starting with you!$"
	.string "{JPN}{JPN}オニキス「さいぜんれつの　せきを　あげたのに。\p"
	.string "わたくしも　むかし　チャンピオンでしたの。\n"
	.string "まけた　よる　なみだが　かわく　まえに　みんな\l"
	.string "かえっていったわ。\p"
	.string "だから　すべての　チャンピオンの　ポケモンを\n"
	.string "あつめて　あかりを　けすの。　かんきゃくも\l"
	.string "チャンピオンも　もう　いらない。\p"
	.string "まずは　あなたから！$"

Veiled_UmbraThrone_Text_OnyxDefeat::
	.string "And still nobody claps for me...$"
	.string "{JPN}{JPN}やっぱり　だれも　はくしゅ　してくれない‥$"

Veiled_UmbraThrone_Text_OnyxAfter::
	.string "ONYX: ...You're not leaving?\p"
	.string "You lost once too, didn't you? And\n"
	.string "you came back anyway.\p"
	.string "Tell them the stadium is paid for.\n"
	.string "Open it. Somebody ought to hear\l"
	.string "that crowd.$"
	.string "{JPN}{JPN}オニキス「‥かえらないの？\p"
	.string "あなたも　まけた　ことが　あるのね。　それでも\n"
	.string "もどってきた。\p"
	.string "スタジアムの　おかねは　はらって　あるわ。\n"
	.string "あけなさい。　だれかが　あの　かんせいを\l"
	.string "きくべきよ。$"

Veiled_UmbraThrone_Text_End::
	.string "TEAM UMBRA has broken up! You open\n"
	.string "the cages one by one.\p"
	.string "There's a note on the last one:\n"
	.string "“For whoever stops me.”$"
	.string "{JPN}{JPN}アンブラだんは　かいさんした！　おりを\n"
	.string "ひとつずつ　あけた。\p"
	.string "さいごの　おりに　メモが　ある。\n"
	.string "「わたくしを　とめた　ひとへ」$"

Veiled_UmbraThrone_Text_End2::
	.string "Up in the arena, people are\n"
	.string "cheering. The CHAMPIONS' CUP is\l"
	.string "open!$"
	.string "{JPN}{JPN}うえから　かんせいが　きこえる。\n"
	.string "チャンピオンズカップの　はじまりだ！$"
