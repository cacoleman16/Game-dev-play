Tidal_EeveeGarden_MapScripts::
	.byte 0

Tidal_EeveeGarden_EventScript_Sign::
	msgbox Tidal_EeveeGarden_Text_Sign, MSGBOX_SIGN
	end

Tidal_EeveeGarden_Text_Sign::
	.string "EEVEE GARDEN\n"
	.string "Eight friends, eight evolutions.$"
	.string "{JPN}{JPN}イーブイのにわ\n"
	.string "8ひきの　なかま　8つの　しんか$"

Tidal_EeveeGarden_EventScript_MonVaporeon::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_VAPOREON, CRY_MODE_NORMAL
	msgbox Tidal_EeveeGarden_Text_MonVaporeon, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Tidal_EeveeGarden_EventScript_Marina::
	trainerbattle_single TRAINER_TIDAL_GARDEN_VAPOREON, Tidal_EeveeGarden_Text_MarinaIntro, Tidal_EeveeGarden_Text_Defeat
	msgbox Tidal_EeveeGarden_Text_Post, MSGBOX_AUTOCLOSE
	end

Tidal_EeveeGarden_Text_MonVaporeon::
	.string "VAPOREON: Vee!$"
	.string "{JPN}{JPN}ブイ！$"

Tidal_EeveeGarden_Text_MarinaIntro::
	.string "VAPOREON melts into the pond.\n"
	.string "Can you find her?$"
	.string "{JPN}{JPN}シャワーズは　いけに　とけちゃうの。\n"
	.string "みつけられる？$"

Tidal_EeveeGarden_EventScript_MonJolteon::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_JOLTEON, CRY_MODE_NORMAL
	msgbox Tidal_EeveeGarden_Text_MonJolteon, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Tidal_EeveeGarden_EventScript_Volker::
	trainerbattle_single TRAINER_TIDAL_GARDEN_JOLTEON, Tidal_EeveeGarden_Text_VolkerIntro, Tidal_EeveeGarden_Text_Defeat
	msgbox Tidal_EeveeGarden_Text_Post, MSGBOX_AUTOCLOSE
	end

Tidal_EeveeGarden_Text_MonJolteon::
	.string "JOLTEON: Vee!$"
	.string "{JPN}{JPN}ブイ！$"

Tidal_EeveeGarden_Text_VolkerIntro::
	.string "JOLTEON's fur is all static.\n"
	.string "Mine too!$"
	.string "{JPN}{JPN}サンダースの　けは　ビリビリ。　おれの　かみも！$"

Tidal_EeveeGarden_EventScript_MonFlareon::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_FLAREON, CRY_MODE_NORMAL
	msgbox Tidal_EeveeGarden_Text_MonFlareon, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Tidal_EeveeGarden_EventScript_Emberly::
	trainerbattle_single TRAINER_TIDAL_GARDEN_FLAREON, Tidal_EeveeGarden_Text_EmberlyIntro, Tidal_EeveeGarden_Text_Defeat
	msgbox Tidal_EeveeGarden_Text_Post, MSGBOX_AUTOCLOSE
	end

Tidal_EeveeGarden_Text_MonFlareon::
	.string "FLAREON: Vee!$"
	.string "{JPN}{JPN}ブイ！$"

Tidal_EeveeGarden_Text_EmberlyIntro::
	.string "FLAREON is the warmest pillow in\n"
	.string "the world!$"
	.string "{JPN}{JPN}ブースターは　せかいいち　あったかい　まくらよ！$"

Tidal_EeveeGarden_EventScript_MonEspeon::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ESPEON, CRY_MODE_NORMAL
	msgbox Tidal_EeveeGarden_Text_MonEspeon, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Tidal_EeveeGarden_EventScript_Dawna::
	trainerbattle_single TRAINER_TIDAL_GARDEN_ESPEON, Tidal_EeveeGarden_Text_DawnaIntro, Tidal_EeveeGarden_Text_Defeat
	msgbox Tidal_EeveeGarden_Text_Post, MSGBOX_AUTOCLOSE
	end

Tidal_EeveeGarden_Text_MonEspeon::
	.string "ESPEON: Vee!$"
	.string "{JPN}{JPN}ブイ！$"

