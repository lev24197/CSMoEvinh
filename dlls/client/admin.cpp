
#include "extdll.h"
#include "cbase.h"
#include "util.h"
#include "gamerules.h"
#include "weapons_moe_buy.h"
#include "player/player_mod_strategy.h"
#include "util/u_range.hpp"

#include "admin.h"
#include "immenu.h"

namespace sv {
    void SV_Start_VoteMaps();
    namespace admin {
        constexpr const char * g_szReasonForPunishPlayer[] = {
                "Theo yêu cầu bỏ phiếu của người chơi",
                "Xảy ra lỗi BUG cần xử lý",
                "Yêu cầu của chế độ hoặc sự kiện",
                "Cố tình chặn đường đồng đội",
                "Phá hoại / chặn cửa chế độ Xây dựng",
                "Bắn loạn xạ trong chế độ Vượt ngục",
                "Không nghe chỉ huy trong Vượt ngục / Thoát hiểm",
                "Dùng bừa bãi vật phẩm trong Vượt ngục",
                "Cố tình tranh giành vị trí chỉ huy",
                "Lãng phí tài nguyên trò chơi",
                "Treo máy (AFK) quá lâu",
                "Cố tình phá đồng đội (ném flash / choáng)",
                "Cố tình gây lag (bom khói / đèn pin)",
                "Sử dụng vật phẩm / cách thức bị cấm",
                "Mạng quá lag (PING quá cao)",
                "Người chơi không rõ nguồn gốc",
                "Sử dụng hack nhìn xuyên tường (Wallhack)",
                "Sử dụng hack tự ngắm (Aimbot)",
                "Sử dụng hack tốc độ / dịch chuyển",
                "Sử dụng script hỗ trợ nhảy liên tiếp",
                "Sử dụng script treo máy cày điểm",
                "Lợi dụng lỗi bản đồ phá game",
                "Lợi dụng BUG cày nhiệm vụ / vật phẩm",
                "Lợi dụng BUG làm sập / lag máy chủ",
                "Quảng cáo / lôi kéo không liên quan",
                "Xúc phạm máy chủ và quản trị viên",
                "Hành vi toxic / chửi bới",
                "Spam chat / gây ồn micro",
                "Nội dung không phù hợp",
                "Cố tình mở bỏ phiếu đổi map / kick bừa bãi",
                "Đòi hỏi quá đáng với quản trị viên",
                "Gian lận sự kiện / vật phẩm",
                "Cố tình cày điểm gian lận",
                "Giả vờ người mới phá game",
                "Hành vi gây rối nghiêm trọng",
                "Vi phạm nội quy cộng đồng",
                "Lý do vui vẻ của quản trị viên",
                "Không tuân thủ quy tắc ứng xử",
                "Lý do đặc biệt khác"
        };

        constexpr const char * g_szReasonForMap[] = {
                "Theo yêu cầu bỏ phiếu của người chơi",
                "Xảy ra lỗi BUG cần xử lý",
                "Yêu cầu của chế độ hoặc sự kiện",
                "Bản đồ này không phù hợp với chế độ hiện tại",
                "Bản đồ này quá mất cân bằng",
                "Bản đồ này có quá nhiều lỗi BUG",
                "Bản đồ này vừa mới chơi xong",
                "Mọi người đã chán bản đồ này",
                "Cần cập nhật chế độ máy chủ"
        };

        void PrintToChat(CBasePlayer *target, const std::string &what)
        {
            MESSAGE_BEGIN(MSG_ONE, gmsgSayText, {}, target->edict());
            WRITE_BYTE(0);
            WRITE_STRING(what.c_str());
            MESSAGE_END();
        }

        void PrintToChatAll(const std::string &what)
        {
            MESSAGE_BEGIN(MSG_BROADCAST, gmsgSayText);
            WRITE_BYTE(0);
            WRITE_STRING(what.c_str());
            MESSAGE_END();
        }

