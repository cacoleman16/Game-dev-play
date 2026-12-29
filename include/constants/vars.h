#ifndef GUARD_CONSTANTS_VARS_H
#define GUARD_CONSTANTS_VARS_H

#include "constants/vars_frlg.h"

#define VARS_START 0x4000

// [QoL] Merged regions: in the FireRed build the Emerald-only vars live in a
// separate block (SaveBlock3, see src/qol_hoenn.c) so Hoenn scripts don't
// overwrite Kanto vars. QOL_HOENN_VAR(n) is the var that was n in Emerald.
// Set up by dev_scripts/qol_hoenn_constants.py.
#if IS_FRLG
#define QOL_HOENN_VARS_START    0x5000
#define QOL_HOENN_VAR(n)        (QOL_HOENN_VARS_START + (n) - VARS_START)
#else
#define QOL_HOENN_VAR(n)        (n)
#endif
#define QOL_HOENN_VARS_COUNT    0x100

// temporary vars
// The first 0x10 vars are temporary--they are cleared every time a map is loaded.
#define TEMP_VARS_START            0x4000
#define VAR_TEMP_0                 (TEMP_VARS_START + 0x0)
#define VAR_TEMP_1                 (TEMP_VARS_START + 0x1)
#define VAR_TEMP_2                 (TEMP_VARS_START + 0x2)
#define VAR_TEMP_3                 (TEMP_VARS_START + 0x3) // Note: Used when the player checks a TV
#define VAR_TEMP_4                 (TEMP_VARS_START + 0x4)
#define VAR_TEMP_5                 (TEMP_VARS_START + 0x5)
#define VAR_TEMP_6                 (TEMP_VARS_START + 0x6)
#define VAR_TEMP_7                 (TEMP_VARS_START + 0x7)
#define VAR_TEMP_8                 (TEMP_VARS_START + 0x8)
#define VAR_TEMP_9                 (TEMP_VARS_START + 0x9)
#define VAR_TEMP_A                 (TEMP_VARS_START + 0xA)
#define VAR_TEMP_B                 (TEMP_VARS_START + 0xB)
#define VAR_TEMP_C                 (TEMP_VARS_START + 0xC)
#define VAR_TEMP_D                 (TEMP_VARS_START + 0xD)
#define VAR_TEMP_E                 (TEMP_VARS_START + 0xE)
#define VAR_TEMP_F                 (TEMP_VARS_START + 0xF)
#define TEMP_VARS_END              VAR_TEMP_F
#define NUM_TEMP_VARS              (TEMP_VARS_END - TEMP_VARS_START + 1)

// object gfx id vars
// These 0x10 vars are used to dynamically control a map object's sprite.
// For example, the rival's sprite id is dynamically set based on the player's gender.
// See VarGetObjectEventGraphicsId().
#define VAR_OBJ_GFX_ID_0           0x4010
#define VAR_OBJ_GFX_ID_1           0x4011
#define VAR_OBJ_GFX_ID_2           0x4012
#define VAR_OBJ_GFX_ID_3           0x4013
#define VAR_OBJ_GFX_ID_4           0x4014
#define VAR_OBJ_GFX_ID_5           0x4015
#define VAR_OBJ_GFX_ID_6           0x4016
#define VAR_OBJ_GFX_ID_7           0x4017
#define VAR_OBJ_GFX_ID_8           0x4018
#define VAR_OBJ_GFX_ID_9           0x4019
#define VAR_OBJ_GFX_ID_A           0x401A
#define VAR_OBJ_GFX_ID_B           0x401B
#define VAR_OBJ_GFX_ID_C           0x401C
#define VAR_OBJ_GFX_ID_D           0x401D
#define VAR_OBJ_GFX_ID_E           0x401E
#define VAR_OBJ_GFX_ID_F           0x401F