Tidal_EeveeGarden_Text_DawnaIntro::
	.string "ESPEON saw you coming at sunrise.$"
	.string "{JPN}{JPN}エーフィは　あなたが　くるのを　ひので　から\n"
	.string "しってたわ。$"

Tidal_EeveeGarden_EventScript_MonUmbreon::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_UMBREON, CRY_MODE_NORMAL
	msgbox Tidal_EeveeGarden_Text_MonUmbreon, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Tidal_EeveeGarden_EventScript_Noctis::
	trainerbattle_single TRAINER_TIDAL_GARDEN_UMBREON, Tidal_EeveeGarden_Text_NoctisIntro, Tidal_EeveeGarden_Text_Defeat
	msgbox Tidal_EeveeGarden_Text_Post, MSGBOX_AUTOCLOSE
	end

Tidal_EeveeGarden_Text_MonUmbreon::
	.string "UMBREON: Vee!$"
	.string "{JPN}{JPN}ブイ！$"

Tidal_EeveeGarden_Text_NoctisIntro::
	.string "UMBREON's rings glow when it's\n"
	.string "time to fight. See?$"
	.string "{JPN}{JPN}ブラッキーの　わが　ひかる。　たたかいの\n"
	.string "ときだ。$"

Tidal_EeveeGarden_EventScript_MonLeafeon::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_LEAFEON, CRY_MODE_NORMAL
	msgbox Tidal_EeveeGarden_Text_MonLeafeon, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Tidal_EeveeGarden_EventScript_Fern::
	trainerbattle_single TRAINER_TIDAL_GARDEN_LEAFEON, Tidal_EeveeGarden_Text_FernIntro, Tidal_EeveeGarden_Text_Defeat
	msgbox Tidal_EeveeGarden_Text_Post, MSGBOX_AUTOCLOSE
	end

Tidal_EeveeGarden_Text_MonLeafeon::
	.string "LEAFEON: Vee!$"
	.string "{JPN}{JPN}ブイ！$"

Tidal_EeveeGarden_Text_FernIntro::
	.string "LEAFEON keeps this garden green.\n"
	.string "Shh, it's napping in the sun.$"
	.string "{JPN}{JPN}リーフィアが　この　にわを　みどりに　してるの。\n"
	.string "しーっ　ひるね　ちゅう。$"

Tidal_EeveeGarden_EventScript_MonGlaceon::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_GLACEON, CRY_MODE_NORMAL
	msgbox Tidal_EeveeGarden_Text_MonGlaceon, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Tidal_EeveeGarden_EventScript_Snowden::
	trainerbattle_single TRAINER_TIDAL_GARDEN_GLACEON, Tidal_EeveeGarden_Text_SnowdenIntro, Tidal_EeveeGarden_Text_Defeat
	msgbox Tidal_EeveeGarden_Text_Post, MSGBOX_AUTOCLOSE
	end

Tidal_EeveeGarden_Text_MonGlaceon::
	.string "GLACEON: Vee!$"
	.string "{JPN}{JPN}ブイ！$"

Tidal_EeveeGarden_Text_SnowdenIntro::
	.string "Training with GLACEON keeps me\n"
	.string "cool. Literally.$"
	.string "{JPN}{JPN}グレイシアとの　しゅぎょうは　クールだ。\n"
	.string "ほんとうに　さむい。$"

Tidal_EeveeGarden_EventScript_MonSylveon::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SYLVEON, CRY_MODE_NORMAL
	msgbox Tidal_EeveeGarden_Text_MonSylveon, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Tidal_EeveeGarden_EventScript_Ribbona::
	trainerbattle_single TRAINER_TIDAL_GARDEN_SYLVEON, Tidal_EeveeGarden_Text_RibbonaIntro, Tidal_EeveeGarden_Text_Defeat
	msgbox Tidal_EeveeGarden_Text_Post, MSGBOX_AUTOCLOSE
	end

Tidal_EeveeGarden_Text_MonSylveon::
	.string "SYLVEON: Vee!$"
	.string "{JPN}{JPN}ブイ！$"

Tidal_EeveeGarden_Text_RibbonaIntro::
	.string "SYLVEON tied a ribbon on my heart.\n"
	.string "Let's dance!$"
	.string "{JPN}{JPN}ニンフィアが　わたしの　ハートに　リボンを\n"
	.string "むすんだの。　おどりましょ！$"

