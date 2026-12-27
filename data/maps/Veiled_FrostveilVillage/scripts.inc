Veiled_FrostveilVillage_MapScripts::
	.byte 0

Veiled_FrostveilVillage_EventScript_SignCave::
	msgbox Veiled_FrostveilVillage_Text_SignCave, MSGBOX_SIGN
	end

Veiled_FrostveilVillage_Text_SignCave::
	.string "FROSTVEIL CAVE\n"
	.string "On ice you slide until something\l"
	.string "stops you.$"
	.string "{JPN}{JPN}こおりベールの　どうくつ\n"
	.string "こおりの　うえでは　なにかに　ぶつかるまで\l"
	.string "すべります。$"

Veiled_FrostveilVillage_EventScript_SignVillage::
	msgbox Veiled_FrostveilVillage_Text_SignVillage, MSGBOX_SIGN
	end

Veiled_FrostveilVillage_Text_SignVillage::
	.string "FROSTVEIL VILLAGE\n"
	.string "Hot springs and cold noses$"
	.string "{JPN}{JPN}こおりベールむら\n"
	.string "あったかい　おんせん　つめたい　はな$"

Veiled_FrostveilVillage_EventScript_Keeper::
	lock
	faceplayer
	msgbox Veiled_FrostveilVillage_Text_Spa, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	goto_if_set FLAG_QOL_VEILED_SPA, Veiled_FrostveilVillage_SpaDone
	msgbox Veiled_FrostveilVillage_Text_SpaGift, MSGBOX_DEFAULT
	giveitem ITEM_NEVER_MELT_ICE
	setflag FLAG_QOL_VEILED_SPA
Veiled_FrostveilVillage_SpaDone::
	msgbox Veiled_FrostveilVillage_Text_SpaDone, MSGBOX_DEFAULT
	release
	end

Veiled_FrostveilVillage_Text_Spa::
	.string "Come, dip your feet! These springs\n"
	.string "cure anything.$"
	.string "{JPN}{JPN}さあ　あしを　つけて！　この　おんせんは\n"
	.string "なんにでも　きくのよ。$"

Veiled_FrostveilVillage_Text_SpaGift::
	.string "You're the first guest in weeks.\n"
	.string "The mountain has been screaming.\l"
	.string "Take this for luck.$"
	.string "{JPN}{JPN}なんしゅうかんぶりの　おきゃくさんよ。　やまが\n"
	.string "ずっと　さけんでいるの。　おまもりに　どうぞ。$"

Veiled_FrostveilVillage_Text_SpaDone::
	.string "Warm all the way through? Good.$"
	.string "{JPN}{JPN}しんまで　あったまった？　よかった。$"

Veiled_FrostveilVillage_EventScript_Hiker::
	msgbox Veiled_FrostveilVillage_Text_Hiker, MSGBOX_NPC
	end

Veiled_FrostveilVillage_Text_Hiker::
	.string "A woman in violet went up with\n"
	.string "steel cables. For what, I wonder?$"
	.string "{JPN}{JPN}むらさきの　ふくの　おんなが　はがねの　ロープを\n"
	.string "もって　のぼっていった。　なにに　つかうんだ？$"

Veiled_FrostveilVillage_EventScript_Boy::
	msgbox Veiled_FrostveilVillage_Text_Boy, MSGBOX_NPC
	end

Veiled_FrostveilVillage_Text_Boy::
	.string "I made a snow SPHEAL! It rolled\n"
	.string "away.$"
	.string "{JPN}{JPN}ゆきで　タマザラシを　つくったら　ころがって\n"
	.string "いっちゃった。$"