// general purpose vars
#define VAR_RECYCLE_GOODS                                QOL_HOENN_VAR(0x4020)
#define VAR_REPEL_STEP_COUNT                             QOL_HOENN_VAR(0x4021)
#define VAR_ICE_STEP_COUNT                               QOL_HOENN_VAR(0x4022)
#define VAR_STARTER_MON                                  QOL_HOENN_VAR(0x4023) // 0=Treecko, 1=Torchic, 2=Mudkip
#define VAR_MIRAGE_RND_H                                 QOL_HOENN_VAR(0x4024) // Unused if OW_USE_DAILY_SEED_FOR_VANILLA_VARIABLES is TRUE
#define VAR_MIRAGE_RND_L                                 QOL_HOENN_VAR(0x4025) // Unused if OW_USE_DAILY_SEED_FOR_VANILLA_VARIABLES is TRUE
#define VAR_SECRET_BASE_MAP                              QOL_HOENN_VAR(0x4026)
#define VAR_CYCLING_ROAD_RECORD_COLLISIONS               QOL_HOENN_VAR(0x4027)
#define VAR_CYCLING_ROAD_RECORD_TIME_L                   QOL_HOENN_VAR(0x4028)
#define VAR_CYCLING_ROAD_RECORD_TIME_H                   QOL_HOENN_VAR(0x4029)
#define VAR_FRIENDSHIP_STEP_COUNTER                      QOL_HOENN_VAR(0x402A)
#define VAR_POISON_STEP_COUNTER                          QOL_HOENN_VAR(0x402B)
#define VAR_RESET_RTC_ENABLE                             QOL_HOENN_VAR(0x402C)
#define VAR_ENIGMA_BERRY_AVAILABLE                       QOL_HOENN_VAR(0x402D)
#define VAR_WONDER_NEWS_STEP_COUNTER                     QOL_HOENN_VAR(0x402E)

#define VAR_FRONTIER_MANIAC_FACILITY                     QOL_HOENN_VAR(0x402F)
#define VAR_FRONTIER_GAMBLER_CHALLENGE                   QOL_HOENN_VAR(0x4030)
#define VAR_FRONTIER_GAMBLER_SET_CHALLENGE               QOL_HOENN_VAR(0x4031)
#define VAR_FRONTIER_GAMBLER_AMOUNT_BET                  QOL_HOENN_VAR(0x4032)
#define VAR_FRONTIER_GAMBLER_STATE                       QOL_HOENN_VAR(0x4033)

