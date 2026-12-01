/*
weapons_moe_buy.h - CSMoE Gameplay server : Weapon buy command handler
Copyright (C) 2019 Moemod Hymei

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.
*/

#ifndef WEAPONS_MOE_BUY_H
#define WEAPONS_MOE_BUY_H

#include "player/player_const.h"

#ifdef _WIN32
#pragma once
#endif

#ifdef CLIENT_DLL
namespace cl {
#else
namespace sv {
#endif

enum MoEWeaponBuyType
{
    BUY_NONE = -1,
    BUY_PISTOL = 0,
    BUY_SHOTGUN,
    BUY_SMG,
    BUY_RIFLE,
    BUY_MG,
    BUY_EQUIP,
    BUY_KNIFE
};

struct MoEWeaponBuyInfo_s
{
	int iID;
	const char* pszClassName;
	const char* pszDisplayName;
	int iCost;
	InventorySlotType iSlot;
	TeamName iTeam;
    MoEWeaponBuyType iMenu;

	int iLevel;
};

inline std::vector<MoEWeaponBuyInfo_s> g_MoEWeaponBuyInfo = {
    // === CS 1.6 Classic Weapons (25) ===
    { WEAPON_USP,       "weapon_usp",       "USP .45",          500,  PISTOL_SLOT,         UNASSIGNED, BUY_PISTOL,  1 },
    { WEAPON_GLOCK18,   "weapon_glock18",   "Glock-18",         400,  PISTOL_SLOT,         UNASSIGNED, BUY_PISTOL,  1 },
    { WEAPON_P228,      "weapon_p228",      "P228",             600,  PISTOL_SLOT,         UNASSIGNED, BUY_PISTOL,  1 },
    { WEAPON_DEAGLE,    "weapon_deagle",    "Desert Eagle",     650,  PISTOL_SLOT,         UNASSIGNED, BUY_PISTOL,  1 },
    { WEAPON_ELITE,     "weapon_elite",     "Dual Elites",      800,  PISTOL_SLOT,         UNASSIGNED, BUY_PISTOL,  1 },
    { WEAPON_FIVESEVEN, "weapon_fiveseven", "Five-SeveN",       750,  PISTOL_SLOT,         UNASSIGNED, BUY_PISTOL,  1 },
    { WEAPON_M3,        "weapon_m3",        "M3 Super 90",      1700, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_SHOTGUN, 1 },
    { WEAPON_XM1014,    "weapon_xm1014",    "XM1014",           3000, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_SHOTGUN, 1 },
    { WEAPON_MAC10,     "weapon_mac10",     "MAC-10",           1400, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_SMG,     1 },
    { WEAPON_TMP,       "weapon_tmp",       "TMP",              1250, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_SMG,     1 },
    { WEAPON_MP5N,      "weapon_mp5navy",   "MP5 Navy",         1500, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_SMG,     1 },
    { WEAPON_UMP45,     "weapon_ump45",     "UMP-45",           1700, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_SMG,     1 },
    { WEAPON_P90,       "weapon_p90",       "P90",              2350, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_SMG,     1 },
    { WEAPON_GALIL,     "weapon_galil",     "Galil",            2000, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_FAMAS,     "weapon_famas",     "FAMAS",            2250, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_AK47,      "weapon_ak47",      "AK-47",            2500, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_SCOUT,     "weapon_scout",     "Scout",            2750, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_M4A1,      "weapon_m4a1",      "M4A1",             3100, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_AUG,       "weapon_aug",       "AUG",              3500, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_SG552,     "weapon_sg552",     "SG-552",           3500, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_SG550,     "weapon_sg550",     "SG-550",           4200, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_AWP,       "weapon_awp",       "AWP",              4750, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_G3SG1,     "weapon_g3sg1",     "G3SG1",            5000, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_M249,      "weapon_m249",      "M249",             5750, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_MG,      1 },
    { WEAPON_KNIFE,     "weapon_knife",     "Dao găm cơ bản",   0,    KNIFE_SLOT,          UNASSIGNED, BUY_KNIFE,   1 },

    // === 2026 CSN:Z Super Weapons ===
    { WEAPON_DEMONICVIPER,   "weapon_demonicviper",   "[2026] Demonic Viper",          6800, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_EQUIP,   1 },
    { WEAPON_FREEZEBURN,     "weapon_freezeburn",     "[2026] Freezeburn Twin Arms",   6600, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_MG,      1 },
    { WEAPON_RECOILBLITZ,    "weapon_recoilblitz",    "[2026] Recoil Blitz T2",        1800, PISTOL_SLOT,         UNASSIGNED, BUY_PISTOL,  1 },

    // === 2025 CSN:Z Super Weapons ===
    { WEAPON_FROSTVIPER,     "weapon_frostviper",     "[2025] Frost Viper",            6800, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_EQUIP,   1 },
    { WEAPON_ASCALON5,       "weapon_ascalon5",       "[2025] Ascalon V",              6200, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },

    // === 2024 CSN:Z Super Weapons ===
    { WEAPON_NABERIUS,       "weapon_naberius",       "[2024] Arcane Naberius",        6800, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { KNIFE_BRIONAC,         "knife_brionac",         "[2024] Brionac",                0,    KNIFE_SLOT,          UNASSIGNED, BUY_KNIFE,   1 },
    { WEAPON_SYLPHID,        "weapon_sylphid",        "[2024] Sylphid",                6200, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_SMG,     1 },

    // === 2023 CSN:Z Super Weapons ===
    { WEAPON_ARBALEST,       "weapon_arbalest",       "[2023] Space Arbalest",         6800, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_EQUIP,   1 },
    { WEAPON_GRAVITYREPULSOR,"weapon_gravityrepulsor","[2023] Gravity Repulsor",       6500, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_SHOTGUN, 1 },
    { WEAPON_PHOTONLAUNCHER, "weapon_photonlauncher", "[2023] Photon Launcher",        6000, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_SHOTGUN, 1 },

    // === 2022 CSN:Z Super Weapons ===
    { WEAPON_DIVINETITAN,    "weapon_divinetitan",    "[2022] Sandalphon",             1000, GRENADE_SLOT,        UNASSIGNED, BUY_EQUIP,   1 },
    { KNIFE_HOLYSWORD,       "knife_holysword",       "[2022] Holy Sword Divine Order",0,    KNIFE_SLOT,          UNASSIGNED, BUY_KNIFE,   1 },
    { KNIFE_WHIPSWORD,       "knife_whipsword",       "[2022] Whip Sword",             0,    KNIFE_SLOT,          UNASSIGNED, BUY_KNIFE,   1 },
    { WEAPON_Y22S2SFPISTOL,  "weapon_y22s2sfpistol",  "[2022] SF Pistol EX",           1500, PISTOL_SLOT,         UNASSIGNED, BUY_PISTOL,  1 },
    { WEAPON_VOIDPISTOLEX,   "weapon_voidpistolex",   "[2022] Void Avenger EX",        1800, PISTOL_SLOT,         UNASSIGNED, BUY_PISTOL,  1 },

    // === 2021 CSN:Z Super Weapons ===
    { WEAPON_REVIVEGUN,      "weapon_revivegun",      "[2021] Quantum Horizon",        6800, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_EQUIP,   1 },
    { WEAPON_HUNTBOW,        "weapon_huntbow",        "[2021] Failnaught",             6200, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { KNIFE_TWINSHADOWAXES,  "knife_twinshadowaxes",  "[2021] Twin Shadow Axes",       0,    KNIFE_SLOT,          UNASSIGNED, BUY_KNIFE,   1 },
    { WEAPON_LAEVATEIN,      "weapon_laevatein",      "[2021] FN57 Laevatein",         1600, PISTOL_SLOT,         UNASSIGNED, BUY_PISTOL,  1 },
    { WEAPON_DEVASTATOR,     "weapon_devastator",     "[2021] M2HB Devastator",        6400, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_MG,      1 },

    // === 2020 CSN:Z Super Weapons ===
    { WEAPON_PIANOGUN,       "weapon_pianogun",       "[2020] Psychic Harmonium",      6500, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_EQUIP,   1 },
    { WEAPON_PIANOGUNEX,     "weapon_pianogunex",     "[2020] Psychic Harmonium EX",   6800, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_EQUIP,   1 },
    { WEAPON_WONDERCANNON,   "weapon_wondercannon",   "[2020] Lightning Fury",         6400, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_SHOTGUN, 1 },
    { WEAPON_DIVINEBLASTER,  "weapon_divineblaster",  "[2020] Divine Blaster",         6800, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_HEAVENSPLITTER, "weapon_heavensplitter", "[2020] Heaven Splitter",        6600, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_SHOTGUN, 1 },

    // === CSN:Z Epic & Transcendent Legends ===
    { KNIFE_SUMMONKNIFE,     "knife_summonknife",     "[Epic] Dread Nova",             0,    KNIFE_SLOT,          UNASSIGNED, BUY_KNIFE,   1 },
    { WEAPON_M3DRAGON,       "weapon_m3dragon",       "[Epic] M3 Black Dragon",        5500, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_SHOTGUN, 1 },
    { WEAPON_GUNGNIR,        "weapon_gungnir",        "[Epic] Gungnir",                6400, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_EQUIP,   1 },
    { WEAPON_VOIDPISTOL,     "weapon_voidpistol",     "[Epic] Void Avenger",           1600, PISTOL_SLOT,         UNASSIGNED, BUY_PISTOL,  1 },
    { KNIFE_DUALSWORD,       "knife_dualsword",       "[Epic] Dual Sword Phantom",     0,    KNIFE_SLOT,          UNASSIGNED, BUY_KNIFE,   1 },
    { WEAPON_M95TIGER,       "weapon_m95tiger",       "[Epic] M95 White Tiger",        6600, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_BUFFM4,         "weapon_buffm4",         "[Trans] M4A1 Dark Knight",      5800, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_BUFFAK,         "weapon_buffak",         "[Trans] AK-47 Paladin",         5800, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_BUFFAUG,        "weapon_buffaug",        "[Trans] AUG Guardians",         6000, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_BUFFSG552,      "weapon_buffsg552",      "[Trans] SG552 Lycanthrope",     6000, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_BUFFAWP,        "weapon_buffawp",        "[Trans] AWP Elven Ranger",      6400, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_BUFFNG7,        "weapon_buffng7",        "[Trans] Negev NG7 Ajax",        6600, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_MG,      1 },
    { WEAPON_BLOODHUNTER,    "weapon_bloodhunter",    "[Trans] Crimson Hunter",        1750, PISTOL_SLOT,         UNASSIGNED, BUY_PISTOL,  1 },
    { WEAPON_THUNDERPISTOL,  "weapon_thunderpistol",  "[Trans] Thunder Ghost Walker",  1700, PISTOL_SLOT,         UNASSIGNED, BUY_PISTOL,  1 },
    { WEAPON_LASERFIST,      "weapon_laserfist",      "[Trans] Infinity Laser Fist",   6500, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_SMG,     1 },
    { WEAPON_SGMISSILE,      "weapon_sgmissile",      "[Trans] Magnum Launcher",       6400, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_EQUIP,   1 },
    { WEAPON_PLASMAGUN,      "weapon_plasmagun",      "[CSN:Z] Plasma Gun",            5200, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_RAILCANNON,     "weapon_railcannon",     "[CSN:Z] Rail Cannon",           5400, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_SHOTGUN, 1 },
    { WEAPON_SPEARGUN,       "weapon_speargun",       "[CSN:Z] Gae Bolg Spear Gun",    5800, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_EQUIP,   1 },
    { WEAPON_GUILLOTINE,     "weapon_guillotine",     "[CSN:Z] Blood Dripper",         6000, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_EQUIP,   1 },
    { WEAPON_WONDERCANNONEX, "weapon_wondercannonex", "[CSN:Z] Frost Lightning Fury",  6600, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_EQUIP,   1 },
    { WEAPON_CHAINSAWEX,     "weapon_chainsawex",     "[CSN:Z] Ripper Chainsaw EX",    6200, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_EQUIP,   1 },
    { WEAPON_BUNKERBUSTER,   "weapon_bunkerbuster",   "[CSN:Z] Bunker Buster LTD",     1500, GRENADE_SLOT,        UNASSIGNED, BUY_EQUIP,   1 },

    // === CSN:Z Balrog Series ===
    { WEAPON_BALROG1,        "weapon_balrog1",        "[CSN:Z] Balrog-I",              1400, PISTOL_SLOT,         UNASSIGNED, BUY_PISTOL,  1 },
    { WEAPON_BALROG3,        "weapon_balrog3",        "[CSN:Z] Balrog-III",            4200, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_SMG,     1 },
    { WEAPON_BALROG5,        "weapon_balrog5",        "[CSN:Z] Balrog-V",              5400, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_BALROG7,        "weapon_balrog7",        "[CSN:Z] Balrog-VII",            6200, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_MG,      1 },
    { WEAPON_BALROG11,       "weapon_balrog11",       "[CSN:Z] Balrog-XI",             5600, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_SHOTGUN, 1 },
    { KNIFE_BALROG9,         "knife_balrog9",         "[CSN:Z] Balrog-IX",             0,    KNIFE_SLOT,          UNASSIGNED, BUY_KNIFE,   1 },

    // === CSN:Z Janus Series ===
    { WEAPON_JANUS1,         "weapon_janus1",         "[CSN:Z] Janus-1",               1550, PISTOL_SLOT,         UNASSIGNED, BUY_PISTOL,  1 },
    { WEAPON_JANUS3,         "weapon_janus3",         "[CSN:Z] Janus-3",               4400, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_SMG,     1 },
    { WEAPON_JANUSMK5,       "weapon_janusmk5",       "[CSN:Z] Janus-5",               5600, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_JANUS7,         "weapon_janus7",         "[CSN:Z] Janus-7",               6400, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_MG,      1 },
    { WEAPON_JANUS7XMAS,     "weapon_janus7xmas",     "[CSN:Z] Janus-7 Noel",          6400, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_MG,      1 },
    { WEAPON_JANUS11,        "weapon_janus11",        "[CSN:Z] Janus-11",              5500, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_SHOTGUN, 1 },
    { KNIFE_JANUS9,          "knife_janus9",          "[CSN:Z] Janus-9",               0,    KNIFE_SLOT,          UNASSIGNED, BUY_KNIFE,   1 },

    // === CSN:Z Thanatos Series ===
    { WEAPON_THANATOS1,      "weapon_thanatos1",      "[CSN:Z] Thanatos-1",            1500, PISTOL_SLOT,         UNASSIGNED, BUY_PISTOL,  1 },
    { WEAPON_THANATOS3,      "weapon_thanatos3",      "[CSN:Z] Thanatos-3",            4500, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_SMG,     1 },
    { WEAPON_THANATOS5,      "weapon_thanatos5",      "[CSN:Z] Thanatos-5",            5800, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_THANATOS7,      "weapon_thanatos7",      "[CSN:Z] Thanatos-7",            6400, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_MG,      1 },
    { WEAPON_THANATOS11,     "weapon_thanatos11",     "[CSN:Z] Thanatos-11",           5800, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_SHOTGUN, 1 },
    { KNIFE_THANATOS9,       "knife_thanatos9",       "[CSN:Z] Thanatos-9",            0,    KNIFE_SLOT,          UNASSIGNED, BUY_KNIFE,   1 },

    // === CSN:Z Skull, Crow & Vulcanus Series ===
    { WEAPON_SKULL1,         "weapon_skull1",         "[CSN:Z] Skull-1",               1350, PISTOL_SLOT,         UNASSIGNED, BUY_PISTOL,  1 },
    { WEAPON_SKULL4,         "weapon_skull4",         "[CSN:Z] Skull-4",               5400, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_SKULL5,         "weapon_skull5",         "[CSN:Z] Skull-5",               5600, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_SKULL11,        "weapon_skull11",        "[CSN:Z] Skull-11",              5600, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_SHOTGUN, 1 },
    { KNIFE_SKULLAXE,        "knife_skullaxe",        "[CSN:Z] Skull-9 Axe",           0,    KNIFE_SLOT,          UNASSIGNED, BUY_KNIFE,   1 },
    { WEAPON_CROW5,          "weapon_crow5",          "[CSN:Z] Crow-5",                5200, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_CROW7,          "weapon_crow7",          "[CSN:Z] Crow-7",                6000, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_MG,      1 },
    { WEAPON_VULCANUS5,      "weapon_vulcanus5",      "[CSN:Z] Vulcanus-5",            5600, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_VULCANUS7,      "weapon_vulcanus7",      "[CSN:Z] Vulcanus-7",            6200, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_MG,      1 },
    { WEAPON_VULCANUS11,     "weapon_vulcanus11",     "[CSN:Z] Vulcanus-11",           5600, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_SHOTGUN, 1 },

    // === CSO / Z4B / CS:GO Pistols ===
    { WEAPON_ANACONDA,       "weapon_anaconda",       "Anaconda .44",                  750,  PISTOL_SLOT,         UNASSIGNED, BUY_PISTOL,  1 },
    { WEAPON_DEAGLED,        "weapon_deagled",        "Dual Desert Eagle",             1100, PISTOL_SLOT,         UNASSIGNED, BUY_PISTOL,  1 },
    { WEAPON_DESPERADO,      "weapon_desperado",      "Python Desperado",              1550, PISTOL_SLOT,         UNASSIGNED, BUY_PISTOL,  1 },
    { WEAPON_GUNKATA,        "weapon_gunkata",        "Dual Beretta Gunslinger",       1650, PISTOL_SLOT,         UNASSIGNED, BUY_PISTOL,  1 },
    { WEAPON_INFINITY,       "weapon_infinity",       "Dual Infinity",                 1200, PISTOL_SLOT,         UNASSIGNED, BUY_PISTOL,  1 },
    { WEAPON_INFINITYEX1,    "weapon_infinityex1",    "Dual Infinity Custom",          1400, PISTOL_SLOT,         UNASSIGNED, BUY_PISTOL,  1 },
    { WEAPON_INFINITYEX2,    "weapon_infinityex2",    "Dual Infinity Final",           1550, PISTOL_SLOT,         UNASSIGNED, BUY_PISTOL,  1 },
    { WEAPON_INFINITYSS,     "weapon_infinityss",     "Infinity Silver",               650,  PISTOL_SLOT,         UNASSIGNED, BUY_PISTOL,  1 },
    { WEAPON_INFINITYSR,     "weapon_infinitysr",     "Infinity Red",                  650,  PISTOL_SLOT,         UNASSIGNED, BUY_PISTOL,  1 },
    { WEAPON_INFINITYSB,     "weapon_infinitysb",     "Infinity Black",                650,  PISTOL_SLOT,         UNASSIGNED, BUY_PISTOL,  1 },
    { WEAPON_Z4B_DEAGLESHURA,"z4b_deagleb",           "Deagle Shura (Z4B)",            1250, PISTOL_SLOT,         UNASSIGNED, BUY_PISTOL,  1 },
    { WEAPON_Z4B_INFINITYX,  "z4b_infinityx",         "Infinity X (Z4B)",              1500, PISTOL_SLOT,         UNASSIGNED, BUY_PISTOL,  1 },
    { WEAPON_CSGO_CZ75,      "csgo_cz75",             "CZ75-Auto (CS:GO)",             600,  PISTOL_SLOT,         UNASSIGNED, BUY_PISTOL,  1 },
    { WEAPON_CSGO_R8,        "csgo_r8",               "R8 Revolver (CS:GO)",           850,  PISTOL_SLOT,         UNASSIGNED, BUY_PISTOL,  1 },
    { WEAPON_CSGO_TEC9,      "csgo_tec9",             "Tec-9 (CS:GO)",                 600,  PISTOL_SLOT,         UNASSIGNED, BUY_PISTOL,  1 },

    // === CSO / CS:GO Shotguns ===
    { WEAPON_GATLING,        "weapon_gatling",        "Volcano Gatling Shotgun",       4800, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_SHOTGUN, 1 },
    { WEAPON_GATLINGEX,      "weapon_gatlingex",      "Inferno Cannon (Gatling EX)",   6000, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_SHOTGUN, 1 },
    { WEAPON_M1887,          "weapon_m1887",          "Winchester M1887",              2600, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_SHOTGUN, 1 },
    { WEAPON_TBARREL,        "weapon_tbarrel",        "Triple-Barrel Shotgun",         3800, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_SHOTGUN, 1 },
    { WEAPON_SGDRILL,        "weapon_sgdrill",        "Magnum Drill",                  6200, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_SHOTGUN, 1 },
    { WEAPON_CSGO_MAG7,      "csgo_mag7",             "MAG-7 (CS:GO)",                 1800, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_SHOTGUN, 1 },
    { WEAPON_CSGO_SAWEDOFF,  "csgo_sawedoff",         "Sawed-Off (CS:GO)",             1500, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_SHOTGUN, 1 },

    // === CSO / Z4B / CS:GO SMGs ===
    { WEAPON_K1A,            "weapon_k1a",            "K1A",                           2100, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_SMG,     1 },
    { WEAPON_KRISS,          "weapon_kriss",          "KRISS Super V",                 2700, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_SMG,     1 },
    { WEAPON_MP7A1_CARBINE,  "weapon_mp7a1c",         "MP7A1 Extended Mag",            2400, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_SMG,     1 },
    { WEAPON_MP7A1_PISTOL,   "weapon_mp7a1p",         "MP7A1",                         2100, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_SMG,     1 },
    { WEAPON_MP7A1D,         "weapon_mp7a1d",         "Dual MP7A1",                    3600, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_SMG,     1 },
    { WEAPON_THOMPSON,       "weapon_thompson",       "Thompson Chicago",              2500, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_SMG,     1 },
    { WEAPON_Z4B_MP7A1DX,    "z4b_dmp7a1x",           "Dual MP7A1 Phoenix (Z4B)",      4200, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_SMG,     1 },
    { WEAPON_CSGO_BIZON,     "csgo_bizon",            "PP-19 Bizon (CS:GO)",           1600, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_SMG,     1 },

    // === CSO / Z4B Assault & Sniper Rifles ===
    { WEAPON_AK47DRAGON,     "weapon_ak47dragon",     "AK-47 Red Dragon",              3600, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_AK47_LONG,      "weapon_ak47l",          "AK-47 60R",                     3400, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_M4A1DRAGON,     "weapon_m4a1dragon",     "M4A1 Dragon",                   3800, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_M14EBR,         "weapon_m14ebr",         "M14 EBR",                       3600, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_SCARHEAVY,      "weapon_scarh",          "SCAR-Heavy",                    4000, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_SCARLIGHT,      "weapon_scarl",          "SCAR-Light",                    3500, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_STARCHASERAR,   "weapon_starchaserar",   "Starchaser AR",                 5200, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_STG44,          "weapon_stg44",          "StG-44",                        3100, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_SVDEX,          "weapon_svdex",          "SVD Custom (Launcher)",         5500, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_TAR21,          "weapon_tar21",          "TAR-21",                        3400, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_XM8CARBINE,     "weapon_xm8c",           "XM8 Carbine",                   3600, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_XM8SHARPSHOOTER,"weapon_xm8s",           "XM8 Sharpshooter",              4200, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_AS50,           "weapon_as50",           "AS50 Anti-Materiel",            5400, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_M95,            "weapon_m95",            "Barrett M95 .50",               5600, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_M95XMAS,        "weapon_m95xmas",        "Barrett M95 Noel",              5600, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_WA2000,         "weapon_wa2000",         "WA2000",                        4800, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_Z4B_AK47X,      "z4b_ak47x",             "AK-47 Black Knight (Z4B)",      4400, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_Z4B_M4A1MW,     "z4b_m4a1mw",            "M4A1 Hades Wing (Z4B)",         4200, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_Z4B_M4A1RAZER,  "z4b_m4a1razer",         "M4A1 Razer (Z4B)",              4400, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_Z4B_M4A1X,      "z4b_m4a1x",             "M4A1 Phantom X (Z4B)",          4400, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_Z4B_AWPNVIDIA,  "z4b_awpnvidia",         "AWP Green Vortex (Z4B)",        5400, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },
    { WEAPON_Z4B_XM2010PC,   "z4b_xm2010pc",          "XM2010 Crystal (Z4B)",          5600, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_RIFLE,   1 },

    // === CSO / Z4B / CS:GO Machine Guns ===
    { WEAPON_M134,           "weapon_m134",           "M134 Minigun",                  6200, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_MG,      1 },
    { WEAPON_M134EX,         "weapon_m134ex",         "M134 Predator",                 6600, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_MG,      1 },
    { WEAPON_M134XMAS,       "weapon_m134xmas",       "M134 Minigun Noel",             6400, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_MG,      1 },
    { WEAPON_Z4B_M134HEROI,  "z4b_m134heroi",         "M134 Heroic (Z4B)",             6600, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_MG,      1 },
    { WEAPON_M2,             "weapon_m2",             "M2 Browning",                   5800, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_MG,      1 },
    { WEAPON_MG3,            "weapon_mg3",            "MG3",                           5600, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_MG,      1 },
    { WEAPON_MG36,           "weapon_mg36",           "MG36",                          5400, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_MG,      1 },
    { WEAPON_MG3XMAS,        "weapon_mg3xmas",        "MG3 Noel",                      5600, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_MG,      1 },
    { WEAPON_CSGO_NEGEV,     "csgo_negev",            "Negev (CS:GO)",                 5200, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_MG,      1 },

    // === CSO / Z4B / CS:GO Special & Equipment ===
    { WEAPON_BOW,            "weapon_bow",            "Compound Bow",                  4800, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_EQUIP,   1 },
    { WEAPON_CANNON,         "weapon_cannon",         "Black Dragon Cannon",           6200, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_EQUIP,   1 },
    { WEAPON_Z4B_CANNONPLASMA,"z4b_cannonplasma",     "Plasma Cannon (Z4B)",           6400, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_EQUIP,   1 },
    { WEAPON_Z4B_CANNONTIGER,"z4b_cannontiger",       "Tiger Dragon Cannon (Z4B)",     6400, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_EQUIP,   1 },
    { WEAPON_CHAINSAW,       "weapon_chainsaw",       "Ripper Chainsaw",               5600, PRIMARY_WEAPON_SLOT, UNASSIGNED, BUY_EQUIP,   1 },
    { WEAPON_CSGO_ZEUS,      "csgo_zeus",             "Zeus x27 (CS:GO)",              400,  KNIFE_SLOT,          UNASSIGNED, BUY_EQUIP,   1 },
    { GRENADE_MOLOTOV,       "weapon_molotov",        "Bom xăng Molotov",              600,  GRENADE_SLOT,        UNASSIGNED, BUY_EQUIP,   1 },

    // === CSO / Z4B Melee Weapons ===
    { KNIFE_DRAGONSWORD,     "knife_dragonsword",     "Green Dragon Crescent Blade",   0,    KNIFE_SLOT,          UNASSIGNED, BUY_KNIFE,   1 },
    { KNIFE_KATANA,          "knife_katana",          "Wakizashi Katana",              0,    KNIFE_SLOT,          UNASSIGNED, BUY_KNIFE,   1 },
    { KNIFE_DRAGON,          "knife_knifedragon",     "Dragon Knife",                  0,    KNIFE_SLOT,          UNASSIGNED, BUY_KNIFE,   1 },
    { KNIFE_Z4B_FREQUENCY9,  "z4b_Frequency9",        "Frequency-9 (Z4B)",             0,    KNIFE_SLOT,          UNASSIGNED, BUY_KNIFE,   1 },
    { KNIFE_Z4B_FACELESSVOID,"z4b_facelessvoid",      "Faceless Void Blade (Z4B)",     0,    KNIFE_SLOT,          UNASSIGNED, BUY_KNIFE,   1 },
    { KNIFE_Z4B_LCSWORD,     "z4b_lc_sword",          "LC Dragon Sword (Z4B)",         0,    KNIFE_SLOT,          UNASSIGNED, BUY_KNIFE,   1 },
    { KNIFE_Z4B_NATAKNIFEDX, "z4b_nataknifedx",       "Nata Knife DX (Z4B)",           0,    KNIFE_SLOT,          UNASSIGNED, BUY_KNIFE,   1 },
    { KNIFE_Z4B_OPPOVIVO,    "z4b_oppovivo",          "Dual Cyber Blades (Z4B)",       0,    KNIFE_SLOT,          UNASSIGNED, BUY_KNIFE,   1 },
    { KNIFE_Z4B_STORMGIANTX, "z4b_stormgiantx",       "Warhammer Storm Giant X (Z4B)", 0,    KNIFE_SLOT,          UNASSIGNED, BUY_KNIFE,   1 },
    { KNIFE_Z4B_STRONGKNIFEX,"z4b_strongknifex",      "Strong Knife X (Z4B)",          0,    KNIFE_SLOT,          UNASSIGNED, BUY_KNIFE,   1 },
};

}

#endif // WEAPONS_MOE_BUY_H