Tidal_EeveeGarden_Text_Defeat::
	.string "What a pair you make!$"
	.string "{JPN}{JPN}いい　コンビだね！$"

Tidal_EeveeGarden_Text_Post::
	.string "Beat all eight of us, then see the\n"
	.string "GARDENER in the middle!$"
	.string "{JPN}{JPN}8にん　ぜんいんに　かったら　まんなかの\n"
	.string "にわしさんに　あってね！$"

QoL_Tidal_Garden_EventScript_Gardener::
	lock
	faceplayer
	goto_if_set FLAG_QOL_TIDAL_GARDEN_PRIZE, QoL_Tidal_Garden_Done
	goto_if_not_defeated TRAINER_TIDAL_GARDEN_VAPOREON, QoL_Tidal_Garden_NotYet
	goto_if_not_defeated TRAINER_TIDAL_GARDEN_JOLTEON, QoL_Tidal_Garden_NotYet
	goto_if_not_defeated TRAINER_TIDAL_GARDEN_FLAREON, QoL_Tidal_Garden_NotYet
	goto_if_not_defeated TRAINER_TIDAL_GARDEN_ESPEON, QoL_Tidal_Garden_NotYet
	goto_if_not_defeated TRAINER_TIDAL_GARDEN_UMBREON, QoL_Tidal_Garden_NotYet
	goto_if_not_defeated TRAINER_TIDAL_GARDEN_LEAFEON, QoL_Tidal_Garden_NotYet
	goto_if_not_defeated TRAINER_TIDAL_GARDEN_GLACEON, QoL_Tidal_Garden_NotYet
	goto_if_not_defeated TRAINER_TIDAL_GARDEN_SYLVEON, QoL_Tidal_Garden_NotYet
	msgbox QoL_Tidal_Garden_Text_Prize, MSGBOX_DEFAULT
	givemon SPECIES_EEVEE, 20, shinyMode=SHINY_MODE_ALWAYS
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, QoL_Tidal_Garden_NoRoom
	setflag FLAG_QOL_TIDAL_GARDEN_PRIZE
	playfanfare MUS_RG_OBTAIN_KEY_ITEM
	message QoL_Tidal_Garden_Text_Got
	waitmessage
	waitfanfare
QoL_Tidal_Garden_Done::
	msgbox QoL_Tidal_Garden_Text_Done, MSGBOX_DEFAULT
	release
	end

QoL_Tidal_Garden_NoRoom::
	msgbox QoL_Tidal_Garden_Text_NoRoom, MSGBOX_DEFAULT
	release
	end

QoL_Tidal_Garden_NotYet::
	msgbox QoL_Tidal_Garden_Text_NotYet, MSGBOX_DEFAULT
	release
	end

QoL_Tidal_Garden_Text_NotYet::
	.string "Welcome to my garden! Eight\n"
	.string "TRAINERS care for it with me.\p"
	.string "Win against all eight, and I have\n"
	.string "a very special friend for you.$"
	.string "{JPN}{JPN}わしの　にわへ　ようこそ！　8にんの\n"
	.string "トレーナーが　てつだって　くれておる。\p"
	.string "ぜんいんに　かったら　とくべつな　なかまを\n"
	.string "あげよう。$"

QoL_Tidal_Garden_Text_Prize::
	.string "All eight! Marvelous!\p"
	.string "This little one was born under a\n"
	.string "lucky star. Please, take it.$"
	.string "{JPN}{JPN}8にん　ぜんいんか！　みごとじゃ！\p"
	.string "この　こは　うんの　いい　ほしの　したで\n"
	.string "うまれた。　つれていって　おくれ。$"

QoL_Tidal_Garden_Text_Got::
	.string "{PLAYER} received a shiny EEVEE!$"
	.string "{JPN}{JPN}{PLAYER}は　いろちがいの　イーブイを\n"
	.string "もらった！$"

QoL_Tidal_Garden_Text_NoRoom::
	.string "You have no room for it! Come back\n"
	.string "when you do.$"
	.string "{JPN}{JPN}もう　もてないようじゃ。　あけてから　おいで。$"

QoL_Tidal_Garden_Text_Done::
	.string "Which way will it grow? Eight\n"
	.string "roads, and all of them lovely.$"
	.string "{JPN}{JPN}どんな　すがたに　なるかのう。　8つの　みち\n"
	.string "どれも　すてきじゃ。$"
