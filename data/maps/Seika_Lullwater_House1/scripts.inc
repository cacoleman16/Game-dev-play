Seika_Lullwater_House1_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Seika_Lullwater_House1_OnTransition
	.byte 0

Seika_Lullwater_House1_OnTransition::
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 99
	setvar VAR_0x8006, FLAG_TEMP_1
	special QoL_NightStage
	setvar VAR_0x8004, 6
	setvar VAR_0x8005, 99
	setvar VAR_0x8006, FLAG_TEMP_2
	special QoL_NightStage
	setvar VAR_0x8004, 6
	setvar VAR_0x8005, FLAG_TEMP_2
	special QoL_NightHide
	end

Seika_Lullwater_House1_EventScript_Margo::
	lock
	faceplayer
	goto_if_ge VAR_QOL_NIGHT, 6, Seika_Lullwater_House1_Over
	goto_if_ge VAR_QOL_NIGHT, 3, Seika_Lullwater_House1_Climb
	goto_if_ge VAR_QOL_NIGHT, 2, Seika_Lullwater_House1_Lit
	msgbox Seika_Lullwater_House1_Text_Lamps, MSGBOX_DEFAULT
	release
	end

Seika_Lullwater_House1_Lit::
	msgbox Seika_Lullwater_House1_Text_Lit, MSGBOX_DEFAULT
	release
	end

Seika_Lullwater_House1_Climb::
	msgbox Seika_Lullwater_House1_Text_Climb, MSGBOX_DEFAULT
	release
	end

Seika_Lullwater_House1_Over::
	setvar VAR_0x8004, 6
	specialvar VAR_RESULT, QoL_NightTest
	goto_if_eq VAR_RESULT, TRUE, Seika_Lullwater_House1_Stay
	msgbox Seika_Lullwater_House1_Text_Woke, MSGBOX_DEFAULT
	release
	end

Seika_Lullwater_House1_Stay::
	setvar VAR_0x8004, 7
	specialvar VAR_RESULT, QoL_NightTest
	goto_if_eq VAR_RESULT, TRUE, Seika_Lullwater_House1_StayDone
	msgbox Seika_Lullwater_House1_Text_Stay, MSGBOX_DEFAULT
	givemon SPECIES_FROSLASS, 60, ITEM_NEVER_MELT_ICE, shinyMode=SHINY_MODE_ALWAYS
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Seika_Lullwater_House1_NoRoom
	setvar VAR_0x8004, 7
	special QoL_NightSet
	playfanfare MUS_RG_OBTAIN_KEY_ITEM
	message Seika_Lullwater_House1_Text_GotFroslass
	waitmessage
	waitfanfare
	waitbuttonpress
Seika_Lullwater_House1_StayDone::
	msgbox Seika_Lullwater_House1_Text_StayDone, MSGBOX_DEFAULT
	release
	end

Seika_Lullwater_House1_NoRoom::
	msgbox Seika_Lullwater_House1_Text_NoRoom, MSGBOX_DEFAULT
	release
	end

Seika_Lullwater_House1_Text_Lamps::
	.string "MARGO: My lamps are LITWICK, dear.\n"
	.string "Five of them, on their posts in the\l"
	.string "fen. A gentle nudge will do.\p"
	.string "The fen is black until they glow.\n"
	.string "And mind the sleepwalkers. They\l"
	.string "battle in their sleep!$"
	.string "{JPN}{JPN}マーゴ「うちの　ランプは　ヒトモシなの。　ぬまに\n"
	.string "5ひき。　やさしく　つついて　あげて。\p"
	.string "ひかるまで　ぬまは　まっくらよ。　ねむりながら\n"
	.string "たたかう　ひとたちに　きを　つけて！$"

Seika_Lullwater_House1_Text_Lit::
	.string "MARGO: I can see the glow from my\n"
	.string "window. All five! Two roads leave\l"
	.string "the fen to the north now.$"
	.string "{JPN}{JPN}マーゴ「まどから　ひかりが　みえるわ。　5つ\n"
	.string "ぜんぶ！　ぬまの　きたから　みちが　ふたつ\l"
	.string "のびてるの。$"

Seika_Lullwater_House1_Text_Climb::
	.string "MARGO: WREN painted, you know. He\n"
	.string "did the family portrait in the\l"
	.string "manor. He left himself out of it.\p"
	.string "“Somebody has to hold the brush,”\n"
	.string "he said.$"
	.string "{JPN}{JPN}マーゴ「レンは　えを　かくのが　すきでね。\n"
	.string "やしきの　かぞくの　えも　あのこが　かいたの。\l"
	.string "じぶんは　いれないで。\p"
	.string "「だれかが　ふでを　もたなきゃ」って。$"

Seika_Lullwater_House1_Text_Woke::
	.string "MARGO: He's seventy-two and he\n"
	.string "still can't draw hands.\p"
	.string "I've set out a third cup every\n"
	.string "night for sixty years. Tonight I\l"
	.string "had to buy more cups.$"
	.string "{JPN}{JPN}マーゴ「72さいに　なっても　てを　かくのが\n"
	.string "へたなのよ。\p"
	.string "60ねんかん　まいばん　ひとつ　よぶんに\n"
	.string "カップを　だしてた。　こんやは　カップが\l"
	.string "たりなくて　かいに　いったわ。$"