#define VAR_DEOXYS_ROCK_STEP_COUNT                       QOL_HOENN_VAR(0x4034)
#define VAR_DEOXYS_ROCK_LEVEL                            QOL_HOENN_VAR(0x4035)
#define VAR_PC_BOX_TO_SEND_MON                           QOL_HOENN_VAR(0x4036)
#define VAR_ABNORMAL_WEATHER_LOCATION                    QOL_HOENN_VAR(0x4037)
#define VAR_ABNORMAL_WEATHER_STEP_COUNTER                QOL_HOENN_VAR(0x4038)
#define VAR_SHOULD_END_ABNORMAL_WEATHER                  QOL_HOENN_VAR(0x4039)
#define VAR_FARAWAY_ISLAND_STEP_COUNTER                  QOL_HOENN_VAR(0x403A)
#define VAR_REGICE_STEPS_1                               QOL_HOENN_VAR(0x403B)
#define VAR_REGICE_STEPS_2                               QOL_HOENN_VAR(0x403C)
#define VAR_REGICE_STEPS_3                               QOL_HOENN_VAR(0x403D)
#define VAR_ALTERING_CAVE_WILD_SET                       QOL_HOENN_VAR(0x403E)
#define VAR_DISTRIBUTE_EON_TICKET                        QOL_HOENN_VAR(0x403F) // This var is read and written, but is always zero. The only way to obtain the Eon Ticket in Emerald is via Record Mixing
#define VAR_DAYS                                         QOL_HOENN_VAR(0x4040)
#define VAR_FANCLUB_FAN_COUNTER                          QOL_HOENN_VAR(0x4041)
#define VAR_FANCLUB_LOSE_FAN_TIMER                       QOL_HOENN_VAR(0x4042)
#define VAR_DEPT_STORE_FLOOR                             QOL_HOENN_VAR(0x4043)
#define VAR_TRICK_HOUSE_LEVEL                            QOL_HOENN_VAR(0x4044)
#define VAR_POKELOT_PRIZE_ITEM                           QOL_HOENN_VAR(0x4045)
#define VAR_NATIONAL_DEX                                 QOL_HOENN_VAR(0x4046)
#define VAR_SEEDOT_SIZE_RECORD                           QOL_HOENN_VAR(0x4047)
#define VAR_ASH_GATHER_COUNT                             QOL_HOENN_VAR(0x4048)
#define VAR_BIRCH_STATE                                  QOL_HOENN_VAR(0x4049)
#define VAR_CRUISE_STEP_COUNT                            QOL_HOENN_VAR(0x404A)
#define VAR_POKELOT_RND1                                 QOL_HOENN_VAR(0x404B) // Unused if OW_USE_DAILY_SEED_FOR_VANILLA_VARIABLES is TRUE
#define VAR_POKELOT_RND2                                 0x404C // Unused if OW_USE_DAILY_SEED_FOR_VANILLA_VARIABLES is TRUE
#define VAR_POKELOT_PRIZE_PLACE                          QOL_HOENN_VAR(0x404D)
#define VAR_UNUSED_0x404E                                QOL_HOENN_VAR(0x404E) // Unused Var
#define VAR_LOTAD_SIZE_RECORD                            0x404F
#define VAR_LITTLEROOT_TOWN_STATE                        QOL_HOENN_VAR(0x4050)
#define VAR_OLDALE_TOWN_STATE                            QOL_HOENN_VAR(0x4051)
#define VAR_DEWFORD_TOWN_STATE                           QOL_HOENN_VAR(0x4052) // Unused Var
#define VAR_LAVARIDGE_TOWN_STATE                         QOL_HOENN_VAR(0x4053)
#define VAR_CURRENT_SECRET_BASE                          QOL_HOENN_VAR(0x4054) // was probably allocated for VAR_FALLARBOR_TOWN_STATE at one point
#define VAR_VERDANTURF_TOWN_STATE                        QOL_HOENN_VAR(0x4055) // Unused Var
#define VAR_PACIFIDLOG_TOWN_STATE                        QOL_HOENN_VAR(0x4056) // Unused Var
#define VAR_PETALBURG_CITY_STATE                         QOL_HOENN_VAR(0x4057)
#define VAR_SLATEPORT_CITY_STATE                         QOL_HOENN_VAR(0x4058)
#define VAR_MAUVILLE_CITY_STATE                          QOL_HOENN_VAR(0x4059) // Unused Var
#define VAR_RUSTBORO_CITY_STATE                          QOL_HOENN_VAR(0x405A)
#define VAR_FORTREE_CITY_STATE                           QOL_HOENN_VAR(0x405B) // Unused Var
#define VAR_LILYCOVE_CITY_STATE                          QOL_HOENN_VAR(0x405C) // Unused Var
#define VAR_MOSSDEEP_CITY_STATE                          QOL_HOENN_VAR(0x405D)
#define VAR_SOOTOPOLIS_CITY_STATE                        QOL_HOENN_VAR(0x405E)
#define VAR_EVER_GRANDE_CITY_STATE                       QOL_HOENN_VAR(0x405F) // Unused Var
#define VAR_ROUTE101_STATE                               QOL_HOENN_VAR(0x4060)
#define VAR_ROUTE102_STATE                               QOL_HOENN_VAR(0x4061) // Unused Var
#define VAR_ROUTE103_STATE                               QOL_HOENN_VAR(0x4062) // Unused Var
#define VAR_ROUTE104_STATE                               QOL_HOENN_VAR(0x4063)
#define VAR_ROUTE105_STATE                               QOL_HOENN_VAR(0x4064) // Unused Var
#define VAR_ROUTE106_STATE                               QOL_HOENN_VAR(0x4065) // Unused Var
#define VAR_ROUTE107_STATE                               QOL_HOENN_VAR(0x4066) // Unused Var
#define VAR_ROUTE108_STATE                               QOL_HOENN_VAR(0x4067) // Unused Var
#define VAR_ROUTE109_STATE                               QOL_HOENN_VAR(0x4068) // Unused Var
#define VAR_ROUTE110_STATE                               QOL_HOENN_VAR(0x4069)
#define VAR_ROUTE111_STATE                               QOL_HOENN_VAR(0x406A) // Unused Var
#define VAR_ROUTE112_STATE                               QOL_HOENN_VAR(0x406B) // Unused Var
#define VAR_ROUTE113_STATE                               QOL_HOENN_VAR(0x406C) // Unused Var
#define VAR_ROUTE114_STATE                               QOL_HOENN_VAR(0x406D) // Unused Var
#define VAR_ROUTE115_STATE                               QOL_HOENN_VAR(0x406E) // Unused Var
#define VAR_ROUTE116_STATE                               QOL_HOENN_VAR(0x406F)
#define VAR_ROUTE117_STATE                               QOL_HOENN_VAR(0x4070) // Unused Var
#define VAR_ROUTE118_STATE                               QOL_HOENN_VAR(0x4071)
#define VAR_ROUTE119_STATE                               QOL_HOENN_VAR(0x4072)
#define VAR_ROUTE120_STATE                               QOL_HOENN_VAR(0x4073) // Unused Var
#define VAR_ROUTE121_STATE                               QOL_HOENN_VAR(0x4074)
#define VAR_ROUTE122_STATE                               QOL_HOENN_VAR(0x4075) // Unused Var
#define VAR_ROUTE123_STATE                               QOL_HOENN_VAR(0x4076) // Unused Var
#define VAR_ROUTE124_STATE                               QOL_HOENN_VAR(0x4077) // Unused Var
#define VAR_ROUTE125_STATE                               QOL_HOENN_VAR(0x4078) // Unused Var
#define VAR_ROUTE126_STATE                               QOL_HOENN_VAR(0x4079) // Unused Var
#define VAR_ROUTE127_STATE                               QOL_HOENN_VAR(0x407A) // Unused Var
#define VAR_ROUTE128_STATE                               QOL_HOENN_VAR(0x407B)
#define VAR_ROUTE129_STATE                               QOL_HOENN_VAR(0x407C) // Unused Var
#define VAR_ROUTE130_STATE                               QOL_HOENN_VAR(0x407D) // Unused Var
#define VAR_ROUTE131_STATE                               QOL_HOENN_VAR(0x407E) // Unused Var
#define VAR_ROUTE132_STATE                               QOL_HOENN_VAR(0x407F) // Unused Var
#define VAR_ROUTE133_STATE                               QOL_HOENN_VAR(0x4080) // Unused Var
#define VAR_ROUTE134_STATE                               QOL_HOENN_VAR(0x4081) // Unused Var
#define VAR_LITTLEROOT_HOUSES_STATE_MAY                  QOL_HOENN_VAR(0x4082)
#define VAR_UNUSED_0x4083                                QOL_HOENN_VAR(0x4083) // Unused Var
#define VAR_BIRCH_LAB_STATE                              QOL_HOENN_VAR(0x4084)
#define VAR_PETALBURG_GYM_STATE                          QOL_HOENN_VAR(0x4085) // 0-1: Wally tutorial, 2-6: 0-4 badges, 7: Defeated Norman, 8: Rematch Norman
#define VAR_CONTEST_HALL_STATE                           QOL_HOENN_VAR(0x4086)
#define VAR_CABLE_CLUB_STATE                             QOL_HOENN_VAR(0x4087)
#define VAR_CONTEST_TYPE                                 QOL_HOENN_VAR(0x4088)
#define VAR_SECRET_BASE_INITIALIZED                      QOL_HOENN_VAR(0x4089)
#define VAR_CONTEST_PRIZE_PICKUP                         QOL_HOENN_VAR(0x408A)
#define VAR_UNUSED_0x408B                                QOL_HOENN_VAR(0x408B) // Unused Var
#define VAR_LITTLEROOT_HOUSES_STATE_BRENDAN              QOL_HOENN_VAR(0x408C)
#define VAR_LITTLEROOT_RIVAL_STATE                       QOL_HOENN_VAR(0x408D)
#define VAR_BOARD_BRINEY_BOAT_STATE                      QOL_HOENN_VAR(0x408E)
#define VAR_DEVON_CORP_3F_STATE                          QOL_HOENN_VAR(0x408F)
#define VAR_BRINEY_HOUSE_STATE                           QOL_HOENN_VAR(0x4090)
#define VAR_UNUSED_0x4091                                QOL_HOENN_VAR(0x4091) // Unused Var
#define VAR_LITTLEROOT_INTRO_STATE                       QOL_HOENN_VAR(0x4092)
#define VAR_MAUVILLE_GYM_STATE                           QOL_HOENN_VAR(0x4093)
#define VAR_LILYCOVE_MUSEUM_2F_STATE                     QOL_HOENN_VAR(0x4094)
#define VAR_LILYCOVE_FAN_CLUB_STATE                      QOL_HOENN_VAR(0x4095)
#define VAR_BRINEY_LOCATION                              QOL_HOENN_VAR(0x4096)
#define VAR_INIT_SECRET_BASE                             QOL_HOENN_VAR(0x4097)
#define VAR_PETALBURG_WOODS_STATE                        QOL_HOENN_VAR(0x4098)
#define VAR_LILYCOVE_CONTEST_LOBBY_STATE                 QOL_HOENN_VAR(0x4099)
#define VAR_RUSTURF_TUNNEL_STATE                         QOL_HOENN_VAR(0x409A)
#define VAR_UNUSED_0x409B                                QOL_HOENN_VAR(0x409B) // Unused Var
#define VAR_ELITE_4_STATE                                QOL_HOENN_VAR(0x409C)
#define VAR_UNUSED_0x409D                                QOL_HOENN_VAR(0x409D) // Unused Var
#define VAR_MOSSDEEP_SPACE_CENTER_STAIR_GUARD_STATE      QOL_HOENN_VAR(0x409E)
#define VAR_MOSSDEEP_SPACE_CENTER_STATE                  QOL_HOENN_VAR(0x409F)
#define VAR_SLATEPORT_HARBOR_STATE                       QOL_HOENN_VAR(0x40A0)
#define VAR_UNUSED_0x40A1                                QOL_HOENN_VAR(0x40A1) // Unused var
#define VAR_SEAFLOOR_CAVERN_STATE                        QOL_HOENN_VAR(0x40A2)
#define VAR_CABLE_CAR_STATION_STATE                      QOL_HOENN_VAR(0x40A3)
#define VAR_SAFARI_ZONE_STATE                            QOL_HOENN_VAR(0x40A4)  // 0: In or out of SZ, 1: Player exiting SZ, 2: Player entering SZ
#define VAR_TRICK_HOUSE_BEING_WATCHED_STATE              QOL_HOENN_VAR(0x40A5)
#define VAR_TRICK_HOUSE_FOUND_TRICK_MASTER               QOL_HOENN_VAR(0x40A6)
#define VAR_TRICK_HOUSE_ENTRANCE_STATE                   QOL_HOENN_VAR(0x40A7)
#define VAR_UNUSED_0x40A8                                QOL_HOENN_VAR(0x40A8) // Unused Var
#define VAR_CYCLING_CHALLENGE_STATE                      QOL_HOENN_VAR(0x40A9)
#define VAR_SLATEPORT_MUSEUM_1F_STATE                    QOL_HOENN_VAR(0x40AA)
#define VAR_TRICK_HOUSE_PUZZLE_1_STATE                   QOL_HOENN_VAR(0x40AB)
#define VAR_TRICK_HOUSE_PUZZLE_2_STATE                   QOL_HOENN_VAR(0x40AC)
#define VAR_TRICK_HOUSE_PUZZLE_3_STATE                   QOL_HOENN_VAR(0x40AD)
#define VAR_TRICK_HOUSE_PUZZLE_4_STATE                   QOL_HOENN_VAR(0x40AE)
#define VAR_TRICK_HOUSE_PUZZLE_5_STATE                   QOL_HOENN_VAR(0x40AF)
#define VAR_TRICK_HOUSE_PUZZLE_6_STATE                   QOL_HOENN_VAR(0x40B0)
#define VAR_TRICK_HOUSE_PUZZLE_7_STATE                   QOL_HOENN_VAR(0x40B1)
#define VAR_TRICK_HOUSE_PUZZLE_8_STATE                   QOL_HOENN_VAR(0x40B2)
#define VAR_WEATHER_INSTITUTE_STATE                      QOL_HOENN_VAR(0x40B3)
#define VAR_SS_TIDAL_STATE                               QOL_HOENN_VAR(0x40B4)
#define VAR_TRICK_HOUSE_ENTER_FROM_CORRIDOR              QOL_HOENN_VAR(0x40B5)
#define VAR_TRICK_HOUSE_PUZZLE_7_STATE_2                 QOL_HOENN_VAR(0x40B6) // Leftover from RS, never set
#define VAR_SLATEPORT_FAN_CLUB_STATE                     QOL_HOENN_VAR(0x40B7)
#define VAR_UNUSED_0x40B8                                QOL_HOENN_VAR(0x40B8) // Unused Var
#define VAR_MT_PYRE_STATE                                QOL_HOENN_VAR(0x40B9)
#define VAR_NEW_MAUVILLE_STATE                           QOL_HOENN_VAR(0x40BA)
#define VAR_UNUSED_0x40BB                                QOL_HOENN_VAR(0x40BB) // Unused Var
#define VAR_BRAVO_TRAINER_BATTLE_TOWER_ON                QOL_HOENN_VAR(0x40BC)
#define VAR_JAGGED_PASS_ASH_WEATHER                      QOL_HOENN_VAR(0x40BD)
#define VAR_GLASS_WORKSHOP_STATE                         QOL_HOENN_VAR(0x40BE)
#define VAR_METEOR_FALLS_STATE                           QOL_HOENN_VAR(0x40BF)
#define VAR_SOOTOPOLIS_MYSTERY_EVENTS_STATE              QOL_HOENN_VAR(0x40C0)
#define VAR_TRICK_HOUSE_PRIZE_PICKUP                     QOL_HOENN_VAR(0x40C1)
#define VAR_PACIFIDLOG_TM_RECEIVED_DAY                   QOL_HOENN_VAR(0x40C2)
#define VAR_VICTORY_ROAD_1F_STATE                        QOL_HOENN_VAR(0x40C3)
#define VAR_FOSSIL_RESURRECTION_STATE                    QOL_HOENN_VAR(0x40C4)
#define VAR_WHICH_FOSSIL_REVIVED                         QOL_HOENN_VAR(0x40C5)
#define VAR_STEVENS_HOUSE_STATE                          QOL_HOENN_VAR(0x40C6)
#define VAR_OLDALE_RIVAL_STATE                           QOL_HOENN_VAR(0x40C7)
#define VAR_JAGGED_PASS_STATE                            QOL_HOENN_VAR(0x40C8)
#define VAR_SCOTT_PETALBURG_ENCOUNTER                    QOL_HOENN_VAR(0x40C9)
#define VAR_SKY_PILLAR_STATE                             QOL_HOENN_VAR(0x40CA)
#define VAR_MIRAGE_TOWER_STATE                           QOL_HOENN_VAR(0x40CB)
#define VAR_FOSSIL_MANIAC_STATE                          QOL_HOENN_VAR(0x40CC)
#define VAR_CABLE_CLUB_TUTORIAL_STATE                    QOL_HOENN_VAR(0x40CD)
#define VAR_FRONTIER_BATTLE_MODE                         QOL_HOENN_VAR(0x40CE)
#define VAR_FRONTIER_FACILITY                            0x40CF
#define VAR_HAS_ENTERED_BATTLE_FRONTIER                  QOL_HOENN_VAR(0x40D0) // Var is used like a flag.
#define VAR_SCOTT_STATE                                  QOL_HOENN_VAR(0x40D1)
#define VAR_SLATEPORT_OUTSIDE_MUSEUM_STATE               QOL_HOENN_VAR(0x40D2)
#define VAR_DEX_UPGRADE_JOHTO_STARTER_STATE              QOL_HOENN_VAR(0x40D3)
#define VAR_SS_TIDAL_SCOTT_STATE                         QOL_HOENN_VAR(0x40D4) // Always equal to FLAG_MET_SCOTT_ON_SS_TIDAL
#define VAR_ROAMER_POKEMON                               QOL_HOENN_VAR(0x40D5) // 0 = Latias, 1 = Latios
#define VAR_TRAINER_HILL_IS_ACTIVE                       QOL_HOENN_VAR(0x40D6)
#define VAR_SKY_PILLAR_RAYQUAZA_CRY_DONE                 QOL_HOENN_VAR(0x40D7)
#define VAR_SOOTOPOLIS_WALLACE_STATE                     QOL_HOENN_VAR(0x40D8)
#define VAR_HAS_TALKED_TO_SEAFLOOR_CAVERN_ENTRANCE_GRUNT QOL_HOENN_VAR(0x40D9)
#define VAR_REGISTER_BIRCH_STATE                         QOL_HOENN_VAR(0x40DA)
#define VAR_UNUSED_0x40DB                                QOL_HOENN_VAR(0x40DB) // Unused Var
#define VAR_UNUSED_0x40DC                                QOL_HOENN_VAR(0x40DC) // Unused Var
#define VAR_GIFT_PICHU_SLOT                              QOL_HOENN_VAR(0x40DD)
#define VAR_GIFT_UNUSED_1                                QOL_HOENN_VAR(0x40DE) // Var is written to, but never read
#define VAR_GIFT_UNUSED_2                                QOL_HOENN_VAR(0x40DF) // Var is written to, but never read
#define VAR_GIFT_UNUSED_3                                QOL_HOENN_VAR(0x40E0) // Var is written to, but never read
#define VAR_GIFT_UNUSED_4                                QOL_HOENN_VAR(0x40E1) // Var is written to, but never read
#define VAR_GIFT_UNUSED_5                                QOL_HOENN_VAR(0x40E2) // Var is written to, but never read
#define VAR_GIFT_UNUSED_6                                QOL_HOENN_VAR(0x40E3) // Var is written to, but never read
#define VAR_GIFT_UNUSED_7                                QOL_HOENN_VAR(0x40E4) // var is written to, but never read
#define VAR_UNUSED_0x40E5                                QOL_HOENN_VAR(0x40E5) // Unused Var
#define VAR_DAILY_SLOTS                                  0x40E6
#define VAR_DAILY_WILDS                                  0x40E7
#define VAR_DAILY_BLENDER                                0x40E8
#define VAR_DAILY_PLANTED_BERRIES                        0x40E9
#define VAR_DAILY_PICKED_BERRIES                         0x40EA
#define VAR_DAILY_ROULETTE                               0x40EB
#define VAR_SECRET_BASE_STEP_COUNTER                     QOL_HOENN_VAR(0x40EC) // Used by Secret Base TV programs
#define VAR_SECRET_BASE_LAST_ITEM_USED                   QOL_HOENN_VAR(0x40ED) // Used by Secret Base TV programs
#define VAR_SECRET_BASE_LOW_TV_FLAGS                     QOL_HOENN_VAR(0x40EE) // Used by Secret Base TV programs
#define VAR_SECRET_BASE_HIGH_TV_FLAGS                    QOL_HOENN_VAR(0x40EF) // Used by Secret Base TV programs
#define VAR_SECRET_BASE_IS_NOT_LOCAL                     QOL_HOENN_VAR(0x40F0) // Set to TRUE while in another player's secret base.
#define VAR_DAILY_BP                                     0x40F1
#define VAR_WALLY_CALL_STEP_COUNTER                      QOL_HOENN_VAR(0x40F2)
#define VAR_SCOTT_FORTREE_CALL_STEP_COUNTER              QOL_HOENN_VAR(0x40F3)
#define VAR_ROXANNE_CALL_STEP_COUNTER                    QOL_HOENN_VAR(0x40F4)
#define VAR_SCOTT_BF_CALL_STEP_COUNTER                   QOL_HOENN_VAR(0x40F5)
#define VAR_RIVAL_RAYQUAZA_CALL_STEP_COUNTER             QOL_HOENN_VAR(0x40F6)
#define VAR_UNUSED_0x40F7                                QOL_HOENN_VAR(0x40F7) // Unused Var
#define VAR_UNUSED_0x40F8                                QOL_HOENN_VAR(0x40F8) // Unused Var
#define VAR_UNUSED_0x40F9                                QOL_HOENN_VAR(0x40F9) // Unused Var
#define VAR_UNUSED_0x40FA                                QOL_HOENN_VAR(0x40FA) // Unused Var
#define VAR_UNUSED_0x40FB                                QOL_HOENN_VAR(0x40FB) // Unused Var
#define VAR_UNUSED_0x40FC                                QOL_HOENN_VAR(0x40FC) // Unused Var
#define VAR_UNUSED_0x40FD                                QOL_HOENN_VAR(0x40FD) // Unused Var
#define VAR_UNUSED_0x40FE                                QOL_HOENN_VAR(0x40FE) // Unused Var
#define VAR_UNUSED_0x40FF                                QOL_HOENN_VAR(0x40FF) // Unused Var