        std::string GetPlayerName(CBasePlayer *player)
        {
            return STRING(player->pev->netname);
        }

        void KickAndBan(CBasePlayer *target, int time = 30)
        {
            SERVER_COMMAND(UTIL_VarArgs("kick #%d ^\"%s^\";wait;banid ^\"0^\" ^\"%s^\";wait;writeid\n", GETPLAYERUSERID(target->edict()), "Bạn đã bị quản trị viên cấm vào phòng",GETPLAYERAUTHID(target->edict())));
        }

        void LogAndPrintAdmin(CBasePlayer *adminid, const std::string &action, const std::string &reason, const std::string &targetname = "")
        {
            std::string adminname = GetPlayerName(adminid);
            if (targetname.empty())
            {
                PrintToChatAll(" ^3[CSMoE VN] ^7 Quản trị viên ^2" + adminname + " ^7đã thực hiện ^2" + action + " ^7(Lý do: " + reason + ")");
                UTIL_LogPrintf("%s performed %s (reason: %s)", adminname.c_str(), action.c_str(), reason.c_str());
            }
            else
            {
                PrintToChatAll(" ^3[CSMoE VN] ^7 Quản trị viên ^2" + adminname + " ^7đã ^2" + action + " ^7người chơi ^2" + targetname + " ^7(Lý do: " + reason + ")");
                UTIL_LogPrintf("%s performed %s on %s (reason: %s)", adminname.c_str(), action.c_str(), targetname.c_str(), reason.c_str());
            }

        }

        void DelayedChangeLevel(std::string map)
        {
            CHANGE_LEVEL(map.c_str(), NULL);
        }

        template<class InputIter, class CallbackFn = void(*)()>
        void ShowActionReasonMenu(CBasePlayer *adminid, const std::string& szAction, InputIter reasonsfirst, InputIter reasonslast, CallbackFn&& fnAction, const std::string& szTarget = "")
        {
            static_assert(std::is_invocable<CallbackFn>::value);
            ImMenu(adminid, [szAction, fnAction, reasonsfirst, reasonslast, szTarget](auto context, CBasePlayer *adminid) {
                context.begin("Menu Quản Trị / Admin\n"
                              "Chọn lý do cho: " + szAction);

                std::for_each(reasonsfirst, reasonslast, [&](auto &&reason){
                    if (context.item(reason, reason))
                    {
                        fnAction();
                        LogAndPrintAdmin(adminid, szAction, reason, szTarget);
                    }
                });

                context.end(adminid);
            });
        }

        template<class CallbackFn = void(*)(CBasePlayer * target), class FilterFn = bool(*)(CBasePlayer *target)>
        void ShowSelectTargetPlayerMenu(CBasePlayer *adminid, const std::string& szAction, CallbackFn&& fnAction, FilterFn&& fnFilter = [](CBasePlayer *) { return true;  })
        {
            static_assert(std::is_invocable<CallbackFn, CBasePlayer *>::value);
            ImMenu(adminid, [szAction, fnAction, fnFilter](auto &&context, CBasePlayer *adminid){
                context.begin("Menu Quản Trị / Admin\n"
                              "Chọn người chơi để: " + szAction);
                for(auto target : moe::range::PlayersList())
                {
                    std::string targetname = GetPlayerName(target);
                    if (!fnFilter(target))
                        context.disabled();
                    if(context.item(targetname, targetname))
                    {
                        EntityHandle<CBasePlayer> weakPlayer(target);
                        ShowActionReasonMenu(adminid, szAction,
                                             std::begin(g_szReasonForPunishPlayer), std::end(g_szReasonForPunishPlayer),
                                             [fnAction, weakPlayer](){ if(weakPlayer) fnAction(weakPlayer); },
                                             targetname
                        );
                    }
                }
                context.end(adminid);
            });
        }