Seika_Lullwater_House1_Text_Stay::
	.string "MARGO: He found her, then. Good.\n"
	.string "That boy always did finish what he\l"
	.string "started.\p"
	.string "There were footprints outside this\n"
	.string "morning. Two children's, in snow.\l"
	.string "It hasn't snowed here in years.\p"
	.string "This one was standing in them. I\n"
	.string "think she's meant for you.$"
	.string "{JPN}{JPN}マーゴ「みつけたのね。　よかった。　さいごまで\n"
	.string "やりとげる　こだったもの。\p"
	.string "けさ　そとに　ゆきの　あしあとが　あったの。\n"
	.string "こども　ふたりぶん。　ここには　なんねんも\l"
	.string "ふってないのに。\p"
	.string "この　こが　そこに　たっていた。　きっと\n"
	.string "あなたにね。$"

Seika_Lullwater_House1_Text_GotFroslass::
	.string "{PLAYER} received FROSLASS!$"
	.string "{JPN}{JPN}{PLAYER}は　ユキメノコを　もらった！$"

Seika_Lullwater_House1_Text_StayDone::
	.string "MARGO: I still leave the lamps on.\n"
	.string "Not for them. So the next lost\l"
	.string "child can see.$"
	.string "{JPN}{JPN}マーゴ「ランプは　まだ　ともしてるの。　つぎの\n"
	.string "まいごが　こまらない　ようにね。$"

Seika_Lullwater_House1_Text_NoRoom::
	.string "MARGO: You've no room for her.\n"
	.string "She'll wait. She's patient.$"
	.string "{JPN}{JPN}マーゴ「もう　もてないのね。　まってるわ。　きの\n"
	.string "ながい　こよ。$"

Seika_Lullwater_House1_EventScript_Wren::
	lock
	faceplayer
	setvar VAR_0x8004, 7
	specialvar VAR_RESULT, QoL_NightTest
	goto_if_eq VAR_RESULT, TRUE, Seika_Lullwater_House1_WrenDone
	msgbox Seika_Lullwater_House1_Text_Wren, MSGBOX_DEFAULT
	givemon SPECIES_SMEARGLE, 60, ITEM_SILK_SCARF, shinyMode=SHINY_MODE_ALWAYS
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Seika_Lullwater_House1_WrenNoRoom
	setvar VAR_0x8004, 7
	special QoL_NightSet
	playfanfare MUS_RG_OBTAIN_KEY_ITEM
	message Seika_Lullwater_House1_Text_GotSmeargle
	waitmessage
	waitfanfare
	waitbuttonpress
Seika_Lullwater_House1_WrenDone::
	msgbox Seika_Lullwater_House1_Text_WrenDone, MSGBOX_DEFAULT
	release
	end

Seika_Lullwater_House1_WrenNoRoom::
	msgbox Seika_Lullwater_House1_Text_WrenNoRoom, MSGBOX_DEFAULT
	release
	end

Seika_Lullwater_House1_Text_Wren::
	.string "WREN: I keep looking at my hands.\n"
	.string "They got old without telling me.\p"
	.string "MARGO kept my paints. Sixty years!\n"
	.string "They should've dried out, but\l"
	.string "somebody's been licking them wet.\p"
	.string "This fellow. He says he's going\n"
	.string "with you. I don't argue with\l"
	.string "artists.$"
	.string "{JPN}{JPN}レン「じぶんの　てばかり　みてしまう。\n"
	.string "しらないうちに　としを　とってた。\p"
	.string "マーゴが　えのぐを　60ねんも　とっといて\n"
	.string "くれたんだ。　ふつうは　かわくのに　だれかが\l"
	.string "なめて　ぬらしてた。\p"
	.string "こいつだよ。　きみと　いくってさ。\n"
	.string "げいじゅつかには　さからえない。$"

Seika_Lullwater_House1_Text_GotSmeargle::
	.string "{PLAYER} received SMEARGLE!$"
	.string "{JPN}{JPN}{PLAYER}は　ドーブルを　もらった！$"

Seika_Lullwater_House1_Text_WrenDone::
	.string "WREN: I put myself in the portrait\n"
	.string "at the manor. In the corner,\l"
	.string "holding the brush.\p"
	.string "She'd have complained if I didn't.$"
	.string "{JPN}{JPN}レン「やしきの　えに　じぶんも　かきたした。\n"
	.string "すみっこで　ふでを　もってる。\p"
	.string "そうしないと　ライラに　おこられるからね。$"

Seika_Lullwater_House1_Text_WrenNoRoom::
	.string "WREN: You're all full up. He'll\n"
	.string "wait. I taught him how.$"
	.string "{JPN}{JPN}レン「もう　いっぱいだね。　まってるよ。\n"
	.string "まつのは　とくいなんだ。$"
