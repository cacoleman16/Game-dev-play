@ [QoL] Rift Dens and outbreaks (src/qol_veiled.c, docs/VEILED_ISLES.md).
@ The dens' objects are added to eight maps by dev_scripts/seika/veiled.py.

QoL_EventScript_SwarmNews::
	special QoL_OutbreakNews
	goto_if_eq VAR_RESULT, TRUE, QoL_EventScript_SwarmHere
	bufferstring STR_VAR_3, QoL_Text_SwarmKanto
	call_if_eq VAR_0x8004, 1, QoL_EventScript_SwarmHoenn
	call_if_eq VAR_0x8004, 2, QoL_EventScript_SwarmSeika
	msgbox QoL_Text_SwarmNews, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

QoL_EventScript_SwarmHoenn::
	bufferstring STR_VAR_3, QoL_Text_SwarmHoenn
	return

QoL_EventScript_SwarmSeika::
	bufferstring STR_VAR_3, QoL_Text_SwarmSeika
	return

QoL_EventScript_SwarmHere::
	msgbox QoL_Text_SwarmHere, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

@ The Swarm Ranger in Pokémon Centers.
QoL_EventScript_SwarmRanger::
	lockall
	faceplayer
	msgbox QoL_Text_SwarmRanger, MSGBOX_DEFAULT
	goto QoL_EventScript_SwarmNews

QoL_EventScript_RiftDen0::
	setvar VAR_TEMP_E, 0
	goto QoL_EventScript_RiftDen

QoL_EventScript_RiftDen1::
	setvar VAR_TEMP_E, 1
	goto QoL_EventScript_RiftDen

QoL_EventScript_RiftDen2::
	setvar VAR_TEMP_E, 2
	goto QoL_EventScript_RiftDen

QoL_EventScript_RiftDen3::
	setvar VAR_TEMP_E, 3
	goto QoL_EventScript_RiftDen

QoL_EventScript_RiftDen4::
	setvar VAR_TEMP_E, 4
	goto QoL_EventScript_RiftDen

QoL_EventScript_RiftDen5::
	setvar VAR_TEMP_E, 5
	goto QoL_EventScript_RiftDen

QoL_EventScript_RiftDen6::
	setvar VAR_TEMP_E, 6
	goto QoL_EventScript_RiftDen

QoL_EventScript_RiftDen7::
	setvar VAR_TEMP_E, 7
	goto QoL_EventScript_RiftDen

QoL_EventScript_RiftDen::
	lock
	copyvar VAR_0x8004, VAR_TEMP_E
	special QoL_DenLook
	goto_if_eq VAR_RESULT, FALSE, QoL_EventScript_RiftDenDark
	copyvar VAR_TEMP_D, VAR_0x8005
	copyvar VAR_TEMP_C, VAR_0x8006
	buffernumberstring STR_VAR_2, VAR_0x8006
	msgbox QoL_Text_RiftDenGlow, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, QoL_EventScript_RiftDenLeave
	playmoncry VAR_TEMP_D, CRY_MODE_ENCOUNTER
	waitmoncry
	copyvar VAR_0x8005, VAR_TEMP_D
	copyvar VAR_0x8006, VAR_TEMP_C
	special QoL_DenMon
	settotemboost B_POSITION_OPPONENT_LEFT, 1, 1, 1, 1, 1
	setflag FLAG_QOL_NO_CATCHING
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	clearflag FLAG_QOL_NO_CATCHING
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, QoL_EventScript_RiftDenRan
	copyvar VAR_0x8004, VAR_TEMP_E
	special QoL_DenEmpty
	bufferspeciesname STR_VAR_1, VAR_TEMP_D
	msgbox QoL_Text_RiftDenBeaten, MSGBOX_DEFAULT
	giveitem ITEM_EXP_CANDY_L, 2
	random 4
	call_if_eq VAR_RESULT, 0, QoL_EventScript_RiftDenBonus
	message QoL_Text_RiftDenBall
	waitmessage
	checkitem ITEM_POKE_BALL
	call_if_eq VAR_RESULT, TRUE, QoL_EventScript_RiftDenPushPoke
	checkitem ITEM_GREAT_BALL
	call_if_eq VAR_RESULT, TRUE, QoL_EventScript_RiftDenPushGreat
	checkitem ITEM_ULTRA_BALL
	call_if_eq VAR_RESULT, TRUE, QoL_EventScript_RiftDenPushUltra
	checkitem ITEM_BEAST_BALL
	call_if_eq VAR_RESULT, TRUE, QoL_EventScript_RiftDenPushBeast
	checkitem ITEM_MASTER_BALL
	call_if_eq VAR_RESULT, TRUE, QoL_EventScript_RiftDenPushMaster
	dynmultipush QoL_Text_RiftDenNoBall, 9
	dynmultistack 0, 0, TRUE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_ge VAR_RESULT, 5, QoL_EventScript_RiftDenLetGo
	copyvar VAR_0x8004, VAR_RESULT
	copyvar VAR_0x8005, VAR_TEMP_D
	copyvar VAR_0x8006, VAR_TEMP_C
	playse SE_BALL_THROW
	delay 30
	special QoL_DenCatch
	bufferspeciesname STR_VAR_1, VAR_TEMP_D
	playse SE_BALL
	delay 40
	playse SE_BALL
	delay 40
	switch VAR_RESULT
	case 0, QoL_EventScript_RiftDenLetGo
	case 2, QoL_EventScript_RiftDenShiny
	case 3, QoL_EventScript_RiftDenNoRoom
