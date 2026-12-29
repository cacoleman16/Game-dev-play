Veiled_Manor_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Veiled_Manor_1F_OnTransition
	.byte 0

Veiled_Manor_1F_OnTransition::
	getplayerxy VAR_TEMP_1, VAR_TEMP_2
	call_if_eq VAR_TEMP_1, 30, Veiled_Manor_1F_FromCellar
	call_if_ge VAR_QOL_UMBRA, 2, Veiled_Manor_1F_Cleared
	call_if_set FLAG_QOL_VEILED_LILAC, Veiled_Manor_1F_Gone
	end

Veiled_Manor_1F_Cleared::
	setflag FLAG_TEMP_2
	setflag FLAG_TEMP_1
	return

Veiled_Manor_1F_FromCellar::
	setflag FLAG_TEMP_2
	return

Veiled_Manor_1F_Gone::
	setflag FLAG_TEMP_1
	return

Veiled_Manor_1F_EventScript_Lilac::
	msgbox Veiled_Manor_1F_Text_Lilac, MSGBOX_NPC
	end

Veiled_Manor_1F_Text_Lilac::
	.string "You can see me? Oh, good!\p"
	.string "I'm LILAC. There's a bad noise\n"
	.string "under the house. It makes MORSEL\l"
	.string "cry.\p"
	.string "A ghost blocks the cellar stairs.\n"
	.string "He only lets family by. He asks\l"
	.string "three questions about us!\p"
	.string "Look around both floors. You'll\n"
	.string "find the answers.$"
	.string "{JPN}{JPN}わたしが　みえるの？　よかった！\p"
	.string "わたし　ライラ。　おうちの　したから　いやな\n"
	.string "おとが　するの。　モルセルが　ないちゃう。\p"
	.string "ちかの　かいだんに　ゆうれいが　いて　かぞくしか\n"
	.string "とおさないの。　3つ　しつもん　するのよ！\p"
	.string "1かいと　2かいを　さがしてみて。　こたえが\n"
	.string "あるから。$"

Veiled_Manor_1F_EventScript_Clock::
	msgbox Veiled_Manor_1F_Text_Clock, MSGBOX_SIGN
	end

Veiled_Manor_1F_Text_Clock::
	.string "The table is still laid for dinner.\n"
	.string "A pocket watch among the plates\l"
	.string "stopped at a quarter past NINE.$"
	.string "{JPN}{JPN}テーブルに　しょくじの　したく。\n"
	.string "かいちゅうどけいは　9じ15ふんで\l"
	.string "とまっている。$"

Veiled_Manor_1F_EventScript_Statue::
	msgbox Veiled_Manor_1F_Text_Statue, MSGBOX_SIGN
	end

Veiled_Manor_1F_Text_Statue::
	.string "A small stone MEOWTH.\n"
	.string "“MORSEL, who guards our kitchen.”$"
	.string "{JPN}{JPN}ちいさな　ニャースの　せきぞう。\n"
	.string "「だいどころの　ばんにん　モルセル」$"

Veiled_Manor_1F_EventScript_Shelf0::
	msgbox Veiled_Manor_1F_Text_Shelf0, MSGBOX_SIGN
	end

Veiled_Manor_1F_Text_Shelf0::
	.string "Old atlases. Every page about\n"
	.string "snow has been folded over.$"
	.string "{JPN}{JPN}ふるい　ちずちょう。　ゆきの　ページだけ\n"
	.string "おってある。$"

Veiled_Manor_1F_EventScript_Shelf1::
	msgbox Veiled_Manor_1F_Text_Shelf1, MSGBOX_SIGN
	end

Veiled_Manor_1F_Text_Shelf1::
	.string "A cookbook. “MORSEL stole the fish\n"
	.string "again!” is written inside.$"
	.string "{JPN}{JPN}りょうりの　ほん。　「モルセルが　また　さかなを\n"
	.string "とった！」と　かいてある。$"

Veiled_Manor_1F_EventScript_Shelf2::
	msgbox Veiled_Manor_1F_Text_Shelf2, MSGBOX_SIGN
	end

Veiled_Manor_1F_Text_Shelf2::
	.string "Ledgers. The last entry is dated\n"
	.string "sixty years ago.$"
	.string "{JPN}{JPN}ちょうぼ。　さいごの　ひづけは　60ねんまえだ。$"

