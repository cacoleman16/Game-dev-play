Night_Gloamfen_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Night_Gloamfen_OnTransition
	.byte 0

Night_Gloamfen_OnTransition::
	special QoL_NightFenDark
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, FLAG_TEMP_1
	special QoL_NightStage
	setvar VAR_0x8004, 8
	setvar VAR_0x8005, FLAG_TEMP_2
	special QoL_NightHide
	setvar VAR_0x8004, 9
	setvar VAR_0x8005, FLAG_TEMP_3
	special QoL_NightHide
	setflag FLAG_TEMP_4
	setflag FLAG_TEMP_5
	call_if_ge VAR_QOL_NIGHT, 6, Night_Gloamfen_Rest
	end

Night_Gloamfen_Rest::
	setvar VAR_0x8004, 6
	specialvar VAR_RESULT, QoL_NightTest
	goto_if_eq VAR_RESULT, TRUE, Night_Gloamfen_RestStay
	goto_if_unset FLAG_QOL_NIGHT_CRESSELIA, Common_EventScript_NopReturn
	goto_if_set FLAG_QOL_NIGHT_DARKRAI, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_4
	return

Night_Gloamfen_RestStay::
	goto_if_unset FLAG_QOL_NIGHT_DARKRAI, Common_EventScript_NopReturn
	goto_if_set FLAG_QOL_NIGHT_CRESSELIA, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_5
	return

Night_Gloamfen_EventScript_Sign::
	msgbox Night_Gloamfen_Text_Sign, MSGBOX_SIGN
	end

Night_Gloamfen_Text_Sign::
	.string "GLOAMFEN Five lamps, five friends.\n"
	.string "Be kind to them. - MARGO$"
	.string "{JPN}{JPN}うすやみのぬま\n"
	.string "5つの　ランプは　5ひきの　ともだち。\l"
	.string "やさしくね。　マーゴ$"

Night_Gloamfen_EventScript_Lamp0::
	lock
	setvar VAR_0x8004, 0
	specialvar VAR_RESULT, QoL_NightTest
	goto_if_eq VAR_RESULT, TRUE, Night_Gloamfen_LampLit
	setvar VAR_TEMP_5, 0
	goto Night_Gloamfen_LightLamp

Night_Gloamfen_EventScript_Lamp1::
	lock
	setvar VAR_0x8004, 1
	specialvar VAR_RESULT, QoL_NightTest
	goto_if_eq VAR_RESULT, TRUE, Night_Gloamfen_LampLit
	setvar VAR_TEMP_5, 1
	goto Night_Gloamfen_LightLamp

Night_Gloamfen_EventScript_Lamp2::
	lock
	setvar VAR_0x8004, 2
	specialvar VAR_RESULT, QoL_NightTest
	goto_if_eq VAR_RESULT, TRUE, Night_Gloamfen_LampLit
	setvar VAR_TEMP_5, 2
	goto Night_Gloamfen_LightLamp

Night_Gloamfen_EventScript_Lamp3::
	lock
	setvar VAR_0x8004, 3
	specialvar VAR_RESULT, QoL_NightTest
	goto_if_eq VAR_RESULT, TRUE, Night_Gloamfen_LampLit
	setvar VAR_TEMP_5, 3
	goto Night_Gloamfen_LightLamp

Night_Gloamfen_EventScript_Lamp4::
	lock
	setvar VAR_0x8004, 4
	specialvar VAR_RESULT, QoL_NightTest
	goto_if_eq VAR_RESULT, TRUE, Night_Gloamfen_LampLit
	setvar VAR_TEMP_5, 4
	goto Night_Gloamfen_LightLamp

Night_Gloamfen_LampLit::
	faceplayer
	playmoncry SPECIES_LITWICK, CRY_MODE_NORMAL
	msgbox Night_Gloamfen_Text_LampLit, MSGBOX_DEFAULT
	release
	end

Night_Gloamfen_LightLamp::
	msgbox Night_Gloamfen_Text_Lamp, MSGBOX_DEFAULT
	faceplayer
	playmoncry SPECIES_LITWICK, CRY_MODE_NORMAL
	waitmoncry
	closemessage
	copyvar VAR_0x8004, VAR_TEMP_5
	special QoL_NightSet
	playse SE_M_FLAME_WHEEL
	special QoL_NightFenBrighten
	waitstate
	specialvar VAR_RESULT, QoL_NightLampsLeft
	goto_if_eq VAR_RESULT, 0, Night_Gloamfen_AllLit
	buffernumberstring STR_VAR_1, VAR_RESULT
	msgbox Night_Gloamfen_Text_LampsLeft, MSGBOX_DEFAULT
	release
	end