        template<class CallbackFn = void(*)(std::string map)>
        void ShowSelectMapMenu(CBasePlayer *adminid, const std::string &szAction, CallbackFn &&fnAction)
        {
            static_assert(std::is_invocable<CallbackFn, std::string>::value);
            ImMenu(adminid, [szAction, fnAction](auto context, CBasePlayer *adminid) {
                context.begin("Menu Quản Trị / Admin\n"
                              "Chọn bản đồ cho: " + szAction);

                for(const auto &[map, i] : g_pGameRules->m_vecVoteMaps)
                {
                    if(context.item(map, map))
                    {
                        ShowActionReasonMenu(adminid, szAction + "(" + map + ")", std::begin(g_szReasonForMap), std::end(g_szReasonForMap), std::bind(fnAction, map));
                    }
                }
                context.end(adminid);
            });
        }

        void EveryoneRTV()
        {
            SV_Start_VoteMaps();
        }

        void RestartGame()
        {
            SERVER_COMMAND("sv_restart 1\n");
        }

        template<class CallbackFn = void(*)(int amount)>
        void ShowSelectAmountMenu(CBasePlayer *adminid, const std::string& szAction, CallbackFn&& fnAction, const std::string& szQuantifier = "cái")
        {
            ImMenu(adminid, [szAction, fnAction, szQuantifier](auto context, CBasePlayer *adminid) {
                context.begin("Menu Quản Trị / Admin\n"
                              "Chọn số lượng cho " + szAction + " (đơn vị: " + szQuantifier + ")");

                for (int amount : { 1, 5, 10, 20, 50, 100})
                {
                    if (context.item(std::to_string(amount), std::to_string(amount) + " " + szQuantifier))
                        fnAction(amount);
                }

                context.end(adminid);
            });
        }

        void ShowGiveWeaponMenu(CBasePlayer *adminid)
        {
            ImMenu(adminid, [](auto context, CBasePlayer *adminid) {
                context.begin("Menu Quản Trị / Admin\n"
                              "Chọn vũ khí muốn phát");
                for (const MoEWeaponBuyInfo_s &ii : g_MoEWeaponBuyInfo)
                {
                    if (context.item(ii.pszClassName, ii.pszDisplayName))
                    {
                        ShowSelectTargetPlayerMenu(adminid, std::string() + "Phát vũ khí (" + ii.pszDisplayName + ")", [ii](CBasePlayer *player) {
                            if(player && player->IsAlive())
                            {
                                switch (ii.iSlot) {
                                case PRIMARY_WEAPON_SLOT:
                                    DropPrimary(player);
                                    break;
                                case PISTOL_SLOT:
                                    DropSecondary(player);
                                    break;
                                case KNIFE_SLOT:             
                                    player->RemovePlayerItem(player->m_rgpPlayerItems[KNIFE_SLOT]);
                                    player->m_iKnifeID = AliasToKnifeType(ii.pszClassName);                  
                                    break;
                                case GRENADE_SLOT:
                                    player->m_iGrenadeID = AliasToGrenadeType(ii.pszClassName);
                                    break;
                                default:
                                    break;
                                }
                                player->GiveNamedItem(ii.pszClassName);
                            }
                        });
                    }
                }
                context.end(adminid);
            });
        }

        bool IsAdmin(CBasePlayer *adminid)
        {
            return true;
        }