Veiled_Manor_1F_EventScript_Ghost::
	lock
	faceplayer
	playmoncry SPECIES_HAUNTER, CRY_MODE_NORMAL
	msgbox Veiled_Manor_1F_Text_Ghost, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Veiled_Manor_1F_GhostNo
	message Veiled_Manor_1F_Text_Q1
	waitmessage
	dynmultipush Veiled_Manor_1F_Text_Q1A, 0
	dynmultipush Veiled_Manor_1F_Text_Q1B, 1
	dynmultipush Veiled_Manor_1F_Text_Q1C, 2
	dynmultistack 0, 0, TRUE, 3, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_ne VAR_RESULT, 1, Veiled_Manor_1F_GhostWrong
	message Veiled_Manor_1F_Text_Q2
	waitmessage
	dynmultipush Veiled_Manor_1F_Text_Q2A, 0
	dynmultipush Veiled_Manor_1F_Text_Q2B, 1
	dynmultipush Veiled_Manor_1F_Text_Q2C, 2
	dynmultistack 0, 0, TRUE, 3, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_ne VAR_RESULT, 2, Veiled_Manor_1F_GhostWrong
	message Veiled_Manor_1F_Text_Q3
	waitmessage
	dynmultipush Veiled_Manor_1F_Text_Q3A, 0
	dynmultipush Veiled_Manor_1F_Text_Q3B, 1
	dynmultipush Veiled_Manor_1F_Text_Q3C, 2
	dynmultistack 0, 0, TRUE, 3, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_ne VAR_RESULT, 0, Veiled_Manor_1F_GhostWrong
	msgbox Veiled_Manor_1F_Text_GhostRight, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_HAUNTER, CRY_MODE_NORMAL
	fadescreen FADE_TO_BLACK
	setflag FLAG_TEMP_2
	removeobject LOCALID_VEILED_GHOST
	fadescreen FADE_FROM_BLACK
	release
	end

Veiled_Manor_1F_GhostWrong::
	playse SE_BOO
	msgbox Veiled_Manor_1F_Text_GhostWrong, MSGBOX_DEFAULT
	closemessage
	setwildbattle SPECIES_HAUNTER, 62
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
Veiled_Manor_1F_GhostNo::
	closemessage
	release
	end

Veiled_Manor_1F_Text_Ghost::
	.string "A cold voice in your head:\n"
	.string "“Only family may pass. Answer me.\l"
	.string "Are you ready?”$"
	.string "{JPN}{JPN}つめたい　こえが　ひびく。\n"
	.string "「かぞくだけ　とおす。　こたえよ。　よいか？」$"

Veiled_Manor_1F_Text_Q1::
	.string "“When did time stop here?”$"
	.string "{JPN}{JPN}「ときが　とまったのは　いつだ？」$"

Veiled_Manor_1F_Text_Q1A::
	.string "A quarter past SIX$"
	.string "{JPN}{JPN}6じ15ふん$"

Veiled_Manor_1F_Text_Q1B::
	.string "A quarter past NINE$"
	.string "{JPN}{JPN}9じ15ふん$"

Veiled_Manor_1F_Text_Q1C::
	.string "MIDNIGHT$"
	.string "{JPN}{JPN}まよなか$"

Veiled_Manor_1F_Text_Q2::
	.string "“Who guards the kitchen?”$"
	.string "{JPN}{JPN}「だいどころの　ばんにんは？」$"

Veiled_Manor_1F_Text_Q2A::
	.string "LILAC$"
	.string "{JPN}{JPN}ライラ$"

Veiled_Manor_1F_Text_Q2B::
	.string "BISCUIT$"
	.string "{JPN}{JPN}ビスケット$"

Veiled_Manor_1F_Text_Q2C::
	.string "MORSEL$"
	.string "{JPN}{JPN}モルセル$"

Veiled_Manor_1F_Text_Q3::
	.string "“What did she love the most?”$"
	.string "{JPN}{JPN}「あのこが　いちばん　すきだった　ものは？」$"

Veiled_Manor_1F_Text_Q3A::
	.string "SNOW$"
	.string "{JPN}{JPN}ゆき$"

Veiled_Manor_1F_Text_Q3B::
	.string "FLOWERS$"
	.string "{JPN}{JPN}はな$"

Veiled_Manor_1F_Text_Q3C::
	.string "MUSIC$"
	.string "{JPN}{JPN}おんがく$"

Veiled_Manor_1F_Text_GhostRight::
	.string "“You know us. Then help us. The\n"
	.string "crying below is not ours.”$"
	.string "{JPN}{JPN}「われらを　しる　ものよ。　たすけて　くれ。\n"
	.string "したの　なきごえは　われらの　ものでは　ない。」$"

Veiled_Manor_1F_Text_GhostWrong::
	.string "“LIAR!”$"
	.string "{JPN}{JPN}「うそつきめ！」$"

Veiled_Manor_1F_EventScript_Item::
	finditem ITEM_SPELL_TAG
	end