#define VARS_END                                         0x40FF
#define VARS_COUNT                                       (VARS_END - VARS_START + 1)

#define SPECIAL_VARS_START            0x8000
// special vars
// They are commonly used as parameters to commands, or return values from commands.
#define VAR_0x8000                    0x8000
#define VAR_0x8001                    0x8001
#define VAR_0x8002                    0x8002
#define VAR_0x8003                    0x8003
#define VAR_0x8004                    0x8004
#define VAR_0x8005                    0x8005
#define VAR_0x8006                    0x8006
#define VAR_0x8007                    0x8007
#define VAR_0x8008                    0x8008
#define VAR_0x8009                    0x8009
#define VAR_0x800A                    0x800A
#define VAR_0x800B                    0x800B
#define VAR_FACING                    0x800C
#define VAR_RESULT                    0x800D
#define VAR_ITEM_ID                   0x800E
#define VAR_LAST_TALKED               0x800F
#define VAR_CONTEST_RANK              0x8010
#define VAR_CONTEST_CATEGORY          0x8011
#define VAR_MON_BOX_ID                0x8012
#define VAR_MON_BOX_POS               0x8013
#define VAR_UNUSED_0x8014             0x8014
#define VAR_TRAINER_BATTLE_OPPONENT_A 0x8015 // Alias of TRAINER_BATTLE_PARAM.opponentA