QoL_EventScript_RiftDenCaught::
	playfanfare MUS_RG_CAUGHT_INTRO
	message QoL_Text_RiftDenCaught
	waitmessage
	waitfanfare
	waitbuttonpress
	closemessage
	release
	end

QoL_EventScript_RiftDenShiny::
	playse SE_SHINY
	msgbox QoL_Text_RiftDenShiny, MSGBOX_DEFAULT
	goto QoL_EventScript_RiftDenCaught

QoL_EventScript_RiftDenBonus::
	giveitem ITEM_BOTTLE_CAP
	return

QoL_EventScript_RiftDenLetGo::
	msgbox QoL_Text_RiftDenLetGo, MSGBOX_DEFAULT
	release
	end

QoL_EventScript_RiftDenNoRoom::
	msgbox QoL_Text_RiftDenNoRoom, MSGBOX_DEFAULT
	release
	end

QoL_EventScript_RiftDenRan::
	msgbox QoL_Text_RiftDenStill, MSGBOX_DEFAULT
	release
	end

QoL_EventScript_RiftDenDark::
	msgbox QoL_Text_RiftDenDark, MSGBOX_DEFAULT
QoL_EventScript_RiftDenLeave::
	closemessage
	release
	end

QoL_EventScript_RiftDenPushPoke::
	dynmultipush QoL_Text_RiftDenPoke, 0
	return

QoL_EventScript_RiftDenPushGreat::
	dynmultipush QoL_Text_RiftDenGreat, 1
	return

QoL_EventScript_RiftDenPushUltra::
	dynmultipush QoL_Text_RiftDenUltra, 2
	return

QoL_EventScript_RiftDenPushBeast::
	dynmultipush QoL_Text_RiftDenBeast, 3
	return

QoL_EventScript_RiftDenPushMaster::
	dynmultipush QoL_Text_RiftDenMaster, 4
	return

QoL_Text_BoxLinkSwarm::
	.string "SWARM NEWS$"
	.string "{JPN}{JPN}たいりょうはっせい$"

QoL_Text_SwarmRanger::
	.string "I'm with the RANGERS. We track\n"
	.string "swarms of wild POKéMON.$"
	.string "{JPN}{JPN}わたしは　レンジャー。　ポケモンの\n"
	.string "たいりょうはっせいを　しらべています。$"

QoL_Text_SwarmNews::
	.string "SWARM ALERT! {STR_VAR_1}\n"
	.string "{STR_VAR_2}, {STR_VAR_3}\p"
	.string "They are shiny far more often than\n"
	.string "usual, but they move on before long!$"
	.string "{JPN}{JPN}たいりょうはっせい！　{STR_VAR_1}\n"
	.string "ばしょ:　{STR_VAR_3}\l"
	.string "{STR_VAR_2}\p"
	.string "いろちがいも　でやすい。　しばらくすると　べつの\n"
	.string "ばしょへ　うつるぞ！$"

