Tidal_ShinyMeadow_MapScripts::
	.byte 0

Tidal_ShinyMeadow_EventScript_Sign::
	msgbox Tidal_ShinyMeadow_Text_Sign, MSGBOX_SIGN
	end

Tidal_ShinyMeadow_Text_Sign::
	.string "SHINY MEADOW\n"
	.string "Wild POKéMON gleam here. Look for\l"
	.string "the sparkle!$"
	.string "{JPN}{JPN}ヒカリのそうげん\n"
	.string "ここの　ポケモンは　かがやく。　キラキラを\l"
	.string "さがそう！$"

Tidal_ShinyMeadow_EventScript_Sign2::
	msgbox Tidal_ShinyMeadow_Text_Sign2, MSGBOX_SIGN
	end

Tidal_ShinyMeadow_Text_Sign2::
	.string "NORTH: BOSS TOWER\n"
	.string "EAST: EEVEE GARDEN$"
	.string "{JPN}{JPN}きた:　ボスタワー\n"
	.string "ひがし:　イーブイのにわ$"

Tidal_ShinyMeadow_EventScript_Beauty::
	msgbox Tidal_ShinyMeadow_Text_Beauty, MSGBOX_NPC
	end

Tidal_ShinyMeadow_Text_Beauty::
	.string "Shiny POKéMON are everywhere in\n"
	.string "this meadow!\p"
	.string "They twinkle when they appear, so\n"
	.string "keep your eyes and ears open.$"
	.string "{JPN}{JPN}この　そうげんには　いろちがいが　いっぱい！\p"
	.string "あらわれる　とき　キラッと　ひかるの。　めと\n"
	.string "みみを　すましてね。$"

Tidal_ShinyMeadow_EventScript_Nurse::
	lock
	faceplayer
	msgbox Tidal_ShinyMeadow_Text_Nurse, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	msgbox Tidal_ShinyMeadow_Text_NurseDone, MSGBOX_DEFAULT
	release
	end

Tidal_ShinyMeadow_Text_Nurse::
	.string "A seaside picnic is the best\n"
	.string "medicine! Let your POKéMON rest.$"
	.string "{JPN}{JPN}うみべの　ピクニックが　いちばんの　くすり！\n"
	.string "ポケモンを　やすませてあげて。$"

Tidal_ShinyMeadow_Text_NurseDone::
	.string "All better! Have fun out there.$"
	.string "{JPN}{JPN}げんきに　なったわ！　たのしんできてね。$"

Tidal_ShinyMeadow_EventScript_Item::
	finditem ITEM_STAR_PIECE
	end

QoL_Tidal_EventScript_Sailor::
	lock
	faceplayer
	message QoL_Skyrift_Ferry_Text_Where
	waitmessage
	dynmultipush QoL_Skyrift_Ferry_Text_Vermilion, 0
	call_if_set FLAG_QOL_STARFALL_DONE, QoL_Tidal_PushLanternport
	call QoL_Tidal_PushSkyrift
	call QoL_EventScript_PushVeiled
	dynmultipush QoL_Text_DestCancel, 9
	dynmultistack 0, 0, FALSE, 5, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, QoL_EventScript_SailToKanto
	case 1, QoL_EventScript_SailToSeika
	case 2, QoL_EventScript_SailToSkyrift
	case 10, QoL_EventScript_SailToVeiled
	msgbox QoL_Text_TidalComeBack, MSGBOX_DEFAULT
	release
	end

QoL_Tidal_PushLanternport::
	dynmultipush QoL_Skyrift_Ferry_Text_Lanternport, 1
	return

QoL_Tidal_PushSkyrift::
	goto_if_unset FLAG_QOL_SKYRIFT_CHOSEN, Common_EventScript_NopReturn
	dynmultipush QoL_Skyrift_Ferry_Text_Skyrift, 2
	return

QoL_EventScript_SailToTidal::
	call QoL_EventScript_SetSail
	warp MAP_TIDAL_SHINY_MEADOW, 16, 31
	waitstate
	release
	end

QoL_Tidal_Text_Dest::
	.string "SHINY MEADOW$"
	.string "{JPN}{JPN}ヒカリのそうげん$"