Veiled_Manor_1F_EventScript_Portrait::
	lockall
	goto_if_lt VAR_QOL_UMBRA, 2, Veiled_Manor_1F_PortraitDust
	goto_if_set FLAG_QOL_VEILED_LILAC, Veiled_Manor_1F_PortraitDone
	msgbox Veiled_Manor_1F_Text_PortraitClean, MSGBOX_DEFAULT
	closemessage
	playse SE_WARP_IN
	clearflag FLAG_TEMP_1
	addobject LOCALID_VEILED_LILAC
	applymovement LOCALID_VEILED_LILAC, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox Veiled_Manor_1F_Text_LilacBye, MSGBOX_DEFAULT
	givemon SPECIES_MISDREAVUS, 50, ITEM_REAPER_CLOTH
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Veiled_Manor_1F_LilacNoRoom
	setflag FLAG_QOL_VEILED_LILAC
	playfanfare MUS_RG_OBTAIN_KEY_ITEM
	message Veiled_Manor_1F_Text_LilacGift
	waitmessage
	waitfanfare
	waitbuttonpress
	msgbox Veiled_Manor_1F_Text_LilacLast, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setflag FLAG_TEMP_1
	removeobject LOCALID_VEILED_LILAC
	fadescreen FADE_FROM_BLACK
	releaseall
	end

Veiled_Manor_1F_LilacNoRoom::
	msgbox Veiled_Manor_1F_Text_LilacNoRoom, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_TEMP_1
	removeobject LOCALID_VEILED_LILAC
	releaseall
	end

Veiled_Manor_1F_PortraitDust::
	msgbox Veiled_Manor_1F_Text_PortraitDust, MSGBOX_DEFAULT
	releaseall
	end

Veiled_Manor_1F_PortraitDone::
	goto_if_ge VAR_QOL_NIGHT, 6, Veiled_Manor_1F_PortraitWren
	msgbox Veiled_Manor_1F_Text_PortraitDone, MSGBOX_DEFAULT
	releaseall
	end

Veiled_Manor_1F_Text_PortraitDust::
	.string "A family portrait hangs here, black\n"
	.string "with dust. You can't make out the\l"
	.string "faces.$"
	.string "{JPN}{JPN}かぞくの　しょうぞうが。　ほこりで　かおが\n"
	.string "みえない。$"

Veiled_Manor_1F_Text_PortraitClean::
	.string "The noise shook the dust loose. A\n"
	.string "father, a mother, a MEOWTH and...\p"
	.string "“LILAC, aged nine. Lost in the snow\n"
	.string "on FROSTVEIL PEAK, sixty years ago\l"
	.string "today.”$"
	.string "{JPN}{JPN}ほこりが　おちた。　おとうさん　おかあさん\n"
	.string "ニャース‥　そして‥\p"
	.string "「ライラ　9さい。　60ねんまえの　きょう\n"
	.string "こおりベールやまの　ゆきに　きえる」$"

Veiled_Manor_1F_Text_LilacBye::
	.string "LILAC: You found me!\p"
	.string "I heard the machine crying and I\n"
	.string "thought it was Mama. So I stayed.\l"
	.string "But it's quiet now. I can go.\p"
	.string "MORSEL's friend is shy. Will you\n"
	.string "take care of her?$"
	.string "{JPN}{JPN}ライラ「みつかっちゃった！\p"
	.string "きかいの　なきごえを　ママだと　おもって　ずっと\n"
	.string "まってたの。　でも　もう　しずかに　なったから\l"
	.string "いけるわ。\p"
	.string "モルセルの　おともだちを　おねがい　できる？$"

Veiled_Manor_1F_Text_LilacGift::
	.string "{PLAYER} received MISDREAVUS!$"
	.string "{JPN}{JPN}{PLAYER}は　ムウマを　もらった！$"

Veiled_Manor_1F_Text_LilacLast::
	.string "LILAC: The bad lady's friend went\n"
	.string "up my mountain. She's hurting\l"
	.string "someone old and cold up there.\p"
	.string "Please help him. Bye-bye!$"
	.string "{JPN}{JPN}ライラ「わるい　ひとの　なかまが　わたしの\n"
	.string "やまに　のぼったの。　うえに　いる　つめたくて\l"
	.string "ふるい　こを　いじめてる。\p"
	.string "たすけて　あげて。　ばいばい！$"

Veiled_Manor_1F_Text_LilacNoRoom::
	.string "LILAC: You have no room for her...\n"
	.string "Come back, okay?$"
	.string "{JPN}{JPN}ライラ「もう　もてないのね‥　また　きてね？$"

Veiled_Manor_1F_Text_PortraitDone::
	.string "The family in the portrait seems to\n"
	.string "be smiling.$"
	.string "{JPN}{JPN}しょうぞうがの　かぞくは　わらっているように\n"
	.string "みえる。$"

Veiled_Manor_1F_PortraitWren::
	msgbox Veiled_Manor_1F_Text_PortraitWren, MSGBOX_DEFAULT
	releaseall
	end

Veiled_Manor_1F_Text_PortraitWren::
	.string "There's somebody new in the corner\n"
	.string "of the portrait: a boy with a\l"
	.string "paintbrush, looking straight at\l"
	.string "LILAC.$"
	.string "{JPN}{JPN}えの　すみに　あたらしい　ひとが　いる。　ふでを\n"
	.string "もって　ライラを　みている　おとこのこだ。$"