Night_Gloamfen_AllLit::
	call_if_lt VAR_QOL_NIGHT, 2, Night_Gloamfen_SetLit
	playfanfare MUS_RG_OBTAIN_KEY_ITEM
	waitfanfare
	msgbox Night_Gloamfen_Text_AllLit, MSGBOX_DEFAULT
	release
	end

Night_Gloamfen_SetLit::
	setvar VAR_QOL_NIGHT, 2
	return

Night_Gloamfen_Text_Lamp::
	.string "A LITWICK slumps on its post, its\n"
	.string "flame gone out.\p"
	.string "You nudge it gently...$"
	.string "{JPN}{JPN}ひの　きえた　ヒトモシが　くいの　うえで\n"
	.string "ねむっている。\p"
	.string "そっと　つついてみた‥$"

Night_Gloamfen_Text_LampLit::
	.string "The LITWICK bobs happily.$"
	.string "{JPN}{JPN}ヒトモシは　うれしそうに　ゆれている。$"

Night_Gloamfen_Text_LampsLeft::
	.string "The flame popped back up! The fen\n"
	.string "is a little brighter.\p"
	.string "Lamps still asleep: {STR_VAR_1}$"
	.string "{JPN}{JPN}ほのおが　もどった！　ぬまが　すこし　あかるく\n"
	.string "なった。\p"
	.string "ねむっている　ランプ:　{STR_VAR_1}$"

Night_Gloamfen_Text_AllLit::
	.string "All five LITWICK blaze up together!\n"
	.string "The whole fen glows blue.\p"
	.string "To the north, two figures wave from\n"
	.string "two cave mouths.$"
	.string "{JPN}{JPN}5ひきの　ヒトモシが　いっせいに　もえあがった！\n"
	.string "ぬまが　あおく　かがやく。\p"
	.string "きたの　ふたつの　ほらあなの　まえで　だれかが\n"
	.string "てを　ふっている。$"

Night_Gloamfen_EventScript_Slate::
	lock
	faceplayer
	goto_if_lt VAR_QOL_NIGHT, 2, Night_Gloamfen_SlateDark
	msgbox Night_Gloamfen_Text_SlateAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Night_Gloamfen_SlateNo
	setvar VAR_QOL_NIGHT, 3
	msgbox Night_Gloamfen_Text_SlateYes, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	setflag FLAG_TEMP_1
	removeobject LOCALID_NIGHT_FEN_SLATE
	removeobject LOCALID_NIGHT_FEN_JET
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

Night_Gloamfen_SlateDark::
	msgbox Night_Gloamfen_Text_SlateDark, MSGBOX_DEFAULT
	release
	end

Night_Gloamfen_SlateNo::
	msgbox Night_Gloamfen_Text_SlateNo, MSGBOX_DEFAULT
	release
	end

Night_Gloamfen_EventScript_Jet::
	lock
	faceplayer
	goto_if_lt VAR_QOL_NIGHT, 2, Night_Gloamfen_JetDark
	msgbox Night_Gloamfen_Text_JetAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Night_Gloamfen_JetNo
	setvar VAR_QOL_NIGHT, 3
	setvar VAR_0x8004, 5
	special QoL_NightSet
	msgbox Night_Gloamfen_Text_JetYes, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	setflag FLAG_TEMP_1
	removeobject LOCALID_NIGHT_FEN_SLATE
	removeobject LOCALID_NIGHT_FEN_JET
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

Night_Gloamfen_JetDark::
	msgbox Night_Gloamfen_Text_JetDark, MSGBOX_DEFAULT
	release
	end

Night_Gloamfen_JetNo::
	msgbox Night_Gloamfen_Text_JetNo, MSGBOX_DEFAULT
	release
	end

Night_Gloamfen_Text_SlateDark::
	.string "SLATE: I took another boat.\n"
	.string "Couldn't sit still.\p"
	.string "No farther without light. Even I\n"
	.string "have limits.$"
	.string "{JPN}{JPN}スレート「べつの　ふねで　きた。　じっと　して\n"
	.string "いられなくてな。\p"
	.string "あかりが　なきゃ　すすめない。　おれにも\n"
	.string "げんかいは　ある。$"

Night_Gloamfen_Text_JetDark::
	.string "JET: I can't see my own boots. Get\n"
	.string "those lamps lit, will you?$"
	.string "{JPN}{JPN}ジェット「じぶんの　くつも　みえないわ。\n"
	.string "ランプを　おねがい！$"

