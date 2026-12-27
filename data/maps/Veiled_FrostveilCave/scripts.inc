Veiled_FrostveilCave_MapScripts::
	.byte 0

Veiled_FrostveilCave_EventScript_Fjord::
	trainerbattle_single TRAINER_VEILED_SKIER_FJORD, Veiled_FrostveilCave_Text_FjordIntro, Veiled_FrostveilCave_Text_FjordDefeat
	msgbox Veiled_FrostveilCave_Text_FjordPost, MSGBOX_AUTOCLOSE
	end

Veiled_FrostveilCave_Text_FjordIntro::
	.string "Ho there! Warm up before you slide!$"
	.string "{JPN}{JPN}おーい！　すべるまえに　からだを　あっためろ！$"

Veiled_FrostveilCave_Text_FjordDefeat::
	.string "Now I'm warm.$"
	.string "{JPN}{JPN}あったまったぜ。$"

Veiled_FrostveilCave_Text_FjordPost::
	.string "Stuck? Slide back to where you\n"
	.string "started and look again.$"
	.string "{JPN}{JPN}こまったら　もとの　ばしょに　もどって　よく\n"
	.string "みるんだ。$"

Veiled_FrostveilCave_EventScript_Neve::
	trainerbattle_single TRAINER_VEILED_SKIER_NEVE, Veiled_FrostveilCave_Text_NeveIntro, Veiled_FrostveilCave_Text_NeveDefeat
	msgbox Veiled_FrostveilCave_Text_NevePost, MSGBOX_AUTOCLOSE
	end

Veiled_FrostveilCave_Text_NeveIntro::
	.string "Someone took cables to the summit.\n"
	.string "Are you with them?$"
	.string "{JPN}{JPN}だれかが　ロープを　もって　ちょうじょうへ\n"
	.string "いった。　あなたも　なかま？$"

Veiled_FrostveilCave_Text_NeveDefeat::
	.string "No. You're far too kind.$"
	.string "{JPN}{JPN}ちがうわね。　やさしすぎるもの。$"

Veiled_FrostveilCave_Text_NevePost::
	.string "Hurry. The mountain is crying.$"
	.string "{JPN}{JPN}いそいで。　やまが　ないてる。$"

Veiled_FrostveilCave_EventScript_Item::
	finditem ITEM_ICE_STONE
	end