#define SPECIAL_VARS_END              0x8015

// If an overworld trigger uses this pseudo-variable as the trigger check,
// then the script will be run using RunScriptImmediately instead of in the
// global script context. This means it will run faster, but cannot do any
// cutscenes nor call a wait command. Used for weather effects in vanilla.
#define TRIGGER_RUN_IMMEDIATELY   0

// Temp var aliases
#define VAR_TEMP_CHALLENGE_STATUS  VAR_TEMP_0

#define VAR_TEMP_MIXED_RECORDS         VAR_TEMP_0
#define VAR_TEMP_RECORD_MIX_GIFT_ITEM  VAR_TEMP_1

#define VAR_TEMP_PLAYING_PYRAMID_MUSIC  VAR_TEMP_E

#define VAR_TEMP_FRONTIER_TUTOR_SELECTION  VAR_TEMP_D
#define VAR_TEMP_FRONTIER_TUTOR_ID         VAR_TEMP_E

#define VAR_TEMP_TRANSFERRED_SPECIES  VAR_TEMP_1

#if TESTING
#define TESTING_VARS_START                  0x9000
#define TESTING_VAR_DIFFICULTY              (TESTING_VARS_START + 0x0)
#define TESTING_VAR_TRAINER_SLIDES          (TESTING_VARS_START + 0x1)
#define TESTING_VAR_UNUSED_2                (TESTING_VARS_START + 0x2)
#define TESTING_VAR_UNUSED_3                (TESTING_VARS_START + 0x3)
#define TESTING_VAR_UNUSED_4                (TESTING_VARS_START + 0x4)
#define TESTING_VAR_UNUSED_5                (TESTING_VARS_START + 0x5)
#define TESTING_VAR_UNUSED_6                (TESTING_VARS_START + 0x6)
#define TESTING_VAR_UNUSED_7                (TESTING_VARS_START + 0x7)
#endif // TESTING