Night_Gloamfen_Text_SlateAsk::
	.string "SLATE: This is the HUSHED GROTTO.\n"
	.string "It runs under the ridge to the\l"
	.string "SPIRE. It's quiet in there. Too\l"
	.string "quiet for me.\p"
	.string "JET's taking the high road. One of\n"
	.string "us should go with you.\p"
	.string "Walk with me?$"
	.string "{JPN}{JPN}スレート「しずまりのほらあな。　おねの　したを\n"
	.string "とうまで　つづいてる。　しずかすぎて\l"
	.string "すきじゃない。\p"
	.string "ジェットは　うえの　みちを　いく。　どっちかが\n"
	.string "おまえに　つく。\p"
	.string "おれと　いくか？$"

Night_Gloamfen_Text_JetAsk::
	.string "JET: The WAKING RIDGE! All wind and\n"
	.string "sky. If you stop walking, you fall\l"
	.string "asleep. So don't stop.\p"
	.string "SLATE's going underground,\n"
	.string "naturally.\p"
	.string "Come with me?$"
	.string "{JPN}{JPN}ジェット「めざめのおね！　かぜと　そらしか\n"
	.string "ないわ。　とまったら　ねむっちゃう。　だから\l"
	.string "とまらない。\p"
	.string "スレートは　もちろん　ちかへ　いくって。\p"
	.string "わたしと　くる？$"

Night_Gloamfen_Text_SlateYes::
	.string "SLATE: Good. Stay close. If I start\n"
	.string "counting, hit me.$"
	.string "{JPN}{JPN}スレート「よし。　はなれるな。　おれが\n"
	.string "かぞえだしたら　なぐれ。$"

Night_Gloamfen_Text_JetYes::
	.string "JET: Ha! I knew you had taste. Race\n"
	.string "you to the top!$"
	.string "{JPN}{JPN}ジェット「さすが　わかってる！　てっぺんまで\n"
	.string "きょうそうよ！$"

Night_Gloamfen_Text_SlateNo::
	.string "SLATE: Talk to JET, then. I won't\n"
	.string "be offended. I'll be relieved.$"
	.string "{JPN}{JPN}スレート「なら　ジェットに　きけ。　おこりは\n"
	.string "しない。　ほっとするだけだ。$"

Night_Gloamfen_Text_JetNo::
	.string "JET: Underground? With HIM? Suit\n"
	.string "yourself.$"
	.string "{JPN}{JPN}ジェット「ちかに　いくの？　あいつと？\n"
	.string "おすきに。$"

Night_Gloamfen_EventScript_Hob::
	trainerbattle_single TRAINER_NIGHT_FEN_HOB, Night_Gloamfen_Text_HobIntro, Night_Gloamfen_Text_HobDefeat
	msgbox Night_Gloamfen_Text_HobPost, MSGBOX_AUTOCLOSE
	end

Night_Gloamfen_Text_HobIntro::
	.string "...fifty-eight... fifty-nine...$"
	.string "{JPN}{JPN}‥58‥　59‥$"

Night_Gloamfen_Text_HobDefeat::
	.string "...sixty... huh? Where's my bed?$"
	.string "{JPN}{JPN}‥60‥　ん？　おれの　ベッドは？$"

Night_Gloamfen_Text_HobPost::
	.string "I was looking for someone. Someone\n"
	.string "small. I don't even have a sister!$"
	.string "{JPN}{JPN}だれかを　さがしてた。　ちいさい　こを。\n"
	.string "いもうとなんて　いないのに！$"

Night_Gloamfen_EventScript_Dell::
	trainerbattle_single TRAINER_NIGHT_FEN_DELL, Night_Gloamfen_Text_DellIntro, Night_Gloamfen_Text_DellDefeat
	msgbox Night_Gloamfen_Text_DellPost, MSGBOX_AUTOCLOSE
	end

Night_Gloamfen_Text_DellIntro::
	.string "...sixty-three... found you...$"
	.string "{JPN}{JPN}‥63‥　みつけた‥$"

Night_Gloamfen_Text_DellDefeat::
	.string "...oh. You're not her.$"
	.string "{JPN}{JPN}‥あ。　あのこじゃ　ない。$"

Night_Gloamfen_Text_DellPost::
	.string "In the dream it was snowing, and I\n"
	.string "wasn't allowed to open my eyes.$"
	.string "{JPN}{JPN}ゆめの　なかで　ゆきが　ふってた。　めを\n"
	.string "あけちゃ　いけなかったの。$"

Night_Gloamfen_EventScript_Nod::
	trainerbattle_single TRAINER_NIGHT_FEN_NOD, Night_Gloamfen_Text_NodIntro, Night_Gloamfen_Text_NodDefeat
	msgbox Night_Gloamfen_Text_NodPost, MSGBOX_AUTOCLOSE
	end