        void ShowAdminMenu(CBasePlayer *adminid)
        {
            if(!IsAdmin(adminid))
            {
                PrintToChat(adminid, " ^3[CSMoE VN] ^7 Bạn không có quyền quản trị viên.");
                return;
            }

            ImMenu(adminid, [](auto context, CBasePlayer *adminid){
                context.begin("Menu Quản Trị / Admin");
                    if (context.item("warn", "Cảnh cáo"))
                        ShowSelectTargetPlayerMenu(adminid, "Cảnh cáo", [](CBasePlayer * target) { return true; });
                    if (context.item("kill", "Tiêu diệt"))
                        ShowSelectTargetPlayerMenu(adminid, "Tiêu diệt", [](CBasePlayer * target) { return ClientKill(target->edict()), true; });
                    if (context.item("kick", "Đuổi khỏi phòng"))
                        ShowSelectTargetPlayerMenu(adminid, "Đuổi khỏi phòng", [](CBasePlayer * target) { return KickAndBan(target, 30), true; });
                    if (context.item("respawn", "Hồi sinh"))
                        ShowSelectTargetPlayerMenu(adminid, "Hồi sinh", [](CBasePlayer * target) { return target->RoundRespawn(), true; });
                    if (context.item("teamct", "Chuyển sang CT"))
                        ShowSelectTargetPlayerMenu(adminid, "Chuyển sang CT", [](CBasePlayer *target) {
                            target->pev->team = CT;
                            target->m_iTeam = CT;
                            TeamChangeUpdate(target, target->m_iTeam);
                            return true;
                        }, [adminid](CBasePlayer *target) { return target->m_iTeam != CT; });
                    if (context.item("teamt", "Chuyển sang TR"))
                        ShowSelectTargetPlayerMenu(adminid, "Chuyển sang TR", [](CBasePlayer *target) {
                            target->pev->team = TERRORIST;
                            target->m_iTeam = TERRORIST;
                            TeamChangeUpdate(target, target->m_iTeam);
                            return true;
                        }, [adminid](CBasePlayer *target) { return target->m_iTeam != TERRORIST; });

                    if (context.item("teamspec", "Chuyển thành Khán giả"))
                        ShowSelectTargetPlayerMenu(adminid, "Chuyển thành Khán giả", [](CBasePlayer * target) {
                            ClientKill(target->edict());
                            target->pev->team = SPECTATOR;
                            target->m_iTeam = SPECTATOR;
                            TeamChangeUpdate(target, target->m_iTeam);
                            return true;
                        }, [](CBasePlayer *target) { return target->m_iTeam != SPECTATOR; });

                    if (context.item("everyone_rtv", "Mở bỏ phiếu đổi bản đồ (RTV)"))
                        ShowActionReasonMenu(adminid, "Mở bỏ phiếu đổi bản đồ (RTV)", std::begin(g_szReasonForMap), std::end(g_szReasonForMap), EveryoneRTV);
                    if (context.item("restart", "Khởi động lại trận đấu"))
                        ShowActionReasonMenu(adminid, "Khởi động lại trận đấu", std::begin(g_szReasonForMap), std::end(g_szReasonForMap), RestartGame);
                    if (context.item("terminate", "Kết thúc vòng đấu"))
                        ShowActionReasonMenu(adminid, "Kết thúc vòng đấu", std::begin(g_szReasonForMap), std::end(g_szReasonForMap), [] { g_pGameRules->TerminateRound(6.0s, WINSTATUS_DRAW); });
                    if (context.item("changelevel", "Đổi bản đồ ngay"))
                        ShowSelectMapMenu(adminid, "Đổi bản đồ ngay", DelayedChangeLevel);

                    if (context.item("give_wpn", "Phát vũ khí"))
                        ShowGiveWeaponMenu(adminid);
                    if (context.item("give_ammo", "Phát đạn"))
                        ShowSelectTargetPlayerMenu(adminid, "Phát đạn", [](CBasePlayer * target) {
                            for (auto iSlot : { PRIMARY_WEAPON_SLOT, PISTOL_SLOT, KNIFE_SLOT })
                                target->m_pModStrategy->GiveSlotAmmo(target, iSlot);
                            return true;
                        });
                    if (context.item("give_default_weapon", "Phát lại vũ khí mặc định"))
                        ShowSelectTargetPlayerMenu(adminid, "Phát lại vũ khí mặc định", [](CBasePlayer * target) {
                            target->GiveDefaultItems();
                            return true;
                        });
                    if (context.item("disarm", "Tước vũ khí"))
                        ShowSelectTargetPlayerMenu(adminid, "Tước vũ khí", [](CBasePlayer *target) { return target->RemoveAllItems(false), true; });
                context.end(adminid);
            });
        }
    }
}