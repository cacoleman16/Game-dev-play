Seika_Veilhaven_Mart_MapScripts::
	.byte 0

Seika_Veilhaven_Mart_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart Seika_Veilhaven_Mart_Items
	msgbox gText_PleaseComeAgain
	release
	end

	.align 2
Seika_Veilhaven_Mart_Items::
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_DUSK_BALL
	.2byte ITEM_BEAST_BALL
	.2byte ITEM_FULL_RESTORE
	.2byte ITEM_MAX_POTION
	.2byte ITEM_REVIVE
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_MAX_ELIXIR
	.2byte ITEM_MAX_REPEL
	.2byte ITEM_LURE
	.2byte ITEM_NONE
	release
	end
