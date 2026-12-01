
#include "extdll.h"
#include "cbase.h"
#include "util.h"
#include "gamerules.h"
#include "player/player_mod_strategy.h"
#include "util/u_range.hpp"

#include "wdnmd.h"
#include "immenu.h"

namespace sv {
    namespace wdnmdmenu {
        
    char g_szSounds[24][24];
    time_point_t g_flSoundCD[33];
    int g_iSoundTimes[33];

    constexpr const char* g_szSoundsName[] = {
            "Cho quả flash cao A1 đi anh em!",
            "Đỉnh quá, trời ơi!",
            "Hahahahaha!",
            "Quá đỉnh, quá khét!",
            "Vào tay rồi đấy!",
            "Chiến thuật là chết, người mới là sống!",
            "Xong phim rồi!",
            "Hahaha chịu luôn rồi!",
            "Địch tràn vào nhà rồi kìa!",
            "Lên súng rồi, một viên bay màu!",
            "Không thể thua được, chắc thắng rồi!",
            "Lại là hắn ta nữa!",
            "Cay thế nhỉ!",
            "Toang thật sự rồi!",
            "Không chơi nữa, tức quá đi mất!",
            "Quê quá đi mất!",
            "Trời ơi là trời!",
            "Thánh hiến mạng lại tới rồi!",
            "Hôm nay là ngày đẹp để leo rank!",
            "Mấy ông bắn gà quá đấy!",
            "Không giết được là ăn đòn đấy!",
            "Hôm nay đúng ngày đi gặp tổ tiên!",
            "Cứ bình tĩnh, vào đây nào!",
            "Chơi tới bến luôn!",
    };

    void PrintToChat(CBasePlayer* target, const std::string& what)
    {
        MESSAGE_BEGIN(MSG_ONE, gmsgSayText, {}, target->edict());
        WRITE_BYTE(0);
        WRITE_STRING(what.c_str());
        MESSAGE_END();
    }

    void PrintToChatAll(const std::string& what)
    {
        MESSAGE_BEGIN(MSG_BROADCAST, gmsgSayText);
        WRITE_BYTE(0);
        WRITE_STRING(what.c_str());
        MESSAGE_END();
    }

    std::string GetPlayerName(CBasePlayer* player)
    {
        return STRING(player->pev->netname);
    }

    void WdnmdSoundPrecache()
    {
        for (int i = 0; i < 24; i++)
        {
            sprintf(g_szSounds[i], "radio/qz/c%d.wav", i + 1);

            PRECACHE_SOUND(g_szSounds[i]);
        }
    }

    void WdnmdResetTime()
    {
        for (int iIndex = 1; iIndex <= gpGlobals->maxClients; ++iIndex)
        {
            g_iSoundTimes[iIndex] = 0;
            g_flSoundCD[iIndex] = invalid_time_point;
        }
    }

    void WdnmdResetTime(int idx)
    {
        g_iSoundTimes[idx] = 0;
        g_flSoundCD[idx] = invalid_time_point;
    }

    void ShowWdnmdMenu(CBasePlayer *playerid, int page)
    {
        ImMenu(playerid, [round = g_pGameRules->m_iTotalRoundsPlayed, page](auto context, CBasePlayer * playerid){         
            if (round != g_pGameRules->m_iTotalRoundsPlayed)
                return;
            context.begin("Menu Giọng Nói Vui");
            if (page == -1)
            {
                for (int i = 0; i < 24; i++)
                {
                    if (context.item(g_szSoundsName[i], g_szSoundsName[i]))
                    {
                        int id = playerid->entindex();
                        if (g_flSoundCD[id] > gpGlobals->time)
                        {
                            PrintToChat(playerid, "Vui lòng đợi hồi chiêu rồi mới phát giọng nói tiếp!");
                            return;
                        }

                        if (10 <= g_iSoundTimes[id])
                        {
                            PrintToChat(playerid, "Đã đạt giới hạn phát giọng nói trong vòng này!");
                            return;
                        }

                        std::string playername = GetPlayerName(playerid);

                        for (int iIndex = 1; iIndex <= gpGlobals->maxClients; ++iIndex)
                        {
                            CBaseEntity* entity = UTIL_PlayerByIndex(iIndex);

                            if (!entity)
                                continue;

                            CBasePlayer* player = static_cast<CBasePlayer*>(entity);

                            if (player->m_bBlockWdnmd)
                                continue;

                            CLIENT_COMMAND(player->edict(), "spk %s\n", g_szSounds[i]);
                        }

                        g_flSoundCD[id] = gpGlobals->time + 3.0s;
                        g_iSoundTimes[id]++;

                        PrintToChatAll("^7[^5" + playername + "^7]" + "^2:" + g_szSoundsName[i]);
                    }
                }
            }
            else
            {
                for (int i = page; i < page + 7; i++)
                {
                    if (context.item(g_szSoundsName[i], g_szSoundsName[i]))
                    {
                        int id = playerid->entindex();
                        if (g_flSoundCD[id] > gpGlobals->time)
                        {
                            PrintToChat(playerid, "Vui lòng đợi hồi chiêu rồi mới phát giọng nói tiếp!");
                            return;
                        }

                        if (10 <= g_iSoundTimes[id])
                        {
                            PrintToChat(playerid, "Đã đạt giới hạn phát giọng nói trong vòng này!");
                            return;
                        }

                        std::string playername = GetPlayerName(playerid);

                        for (int iIndex = 1; iIndex <= gpGlobals->maxClients; ++iIndex)
                        {
                            CBaseEntity* entity = UTIL_PlayerByIndex(iIndex);

                            if (!entity)
                                continue;

                            CBasePlayer* player = static_cast<CBasePlayer*>(entity);

                            if (player->m_bBlockWdnmd)
                                continue;

                            CLIENT_COMMAND(player->edict(), "spk %s\n", g_szSounds[i]);
                        }

                        g_flSoundCD[id] = gpGlobals->time + 3.0s;
                        g_iSoundTimes[id]++;

                        PrintToChatAll("^7[^5" + playername + "^7]" + "^2:" + g_szSoundsName[i]);
                    }
                }
            }
           
            context.end(playerid);
        });
    }
    }
}