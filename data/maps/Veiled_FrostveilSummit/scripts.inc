Veiled_FrostveilSummit_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Veiled_FrostveilSummit_OnTransition
	.byte 0

Veiled_FrostveilSummit_OnTransition::
	call_if_ge VAR_QOL_UMBRA, 3, Veiled_FrostveilSummit_Cleared
	end

Veiled_FrostveilSummit_Cleared::
	setflag FLAG_TEMP_1
	return

Veiled_FrostveilSummit_EventScript_Grunt::
	trainerbattle_single TRAINER_VEILED_SUMMIT_GRUNT, Veiled_FrostveilSummit_Text_GruntIntro, Veiled_FrostveilSummit_Text_GruntDefeat
	msgbox Veiled_FrostveilSummit_Text_GruntPost, MSGBOX_AUTOCLOSE
	end

Veiled_FrostveilSummit_Text_GruntIntro::
	.string "It's f-f-freezing up here! Go\n"
	.string "b-back down!$"
	.string "{JPN}{JPN}さ　さ　さむい！　か　かえれ！$"

Veiled_FrostveilSummit_Text_GruntDefeat::
	.string "C-c-cold...$"
	.string "{JPN}{JPN}さ　さむい‥$"

Veiled_FrostveilSummit_Text_GruntPost::
	.string "JET doesn't even wear gloves.$"
	.string "{JPN}{JPN}ジェットさまは　てぶくろも　してない。$"

Veiled_FrostveilSummit_EventScript_Jet::
	lock
	faceplayer
	playbgm MUS_ENCOUNTER_MAGMA, FALSE
	msgbox Veiled_FrostveilSummit_Text_JetIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_VEILED_JET_SUMMIT, Veiled_FrostveilSummit_Text_JetDefeat
	msgbox Veiled_FrostveilSummit_Text_JetAfter, MSGBOX_DEFAULT
	closemessage
	setvar VAR_QOL_UMBRA, 3
	fadescreen FADE_TO_BLACK
	setflag FLAG_TEMP_1
	removeobject LOCALID_VEILED_JET
	removeobject LOCALID_VEILED_SUMMIT_GRUNT
	fadedefaultbgm
	fadescreen FADE_FROM_BLACK
	msgbox Veiled_FrostveilSummit_Text_Seal, MSGBOX_DEFAULT
	release
	end

Veiled_FrostveilSummit_Text_JetIntro::
	.string "JET: Look at it. A dragon the whole\n"
	.string "world forgot, leaking power into\l"
	.string "the snow.\p"
	.string "Our lures run on den crystal. With\n"
	.string "this, we could call every POKéMON\l"
	.string "on the planet at once!\p"
	.string "You're standing in my light.$"
	.string "{JPN}{JPN}ジェット「みてよ。　せかいが　わすれた\n"
	.string "ドラゴン。　ちからが　ゆきに　もれてるわ。\p"
	.string "こいつが　あれば　せかいじゅうの　ポケモンを\n"
	.string "いちどに　よべるの！\p"
	.string "じゃまよ　どいて。$"

Veiled_FrostveilSummit_Text_JetDefeat::
	.string "My cables! You cut my cables!$"
	.string "{JPN}{JPN}ロープが！　きられた！$"

Veiled_FrostveilSummit_Text_JetAfter::
	.string "JET: Enjoy the view. MADAM has all\n"
	.string "she needs for opening night.$"
	.string "{JPN}{JPN}ジェット「けしきでも　たのしんで。　マダムは\n"
	.string "もう　カップの　しょにちの　じゅんびが\l"
	.string "できてるわ。$"

Veiled_FrostveilSummit_Text_Seal::
	.string "JET dropped an invitation. It bears\n"
	.string "the seal of the CHAMPIONS' CUP...\p"
	.string "“Every CHAMPION's team, in one\n"
	.string "room. Lock the doors. - MADAM ONYX”$"
	.string "{JPN}{JPN}ジェットが　しょうたいじょうを　おとした。\n"
	.string "チャンピオンズカップの　しるし‥\p"
	.string "「チャンピオンの　ポケモンが　いちどに　そろう。\n"
	.string "ドアに　かぎを。　マダム・オニキス」$"

Veiled_FrostveilSummit_EventScript_Kyurem::
	lock
	faceplayer
	goto_if_lt VAR_QOL_UMBRA, 3, Veiled_FrostveilSummit_KyuremBound
	msgbox Veiled_FrostveilSummit_Text_Kyurem, MSGBOX_DEFAULT
	playmoncry SPECIES_KYUREM, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_KYUREM, 75
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, Veiled_FrostveilSummit_KyuremCaught
	msgbox Veiled_FrostveilSummit_Text_KyuremStays, MSGBOX_DEFAULT
	release
	end

Veiled_FrostveilSummit_KyuremCaught::
	setflag FLAG_QOL_VEILED_KYUREM
	removeobject LOCALID_VEILED_KYUREM
	msgbox Veiled_FrostveilSummit_Text_KyuremGone, MSGBOX_DEFAULT
	release
	end

Veiled_FrostveilSummit_KyuremBound::
	msgbox Veiled_FrostveilSummit_Text_KyuremBound, MSGBOX_DEFAULT
	release
	end

Veiled_FrostveilSummit_Text_KyuremBound::
	.string "A great ice dragon strains against\n"
	.string "steel cables.$"
	.string "{JPN}{JPN}こおりの　ドラゴンが　はがねの　ロープに\n"
	.string "しばられている。$"

Veiled_FrostveilSummit_Text_Kyurem::
	.string "The dragon lifts its head. Its eyes\n"
	.string "are like two empty rooms.\p"
	.string "It wants to see how warm you burn!$"
	.string "{JPN}{JPN}ドラゴンが　あたまを　あげた。　からっぽの\n"
	.string "へやの　ような　めだ。\p"
	.string "あなたの　ねつを　ためしたい　ようだ！$"

Veiled_FrostveilSummit_Text_KyuremStays::
	.string "It lay back down in the snow. It\n"
	.string "will be here.$"
	.string "{JPN}{JPN}また　ゆきの　うえに　ふせた。　まだ　ここに\n"
	.string "いる。$"

Veiled_FrostveilSummit_Text_KyuremGone::
	.string "The wind dropped. For the first\n"
	.string "time in ages, the peak is quiet.$"
	.string "{JPN}{JPN}かぜが　やんだ。　やまに　しずけさが　もどった。$"

Veiled_FrostveilSummit_EventScript_Item::
	finditem ITEM_ICICLE_PLATE
	end