QoL_Text_SwarmHere::
	.string "SWARM ALERT!\n"
	.string "{STR_VAR_1} are swarming\l"
	.string "right here!$"
	.string "{JPN}{JPN}たいりょうはっせい！\n"
	.string "{STR_VAR_1}が　まさに　ここで\l"
	.string "はっせいちゅう！$"

QoL_Text_RiftDenGlow::
	.string "Violet light pours out of the\n"
	.string "den. Something strong is inside!\p"
	.string "{STR_VAR_1}, Lv. {STR_VAR_2}!\n"
	.string "Step into the RIFT DEN?$"
	.string "{JPN}{JPN}すあなから　むらさきの　ひかりが　あふれている。\n"
	.string "つよい　なにかが　いる！\p"
	.string "{STR_VAR_1}\n"
	.string "レベル{STR_VAR_2}！\l"
	.string "はいって　みる？$"

QoL_Text_RiftDenBeaten::
	.string "{STR_VAR_1} is worn out! It dropped\n"
	.string "something.$"
	.string "{JPN}{JPN}{STR_VAR_1}は　へとへとだ！　なにかを\n"
	.string "おとした。$"

QoL_Text_RiftDenBall::
	.string "One throw before it slips away.\n"
	.string "Which BALL?$"
	.string "{JPN}{JPN}にげるまえに　なげられるのは　1こだけ。\n"
	.string "どの　ボール？$"

QoL_Text_RiftDenPoke::
	.string "POKé BALL$"
	.string "{JPN}{JPN}モンスターボール$"

QoL_Text_RiftDenGreat::
	.string "GREAT BALL$"
	.string "{JPN}{JPN}スーパーボール$"

QoL_Text_RiftDenUltra::
	.string "ULTRA BALL$"
	.string "{JPN}{JPN}ハイパーボール$"

QoL_Text_RiftDenBeast::
	.string "BEAST BALL$"
	.string "{JPN}{JPN}ウルトラボール$"

QoL_Text_RiftDenMaster::
	.string "MASTER BALL$"
	.string "{JPN}{JPN}マスターボール$"

QoL_Text_RiftDenNoBall::
	.string "LET IT GO$"
	.string "{JPN}{JPN}にがす$"

QoL_Text_RiftDenCaught::
	.string "Gotcha! {STR_VAR_1} was caught!$"
	.string "{JPN}{JPN}やったー！\n{STR_VAR_1}を　つかまえた！$"

QoL_Text_RiftDenShiny::
	.string "Wait... it's sparkling!$"
	.string "{JPN}{JPN}あれ‥　キラキラ　ひかっている！$"

QoL_Text_RiftDenLetGo::
	.string "{STR_VAR_1} vanished into the\n"
	.string "rift. The den fell quiet.$"
	.string "{JPN}{JPN}{STR_VAR_1}は　さけめに　きえた。\n"
	.string "すあなは　しずかに　なった。$"

QoL_Text_RiftDenNoRoom::
	.string "You have no room for it!\n"
	.string "It vanished into the rift.$"
	.string "{JPN}{JPN}もう　もてない！　さけめに　きえて　しまった。$"

QoL_Text_RiftDenStill::
	.string "The den is still glowing.$"
	.string "{JPN}{JPN}すあなは　まだ　ひかっている。$"

QoL_Text_RiftDenDark::
	.string "The light is faint. Nothing stirs\n"
	.string "inside, but something will return.$"
	.string "{JPN}{JPN}ひかりが　よわい。　なにも　いないようだ。\n"
	.string "しばらく　すれば　また　やってくるだろう。$"


QoL_Text_SwarmKanto::
	.string "KANTO$"
	.string "{JPN}{JPN}カントー$"

QoL_Text_SwarmHoenn::
	.string "HOENN$"
	.string "{JPN}{JPN}ホウエン$"

QoL_Text_SwarmSeika::
	.string "SEIKA$"
	.string "{JPN}{JPN}セイカ$"