// [QoL] Merged regions: VAR_STARTER_MON is Hoenn's now (Prof. Birch's starter).
// Kanto's scripts keep the player's Kanto starter in the slot they always used,
// so saves from before merged regions keep the rival's right team.
#if IS_FRLG
#define VAR_KANTO_STARTER           0x4023
#else
#define VAR_KANTO_STARTER           VAR_STARTER_MON
#endif

// [QoL] Vars used by this hack's FireRed/LeafGreen build. These numbers are
// unused in both the Emerald and the FRLG var maps. 0 (disabled) in Emerald builds.
#if IS_FRLG
#define VAR_QOL_LAST_REPEL          0x40A1 // Last Repel used (Smart Repel prompt)
#define VAR_QOL_DEXNAV_SPECIES      0x40F7 // DexNav registered species
#define VAR_QOL_DEXNAV_STEPS        0x40F8 // DexNav hidden-Pokemon step counter
#define VAR_QOL_DIFFICULTY          0x40F9 // Trainer difficulty (HARD MODE on the bedroom NES)
#define VAR_QOL_FIELD_RESEARCH      0x40FA // Side quest: current Field Research task (QOL_RESEARCH_*)
#define VAR_QOL_UMBRA               0x40FB // Veiled Isles story (docs/VEILED_ISLES.md)
#define VAR_QOL_RIFT_DENS           0x40FC // Rift Dens: emptied dens (low byte), cycle (high byte)
#define VAR_QOL_MIRAGE_RUN          0x40FD // Mirage Dungeon: floor (low byte), shards carried (high byte)
#define VAR_QOL_SHINY_SPOTS         0x40D2 // 0x40D2-0x40DD: shiny visible wild Pokémon not battled yet, 3 records of 4 vars (src/wild_encounter_ow.c)
#define VAR_QOL_NIGHT               0x40DE // The Long Night: story stage (docs/LONG_NIGHT.md)
#define VAR_QOL_NIGHT_BITS          0x40DF // The Long Night: 16 yes/no facts (dev_scripts/seika/night.py)
#define VAR_QOL_LEVELING            0x40E0 // EXP speed (bits 0-1) and matching trainers (bits 2-3), src/qol_leveling.c
#define VAR_QOL_CUP_WINS            0x40FE // Champions' Cup wins
#define VAR_QOL_MIRAGE_BANK         0x40FF // Mirage Dungeon: shards kept (10 bits), deepest floor (6 bits)
#else
#define VAR_QOL_LAST_REPEL          0
#define VAR_QOL_DEXNAV_SPECIES      0
#define VAR_QOL_DEXNAV_STEPS        0
#define VAR_QOL_DIFFICULTY          0
#define VAR_QOL_UMBRA               0
#define VAR_QOL_RIFT_DENS           0
#define VAR_QOL_MIRAGE_RUN          0
#define VAR_QOL_SHINY_SPOTS         0
#define VAR_QOL_NIGHT               0
#define VAR_QOL_NIGHT_BITS          0
#define VAR_QOL_LEVELING            0
#define VAR_QOL_CUP_WINS            0
#define VAR_QOL_MIRAGE_BANK         0
#define VAR_QOL_FIELD_RESEARCH      0
#endif
// Script-friendly copies of enum DifficultyLevel (checked in src/new_game.c).
#define QOL_DIFFICULTY_NORMAL       1
#define QOL_DIFFICULTY_HARD         2

// Field Research tasks, in order (src/qol_quests.c, Oak's Lab script).
#define QOL_RESEARCH_SHOW_FOREIGN       0
#define QOL_RESEARCH_CATCH_10_FOREIGN   1
#define QOL_RESEARCH_WIN_50_BATTLES     2
#define QOL_RESEARCH_HATCH_EGG          3
#define QOL_RESEARCH_CATCH_25_FOREIGN   4
#define QOL_RESEARCH_CATCH_100_KANTO    5
#define QOL_RESEARCH_GALAR_LEAD         6
#define QOL_RESEARCH_CATCH_GALAR_BIRDS  7
#define QOL_RESEARCH_DONE               8

#endif // GUARD_CONSTANTS_VARS_H