Night_Gloamfen_Text_NodIntro::
	.string "...seventy... zzz... seventy-one...$"
	.string "{JPN}{JPN}‥70‥　グー‥　71‥$"

Night_Gloamfen_Text_NodDefeat::
	.string "...a bite! Oh. I'm awake.$"
	.string "{JPN}{JPN}‥つれた！　あ　おきちゃった。$"

Night_Gloamfen_Text_NodPost::
	.string "The count's getting faster. What\n"
	.string "happens at a hundred?$"
	.string "{JPN}{JPN}かぞえるのが　はやく　なってる。　100に\n"
	.string "なったら　どうなるんだ？$"

Night_Gloamfen_EventScript_Item8::
	finditem ITEM_RED_CARD
	goto_if_unset FLAG_TEMP_2, Night_Gloamfen_EventScript_Item8Left
	setvar VAR_0x8004, 8
	special QoL_NightSet
	end

Night_Gloamfen_EventScript_Item8Left::
	end

Night_Gloamfen_EventScript_Item9::
	finditem ITEM_DUSK_STONE
	goto_if_unset FLAG_TEMP_3, Night_Gloamfen_EventScript_Item9Left
	setvar VAR_0x8004, 9
	special QoL_NightSet
	end

Night_Gloamfen_EventScript_Item9Left::
	end

Night_Gloamfen_EventScript_Darkrai::
	lock
	faceplayer
	msgbox Night_Gloamfen_Text_Darkrai, MSGBOX_DEFAULT
	playmoncry SPECIES_DARKRAI, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_DARKRAI, 75
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, Night_Gloamfen_DarkraiCaught
	msgbox Night_Gloamfen_Text_DarkraiStays, MSGBOX_DEFAULT
	release
	end

Night_Gloamfen_DarkraiCaught::
	setflag FLAG_QOL_NIGHT_DARKRAI
	setflag FLAG_TEMP_4
	removeobject LOCALID_NIGHT_FEN_DARKRAI
	msgbox Night_Gloamfen_Text_DarkraiGone, MSGBOX_DEFAULT
	release
	end

Night_Gloamfen_Text_Darkrai::
	.string "A shadow stands in the ring of\n"
	.string "stones, looking up at the SPIRE.\p"
	.string "It has nobody left to guard. It\n"
	.string "turns to you and waits.$"
	.string "{JPN}{JPN}いしの　わの　なかに　かげが　たって　とうを\n"
	.string "みあげている。\p"
	.string "もう　まもる　ものは　いない。　こちらを　むいて\n"
	.string "まっている。$"

Night_Gloamfen_Text_DarkraiStays::
	.string "It sank back into its own shadow.$"
	.string "{JPN}{JPN}かげの　なかへ　もどっていった。$"

Night_Gloamfen_Text_DarkraiGone::
	.string "The ring of stones feels like an\n"
	.string "ordinary place now.$"
	.string "{JPN}{JPN}いしの　わは　ただの　ばしょに　もどった。$"

Night_Gloamfen_EventScript_Cresselia::
	lock
	faceplayer
	msgbox Night_Gloamfen_Text_Cresselia, MSGBOX_DEFAULT
	playmoncry SPECIES_CRESSELIA, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_CRESSELIA, 75
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, Night_Gloamfen_CresseliaCaught
	msgbox Night_Gloamfen_Text_CresseliaStays, MSGBOX_DEFAULT
	release
	end

Night_Gloamfen_CresseliaCaught::
	setflag FLAG_QOL_NIGHT_CRESSELIA
	setflag FLAG_TEMP_5
	removeobject LOCALID_NIGHT_FEN_CRESSELIA
	msgbox Night_Gloamfen_Text_CresseliaGone, MSGBOX_DEFAULT
	release
	end

Night_Gloamfen_Text_Cresselia::
	.string "Moonlight has pooled in the ring of\n"
	.string "stones. Something is resting in it.\p"
	.string "It lifts its head and looks you\n"
	.string "over.$"
	.string "{JPN}{JPN}つきの　ひかりが　いしの　わに　たまっている。\n"
	.string "なにかが　やすんでいる。\p"
	.string "あたまを　あげて　こちらを　みた。$"

Night_Gloamfen_Text_CresseliaStays::
	.string "It drifted up, circled once, and\n"
	.string "settled back into the light.$"
	.string "{JPN}{JPN}ふわりと　うかび　ひとまわりして　ひかりの\n"
	.string "なかへ　もどった。$"

Night_Gloamfen_Text_CresseliaGone::
	.string "The moonlight stays. It's only\n"
	.string "light.$"
	.string "{JPN}{JPN}ひかりだけが　のこった。$"
