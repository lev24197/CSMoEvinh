/*
zbz_skill.cpp - CSMoE Client HUD : elements for Zombie Skills
Copyright (C) 2019 Moemod Yanase

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.
*/

#include "hud.h"
#include "cl_util.h"
#include "draw_util.h"
#include "triangleapi.h"

#include "zbz.h"
#include "zbz_skill_info.h"

#include <set>

namespace cl {

	vec3_t g_ColorActive = { 0.74, 0.87, 0.5 };
	vec3_t g_ColorInactive = { 0.67, 0.65, 0.62 };
	const byte g_SkillIndexColor[3][3] = { {153,204,51},{137,207,240},{255,99,71} };

	std::vector<UniqueTexture> m_iSkillIcon(600 + 1);

	const std::map<ZombieZSkillSkillId, std::tuple<ZombieZSkillType, const char*, const char*, int>> g_SkillList = {
		{Skill_BulletDamage, {TYPE_HUMAN, "Đạn xuyên giáp" , "Tăng sát thương bắn của vũ khí." ,34}},
		{Skill_Critical, {TYPE_HUMAN, "Chí mạng" , "Tỉ lệ thấp kích hoạt đòn chí mạng." ,33}},
		{Skill_KnifeMaster, {TYPE_HUMAN, "Bậc thầy cận chiến" , "Tăng sức tấn công khi dùng vũ khí cận chiến." ,1}},
		{Skill_DoubleJump, {TYPE_GENERAL, "Nhảy đôi" , "Có thể nhảy thêm một lần nữa trên không." ,12}},
		{Skill_Health, {TYPE_GENERAL, "Tăng sinh lực" , "Tăng lượng máu tối đa." ,17}},
		{Skill_BombBackpack, {TYPE_HUMAN, "Ba lô lựu đạn" , "Tự động tạo lựu đạn theo chu kỳ." ,31}},
		{Skill_ExplodeBullet, {TYPE_HUMAN, "Đạn nổ" , "Có tỉ lệ gây nổ khi bắn trúng." ,13}},
		{Skill_Speed, {TYPE_GENERAL, "Báo săn" , "Tăng tốc độ di chuyển." ,5}},
		{Skill_Icarus, {TYPE_GENERAL, "Icarus" , "Có thể lượn trên không trong thời gian ngắn." ,40}},
		{Skill_Fanatic, {TYPE_GENERAL, "Cuồng nhiệt" , "Mạnh hơn thông qua chiến đấu và phối hợp." ,26}},
		{Skill_HeroicPresence, {TYPE_GENERAL, "Khí chất anh hùng" , "Tăng cao tỉ lệ được chọn làm Anh Hùng." ,25}},
		{Skill_AmmoReserves, {TYPE_HUMAN, "Bổ sung đạn dự trữ", "Có thể mang theo nhiều đạn hơn." ,2}},
		{Skill_RapidReloader, {TYPE_HUMAN, "Nạp đạn siêu tốc", "Tăng tốc độ nạp đạn." ,3}},
		{Skill_StealthReloader, {TYPE_HUMAN, "Tàng hình nạp đạn", "Cơ thể trở nên trong suốt khi nạp đạn." ,4}},
		{Skill_FocusedBreakthrough, {TYPE_HUMAN, "Đột kích chính diện", "Tăng sức chiến đấu khi tiến tới bằng súng trường." ,8}},
		{Skill_Booster, {TYPE_HUMAN, "Tăng tốc xung phong", "Định kỳ tăng tốc khi trang bị tiểu liên SMG." ,9}},
		{Skill_AmmoCreation, {TYPE_HUMAN, "Mở rộng băng đạn", "Có tỉ lệ nạp thêm nhiều đạn hơn khi thay băng." ,10}},
		{Skill_IncendiaryAmmo, {TYPE_HUMAN, "Đạn thiêu đốt", "Súng ngắm bắn trúng sẽ khiến kẻ địch bốc cháy." ,16}},
		{Skill_Marksman, {TYPE_HUMAN, "Xạ thủ thần sầu", "Tăng mạnh độ chính xác của súng ngắm." ,23}},
		{Skill_SixthSense, {TYPE_HUMAN, "Giác quan thứ 6", "Cảm nhận được sự xuất hiện của Zombie Chúa." ,24}},
		{Skill_Specialist, {TYPE_HUMAN, "Chuyên gia sinh tồn", "Kích hoạt kỹ năng đặc biệt của con người." ,27}},
		{Skill_DropZone, {TYPE_HUMAN, "Ép rơi thang", "Khiến kẻ địch đang leo thang bị rơi xuống." ,28}},
		{Skill_VaccinationBlaster, {TYPE_HUMAN, "Lựu đạn vắc-xin", "Biến bom khói thành lựu đạn vắc-xin diệt Zombie." ,30}},
		{Skill_SupportBombardment, {TYPE_HUMAN, "Chi viện oanh tạc", "Lựu đạn nổ có tỉ lệ thấp gọi pháo kích." ,32}},
		{Skill_RapidFireAmmo, {TYPE_HUMAN, "Lựu đạn liên hoàn", "Tự động thêm lượt ném khi dùng lựu đạn." ,35}},
		{Skill_Fireball, {TYPE_HUMAN, "Cầu lửa", "Bắn ra cầu lửa khi khai hỏa bằng súng ngắm." ,37}},
		{Skill_FrostBlaster, {TYPE_HUMAN, "Lựu đạn băng giá", "Biến bom choáng thành bom đóng băng kẻ địch." ,39}},
		{Skill_GeneBooster, {TYPE_ZOMBIE, "Cường hóa gen", "Khi bị lây nhiễm sẽ tiến hóa thành Zombie Chúa." ,14}},
		{Skill_EnduranceHave, {TYPE_ZOMBIE, "Kiên cường", "Tỉ lệ thấp bỏ qua hiệu ứng khựng và đẩy lùi." ,15}},
		{Skill_ContactInfection, {TYPE_ZOMBIE, "Lây nhiễm tiếp xúc", "Chạm vào cơ thể con người sẽ gây lây nhiễm." ,18}},
		{Skill_Resucitation, {TYPE_ZOMBIE, "Hồi sinh", "Nhận được khả năng hồi sinh." ,19}},
		{Skill_SteelBody, {TYPE_ZOMBIE, "Giáp sắt", "Tăng cường khả năng phòng thủ." ,20}},
		{Skill_SpeedyCrouch, {TYPE_ZOMBIE, "Lướt thấp", "Tăng tốc độ khi ngồi di chuyển." ,21}},
		{Skill_SteelHead, {TYPE_ZOMBIE, "Mũ sắt", "Giảm sát thương chí mạng nhận vào." ,22}},
		{Skill_Adaptability, {TYPE_ZOMBIE, "Thích nghi", "Có thể đổi chủng loại Zombie bất cứ lúc nào." ,29}},
		{Skill_ExplosiveReaction, {TYPE_ZOMBIE, "Bom đầu lâu phản kích", "Tạo ra bom Zombie khi chịu sát thương." ,36}},
		{Skill_ArmonedAdvance, {TYPE_ZOMBIE, "Voi ma mút", "Tăng phòng thủ khi di chuyển chậm." ,38}},
		{Skill_BombEnhacement, {TYPE_ZOMBIE, "Cường hóa bom Zombie", "Tăng sức mạnh của bom đầu lâu Zombie." ,46}},
		{Skill_ClawEnhacement, {TYPE_ZOMBIE, "Vuốt hợp kim", "Tăng tầm đánh của Zombie." ,47}},
		{Skill_SteelSkin, {TYPE_ZOMBIE, "Giáp phản đạn", "Có tỉ lệ miễn nhiễm sát thương khi bị bắn." ,49}},
		{Skill_Kangaroo, {TYPE_GENERAL, "Kangaroo", "Tăng lực nhảy cao." ,6}},
		{Skill_HuntierInstinct, {TYPE_GENERAL, "Bản năng săn mồi", "Định kỳ đánh dấu mục tiêu kẻ địch xung quanh." ,11}},
		{Skill_MoneyGrubber, {TYPE_GENERAL, "Nhà tài phiệt", "Nhận thêm nhiều tiền $ khi bắt đầu vòng đấu." ,0}},
		{Skill_SkillEvolution, {TYPE_ZOMBIE, "Giảm hồi chiêu", "Giảm thời gian hồi kỹ năng của Zombie." ,48}},
		{Skill_LifePlunder, {TYPE_ZOMBIE, "Lây nhiễm hồi máu", "Hồi máu cho Zombie xung quanh khi lây nhiễm." ,45}},
		{Skill_Craftsmanship, {TYPE_HUMAN, "Thông thạo vũ khí", "Mua liên tiếp cùng một súng sẽ tăng sát thương." ,44}},
		{Skill_PurchasingPower, {TYPE_HUMAN, "Sức mạnh đồng tiền", "Càng nhiều tiền $, sát thương vũ khí càng cao." ,43}},
		{Skill_Elite, {TYPE_HUMAN, "Tinh nhuệ thiểu số", "Càng ít người sống sót, càng tăng sát thương và tốc độ." ,42}},
		{Skill_PenetratingRounds, {TYPE_HUMAN, "Đạn Uranium", "Tăng khả năng xuyên tường của đạn." ,41}},
		{Skill_Revenge, {TYPE_ZOMBIE, "Ném bom báo thù", "Khi Zombie chết sẽ ném bom đầu lâu về phía trước." ,52}},
		{Skill_ZombieBombGiveaway, {TYPE_ZOMBIE, "Sinh sản bom Zombie", "Tự động tạo bom đầu lâu định kỳ." ,51}},
		{Skill_Intellectual, {TYPE_GENERAL, "Học giả tiến hóa", "Hạ Zombie hoặc lây nhiễm cũng tăng cấp tiến hóa." ,50}},
		{Skill_BombDefense, {TYPE_HUMAN, "Khiên chống bom", "Giảm sát thương và lực đẩy từ bom Zombie." ,53}},
		{Skill_SupplyContamination, {TYPE_ZOMBIE, "Bẫy hòm tiếp tế", "Đặt 1 quả bom Zombie trong hòm tiếp tế." ,55}},
		{Skill_PainfulMemories, {TYPE_ZOMBIE, "Ký ức đau thương", "Giảm sát thương từ kẻ địch từng hạ gục mình." ,54}},
		{Skill_Mutant, {TYPE_ZOMBIE, "Dung hợp", "Nhận thêm kỹ năng Zombie bổ sung." ,56}},
		{Skill_FuriouslyFast, {TYPE_ZOMBIE, "Chạy trốn cuồng nộ", "Tăng tốc độ di chuyển khi máu xuống thấp." ,57}},
		{Skill_Liberator, {TYPE_ZOMBIE, "Cuồng chiến sĩ", "Tăng sức mạnh sau khi hạ gục mục tiêu con người." ,60}},
		{Skill_AggressiveInvestment, {TYPE_ZOMBIE, "Đầu tư mạo hiểm", "Nhận tiền thưởng $ khi hạ gục mục tiêu con người." ,64}},
		{Skill_PoisonousCloud, {TYPE_ZOMBIE, "Vùng đất ô nhiễm", "Tạo vùng độc khi Zombie bị hạ gục." ,65}},
		{Skill_HookBomb, {TYPE_ZOMBIE, "Bom móc kéo", "Kéo mục tiêu lại gần khi bom Zombie gây sát thương." ,68}},
		{Skill_Fetch, {TYPE_ZOMBIE, "Chó săn Zombie", "Triệu hồi 1 chó săn Zombie khi bom gây sát thương." ,66}},
		{Skill_Darkness, {TYPE_ZOMBIE, "Bóng đêm", "Có tỉ lệ hóa thành Zombie biến dị." ,71}},
		{Skill_QuickChange, {TYPE_HUMAN, "Đổi súng thần tốc", "Tăng tốc độ chuyển đổi vũ khí." ,59}},
		{Skill_NetRound, {TYPE_HUMAN, "Lưới năng lượng", "Tỉ lệ thấp tự động bắn lưới năng lượng khi tấn công." ,63}},
		{Skill_EmergencyEscape, {TYPE_HUMAN, "Ghế phóng khẩn cấp", "Thoát hiểm khi sắp bị Zombie hạ gục." ,67}},
		{Skill_GlassCannon, {TYPE_HUMAN, "Pháo thủy tinh", "Tăng mạnh sát thương nhưng cũng nhận nhiều sát thương hơn." ,69}},
		{Skill_DoubleImpact, {TYPE_HUMAN, "Nhân đôi sát thương", "Tỉ lệ thấp lặp lại cùng lượng sát thương khi bắn trúng." ,62}},
		{Skill_BusyLife, {TYPE_HUMAN, "Bận rộn", "Tăng sát thương khi không thể dùng kỹ năng." ,70}},
		{Skill_EarlyAdopter, {TYPE_GENERAL, "Người tiên phong", "Giảm 1 cấp yêu cầu mở khóa mọi vũ khí." ,61}},
		{Skill_DiscountCoupon, {TYPE_GENERAL, "Phiếu giảm giá", "Được giảm giá khi mua sắm bằng tiền $." ,58}},
		{Skill_RapidReloaderII, {TYPE_HUMAN, "Nạp đạn siêu tốc II", "Tăng tốc độ nạp đạn vượt trội." ,3}},

		{Skill_ZombieS, {TYPE_ZOMBIE, "Siêu việt sinh hóa", "Chịu đủ sát thương sẽ tiến hóa ngẫu nhiên thành Zombie đặc biệt." ,501}},
		{Skill_GhostHunter, {TYPE_HUMAN, "Thợ săn bóng ma", "Có thể biến thân thành Thợ Săn khi còn dưới 6 người." ,502}},
		//{Skill_ZombiBombGiveaway, {TYPE_ZOMBIE, "Sinh sản bom Zombie", "Tự động tạo bom đầu lâu định kỳ" ,503}},
		{Skill_SwordMaster, {TYPE_HUMAN, "Kiếm thánh", "Kích hoạt chí mạng cho vũ khí cận chiến." ,503}},
		{Skill_Knife2X, {TYPE_HUMAN, "Lưỡi đao đồ sát", "Kích hoạt giúp nhân đôi sát thương cận chiến (x2)." ,504}},
		{Skill_GoldClip, {TYPE_HUMAN, "Băng đạn vàng", "Tự động nạp đầy đạn sau 8s - (vòng * 0.5s, tối thiểu 3s) cho súng chính/phụ." ,505}},
		{Skill_Penetration, {TYPE_GENERAL, "Bản năng thoát thân", "Có thể đi xuyên qua đồng đội khi di chuyển." ,506}},
		{Skill_StableGrip, {TYPE_HUMAN, "Tay cầm ổn định", "Tỉ lệ miễn nhiễm choáng của Thợ Săn Ác Quỷ (50% + vòng * 3%)." ,507}},

	};

	inline void LoadSkillIcon(int iSkillIndex)
	{
		if (m_iSkillIcon.at(iSkillIndex) == nullptr)
		{
			char iSkillFormat[128]{};
			if ((int)iSkillIndex < 9)
			{
				if ((int)iSkillIndex)
					sprintf(iSkillFormat, "resource/zombiez/zombie3z_mutation_id_00%d", (int)iSkillIndex);
				else
					sprintf(iSkillFormat, "resource/zombiez/zombie3z_mutation_id_000");
			}
			else
			{
				if ((int)iSkillIndex < 100)
					sprintf(iSkillFormat, "resource/zombiez/zombie3z_mutation_id_0%d", (int)iSkillIndex);
				else
					sprintf(iSkillFormat, "resource/zombiez/zombie3z_mutation_id_%d", (int)iSkillIndex);
			}

			//std::vector
			if (iSkillFormat)
			{
				// Load texture
				m_iSkillIcon.insert(m_iSkillIcon.begin() + (int)iSkillIndex, R_LoadTextureUnique(iSkillFormat));
				char SzMsg[128]; sprintf(SzMsg, "Load Image: %s\n", iSkillFormat);
				gEngfuncs.pfnConsolePrint(SzMsg);
			}
		}
	}
	// Free texture
	inline void FreeSkillIcon(int iSkillIndex)
	{
		if (m_iSkillIcon.at(iSkillIndex) != nullptr)
		{
			m_iSkillIcon.at(iSkillIndex) = nullptr;
			m_iSkillIcon.erase(m_iSkillIcon.begin() + (int)iSkillIndex);
			char SzMsg[128]; sprintf(SzMsg, "Free Image: resource/zombiez/zombie3z_mutation_id_%d.tga\n", iSkillIndex);
			gEngfuncs.pfnConsolePrint(SzMsg);
		}
	}
	void CHudZBZ_Skill::ZBZ_DrawHudText(char* szHudText, int x, int y, byte r, byte g, byte b, float scale, bool drawing)
	{
		DrawUtils::DrawHudString(x, y, ScreenWidth, szHudText, r, g, b, scale, drawing);
	}
	void CHudZBZ_Skill::ZBZ_PlayAlarmAnim(ZombieZSkillType iSkillType)
	{
		static float m_flLastFrameTime = 0.0;
		static int m_iAniSpriteFrame = 0;

		int iWidth = ScreenWidth;
		int iHeight = ScreenHeight;


		int iX = 0.0f;
		int iY = 0.0f;

		gEngfuncs.pTriAPI->RenderMode(kRenderTransAdd);

		gEngfuncs.pTriAPI->SpriteTexture(m_pModelAlarmAni[iSkillType], m_iAniSpriteFrame);
		gEngfuncs.pTriAPI->Begin(TRI_QUADS);

		gEngfuncs.pTriAPI->TexCoord2f(0, 1);
		gEngfuncs.pTriAPI->Vertex3f(iX * gEngfuncs.pfnGetCvarFloat("hud_scale"), (iY + iHeight) * gEngfuncs.pfnGetCvarFloat("hud_scale"), 0);

		gEngfuncs.pTriAPI->TexCoord2f(1, 1);
		gEngfuncs.pTriAPI->Vertex3f((iX + iWidth) * gEngfuncs.pfnGetCvarFloat("hud_scale"), (iY + iHeight) * gEngfuncs.pfnGetCvarFloat("hud_scale"), 0);

		gEngfuncs.pTriAPI->TexCoord2f(1, 0);
		gEngfuncs.pTriAPI->Vertex3f((iX + iWidth) * gEngfuncs.pfnGetCvarFloat("hud_scale"), iY * gEngfuncs.pfnGetCvarFloat("hud_scale"), 0);

		gEngfuncs.pTriAPI->TexCoord2f(0, 0);
		gEngfuncs.pTriAPI->Vertex3f(iX * gEngfuncs.pfnGetCvarFloat("hud_scale"), iY * gEngfuncs.pfnGetCvarFloat("hud_scale"), 0);

		gEngfuncs.pTriAPI->End();

		if (1.0 / (25.0 * 1.0) <= gHUD.m_flTime - m_flLastFrameTime)
		{
			m_iAniSpriteFrame++;
			m_flLastFrameTime = gHUD.m_flTime;
		}

		if (m_iAniSpriteFrame > 14)
		{
			m_iAniSpriteFrame = 0;
		}
	}


CHudZBZ_Skill::CHudZBZ_Skill(void)
{
	m_iLevel = m_iExp = 0;
}

int CHudZBZ_Skill::VidInit(void)
{
	m_iVKeyButton = R_LoadTextureUnique("resource/zombiez/zmode_vkey");
	m_iLevelBarBg = R_LoadTextureUnique("resource/zombiez/zmode_level_bar_bg");
	m_iLevelBar = R_LoadTextureUnique("resource/zombiez/zmode_level_bar");
	m_iLevelBg = R_LoadTextureUnique("resource/zombiez/zmode_level_bg");

	m_iSkillPointIcon = R_LoadTextureUnique("resource/zombiez/zmode_level_bg");
	m_iMutation = R_LoadTextureUnique("resource/zombiez/zmode_mutation");

	m_iAlarmBg[0] = R_LoadTextureUnique("resource/zombiez/zmode_alarm_bg_left");
	m_iAlarmBg[1] = R_LoadTextureUnique("resource/zombiez/zmode_alarm_bg_right");
	m_iAlarmBg[2] = R_LoadTextureUnique("resource/zombiez/zmode_alarm_bg_center");
	m_iAlarmTypeBg[TYPE_GENERAL] = R_LoadTextureUnique("resource/zombiez/zmode_alarm_bg_common");
	m_iAlarmTypeBg[TYPE_HUMAN] = R_LoadTextureUnique("resource/zombiez/zmode_alarm_bg_human");
	m_iAlarmTypeBg[TYPE_ZOMBIE] = R_LoadTextureUnique("resource/zombiez/zmode_alarm_bg_zombie");


	//if (!m_iSlash_Center)
	//	m_iSlash_Center = R_LoadTextureShared("resource/hud/hud_sb_num_center_slash");

	m_hSprite_Slash.SetSpriteByName("zbz_slash");

	m_iFirstReleaseBg = R_LoadTextureUnique("resource/zombiez/first_release_bg");

	m_iAlarmAni[0] = SPR_Load("sprites/zmode_alarm_common_ani.spr");
	m_pModelAlarmAni[0] = (struct model_s*)gEngfuncs.GetSpritePointer(m_iAlarmAni[0]);
	m_iAlarmAni[1] = SPR_Load("sprites/zmode_alarm_human_ani.spr");
	m_pModelAlarmAni[1] = (struct model_s*)gEngfuncs.GetSpritePointer(m_iAlarmAni[1]);
	m_iAlarmAni[2] = SPR_Load("sprites/zmode_alarm_zombie_ani.spr");
	m_pModelAlarmAni[2] = (struct model_s*)gEngfuncs.GetSpritePointer(m_iAlarmAni[2]);


	return 1;
}

void CHudZBZ_Skill::Reset(void)
{
}

#if 0
// Legacy g_SkillList_Old removed during Vietnamese localization
#endif
int CHudZBZ_Skill::Draw(float time)
{
	if (!gHUD.m_pCvarDraw->value)
		return 0;

	if (gHUD.m_iIntermission || gEngfuncs.IsSpectateOnly())
		return 0;

	if (g_iUser1)
		return 0;

	if (!(gHUD.m_iWeaponBits & (1 << (WEAPON_SUIT))))
		return 0;

	int idx = gEngfuncs.GetLocalPlayer()->index;
	int y = ScreenHeight * 0.75f;

	static char text[128];

	//key button
	if (m_iSkillPoints)
	{
		const int iVKeyWidth = m_iVKeyButton->w();
		const int iVKeyHeight = m_iVKeyButton->h();

		sprintf(text, "Bắt đầu tiến hóa");
		DrawUtils::SetConsoleTextColor(g_ColorActive[0], g_ColorActive[1], g_ColorActive[2]);
		int len = DrawUtils::ConsoleStringLen(text);
		DrawUtils::DrawConsoleString((ScreenWidth / 2 - len / 2) + 10, y + iVKeyHeight / 2, text);

		m_iVKeyButton->Draw2DQuadScaled((ScreenWidth - iVKeyWidth) / 2, y - iVKeyHeight / 2, (ScreenWidth - iVKeyWidth) / 2 + iVKeyWidth, y - iVKeyHeight / 2 + iVKeyHeight);

		iSprRectLen = m_iMutation->w();

		int iMutationX = m_iLevelBg->w() + iSprRectLen + 2;
		int iMutationY = ScreenHeight - m_iLevelBg->h() * 5;

		SPR_Set(m_hSprite_Slash.spr, g_SkillIndexColor[0][0], g_SkillIndexColor[0][1], g_SkillIndexColor[0][2]);

		//New CSO HUD?
		if (gHUD.m_hudstyle->value == 2)
		{
			m_iMutation->Draw2DQuadScaled(iMutationX, iMutationY, iMutationX + iSprRectLen, iMutationY + m_iMutation->h(), 0.0f, 0.0f, 1.0f, 1.0f, g_SkillIndexColor[0][0], g_SkillIndexColor[0][1], g_SkillIndexColor[0][2]);

			iMutationX += 18 * 2 + 2;

			SPR_DrawAdditive(0, (iMutationX + iSprRectLen), iMutationY, &m_hSprite_Slash.rect);
		}
		//CSGO / Classic HUD
		else
		{
			iMutationY += m_iLevelBg->h() * 2;
			m_iMutation->Draw2DQuadScaled(iMutationX, iMutationY, iMutationX + iSprRectLen, iMutationY + m_iMutation->h(), 0.0f, 0.0f, 1.0f, 1.0f, g_SkillIndexColor[0][0], g_SkillIndexColor[0][1], g_SkillIndexColor[0][2]);
			iMutationX += 18 * 2 + 2;

			SPR_DrawAdditive(0, (iMutationX + iSprRectLen), iMutationY, &m_hSprite_Slash.rect);
		}

		iMutationX -= 18 * 2;

		auto iCurrentPoints = m_iSkillPoints;
		char szCurrentSkills[16]; sprintf(szCurrentSkills, "%zd", m_SkillList.size());
		auto iCurrentLevel = std::atoi(szCurrentSkills) + iCurrentPoints;
		const int Darkcolor[3] = { 46,139,87 };

		iMutationX += iSprRectLen;
		if (iCurrentPoints && iCurrentPoints < 10)
		{
			DrawUtils::DrawNEWHudNumber(0, iMutationX, iMutationY + 5, 0, Darkcolor[0], Darkcolor[1], Darkcolor[2], 200, TRUE, 1);
			iMutationX += 18;
			DrawUtils::DrawNEWHudNumber(0, iMutationX, iMutationY + 5, iCurrentPoints, g_SkillIndexColor[0][0], g_SkillIndexColor[0][1], g_SkillIndexColor[0][2], 255, FALSE, 1);
			iMutationX += 18;
		}
		else
		{
			DrawUtils::DrawNEWHudNumber(0, iMutationX, iMutationY + 5, iCurrentPoints, g_SkillIndexColor[0][0], g_SkillIndexColor[0][1], g_SkillIndexColor[0][2], 255, TRUE, 2);
			iMutationX += 18 * 2;
		}

		iMutationX += iSprRectLen * 0.5f;

		iMutationX += 4;

		if (iCurrentLevel < 10)
		{
			DrawUtils::DrawNEWHudNumber(0, iMutationX, iMutationY + 5, 0, Darkcolor[0], Darkcolor[1], Darkcolor[2], 200, TRUE, 1);
			iMutationX += /*iLen - iMutationX*/18;
			DrawUtils::DrawNEWHudNumber(0, iMutationX, iMutationY + 5, iCurrentLevel, g_SkillIndexColor[0][0], g_SkillIndexColor[0][1], g_SkillIndexColor[0][2], 255, FALSE, 1);
			iMutationX += /*iLen - iMutationX*/18;
		}
		else
		{
			DrawUtils::DrawNEWHudNumber(0, iMutationX, iMutationY + 5, iCurrentLevel, g_SkillIndexColor[0][0], g_SkillIndexColor[0][1], g_SkillIndexColor[0][2], 255, TRUE, 2);
			iMutationX += /*iLen - iMutationX*/18 * 2;
		}

	}
	//LevelBar
	double BarWidth = 1.0f;
	BarWidth = (double)min(ScreenWidth, (m_iExp / ((m_iLevel + static_cast<double>(1)) * 2 * 50)) * ScreenWidth);
	m_iLevelBarBg->Draw2DQuadScaled(0, ScreenHeight - m_iLevelBar->h() - 5, ScreenWidth, ScreenHeight - 5);
	m_iLevelBar->Draw2DQuadScaled(0, ScreenHeight - m_iLevelBar->h() - 5, round(BarWidth), ScreenHeight - 5);

	m_iLevelBg->Draw2DQuadScaled(-5, ScreenHeight - m_iLevelBg->h() * 3, m_iLevelBg->w(), ScreenHeight - m_iLevelBg->h() * 2);

	//Level Details and percent
	sprintf(text, "Lv.%d ", m_iLevel);
	DrawUtils::SetConsoleTextColor(1.0f, 1.0f, 1.0f);
	DrawUtils::DrawConsoleString(m_iLevelBg->w() * 0.35f, ScreenHeight - m_iLevelBg->h() * 3 + 5, text);

	sprintf(text, "Lv.%d Exp:%d/%d", m_iLevel, m_iExp, ((m_iLevel + 1) * 2 * 50));
	DrawUtils::SetConsoleTextColor(g_ColorActive[0], g_ColorActive[1], g_ColorActive[2]);
	int len = DrawUtils::ConsoleStringLen(text);
	DrawUtils::DrawConsoleString(ScreenWidth - len - 5, y, text);
	y -= 20;

	sprintf(text, "Kỹ năng tiến hóa hiện có: %zd", m_SkillList.size());
	DrawUtils::SetConsoleTextColor(g_ColorActive[0], g_ColorActive[1], g_ColorActive[2]);
	len = DrawUtils::ConsoleStringLen(text);
	DrawUtils::DrawConsoleString(ScreenWidth - len - 5, y, text);
	y -= 40;

	for (std::set<ZombieZSkillSkillId>::iterator it = m_SkillList.begin(); it != m_SkillList.end(); ++it)
	{

		auto skill = g_SkillList.find(*it);
		if (skill == g_SkillList.end())
			continue;

		auto color = ((std::get<0>(skill->second)) == TYPE_GENERAL) || ((std::get<0>(skill->second)) == TYPE_ZOMBIE && g_PlayerExtraInfo[idx].zombie) || ((std::get<0>(skill->second)) == TYPE_HUMAN && !g_PlayerExtraInfo[idx].zombie) ? g_ColorActive : g_ColorInactive;
		DrawUtils::SetConsoleTextColor(color[0], color[1], color[2]);
		len = DrawUtils::ConsoleStringLen((std::get<1>(skill->second)));
		DrawUtils::DrawConsoleString(ScreenWidth - len - 5, y, (std::get<1>(skill->second)));
		y -= 20;

	}

	//2022/10 Added.
	//Tell Whether The UI Can be displayed?
	int iX = ScreenWidth * 0.5f;
	int iY = ScreenHeight * 0.65f;

	int iAlarmTypeBgSize[2] = { m_iAlarmTypeBg[0]->w() ,m_iAlarmTypeBg[0]->h() };
	int iAlarmSkillSize[2] = { 54,54 };

	double flTemp;
	float flMovingTime = time;
	float iOriginX = ScreenWidth + m_iAlarmBg[0]->w();

	bool ShouldShowSkillIcon = (m_iHudShowType && m_fSkillShowTime) ? true : false;
	static int iStorePreIndex = -1;
	if (ShouldShowSkillIcon)
	{
		//IF can,Find the target among all the skills.
		for (std::set<ZombieZSkillSkillId>::iterator RedirectIdList = m_SkillList.begin(); RedirectIdList != m_SkillList.end(); ++RedirectIdList)
		{
			//Redirect the skill's index and type(team type).
			auto FindSkillByIndex = g_SkillList.find(*RedirectIdList);
			

			//Invalid Skill,ignore?
			if (FindSkillByIndex == g_SkillList.end())
				continue;

			//Target is searched.
			if (FindSkillByIndex->first == m_iSkillIndex)
			{
				auto FindSkillType = (std::get<0>(FindSkillByIndex->second));
				//Default When press vKey(Ekey
				if (m_iHudShowType == 1)
				{
					if (m_fSkillShowTime < gHUD.m_flTime)
					{
						//Already At center?
						m_iHudShowType = 2;
						m_fSkillShowTime = gHUD.m_flTime + 2.0;
					}
					//移动过程中
					else
					{
						flMovingTime -= (int)flMovingTime;
						flMovingTime -= 0.001;
						flMovingTime = fabsf(flMovingTime);
						flTemp = flMovingTime + 0.001;
						flTemp *= ScreenWidth * 0.5f;


						if (iOriginX - flTemp < ScreenWidth * 0.65f)
						{
							iOriginX = ScreenWidth * 0.65f;
						}
						else iOriginX -= flTemp; ;

						int  fCurPos = 0; fCurPos = (int)iOriginX;

						//Skill Icon And Bg.
						m_iAlarmTypeBg[FindSkillType]->Draw2DQuadScaled(fCurPos - iAlarmTypeBgSize[0] / 2, iY - iAlarmTypeBgSize[1] / 2, fCurPos + iAlarmTypeBgSize[0] / 2, iY + iAlarmTypeBgSize[1] / 2);

						m_iAlarmBg[0]->Draw2DQuadScaled(fCurPos - iAlarmTypeBgSize[0] / 2 - m_iAlarmBg[0]->w() * 2, iY - m_iAlarmBg[0]->h() / 2, fCurPos - iAlarmTypeBgSize[0] / 2, iY + m_iAlarmBg[0]->h() / 2);
						m_iAlarmBg[1]->Draw2DQuadScaled(fCurPos + iAlarmTypeBgSize[0] / 2, iY - m_iAlarmBg[0]->h() / 2, fCurPos + iAlarmTypeBgSize[0] / 2 + m_iAlarmBg[1]->w() * 2, iY + m_iAlarmBg[0]->h() / 2);
						m_iAlarmBg[2]->Draw2DQuadScaled(fCurPos - iAlarmTypeBgSize[0] / 2, iY - m_iAlarmBg[0]->h() / 2, fCurPos + iAlarmTypeBgSize[0] / 2, iY + m_iAlarmBg[0]->h() / 2);

						if (iStorePreIndex != -1 && iStorePreIndex != (std::get<3>(FindSkillByIndex->second)))
						{
							FreeSkillIcon(iStorePreIndex);
						}

						auto RedirectSkill = (std::get<3>(FindSkillByIndex->second));
						LoadSkillIcon(RedirectSkill);
						iStorePreIndex = RedirectSkill;
						if (m_iSkillIcon.at(RedirectSkill))
							m_iSkillIcon.at(RedirectSkill)->Draw2DQuadScaled(fCurPos - iAlarmSkillSize[0] / 2, iY - iAlarmSkillSize[1], fCurPos + iAlarmSkillSize[0] / 2, iY, 0.0F, 0.0F, 1.0F, 1.0F, ZBZ_IfIgnoreRgbSkill(FindSkillByIndex->first) ? 255 : g_SkillIndexColor[FindSkillType][0], ZBZ_IfIgnoreRgbSkill(FindSkillByIndex->first) ? 255 : g_SkillIndexColor[FindSkillType][1], ZBZ_IfIgnoreRgbSkill(FindSkillByIndex->first) ? 255 : g_SkillIndexColor[FindSkillType][2]);
					}


				}
				else if (m_iHudShowType == 2)
				{
					if (m_fSkillShowTime < gHUD.m_flTime)
					{
						m_iHudShowType = 0;
						m_fSkillShowTime = 0.0;

					}
					else
					{
						//Default Show(All at center)
						//Skill Icon And Bg.
						m_iAlarmTypeBg[FindSkillType]->Draw2DQuadScaled(iX - iAlarmTypeBgSize[0] / 2, iY - iAlarmTypeBgSize[1] / 2, iX + iAlarmTypeBgSize[0] / 2, iY + iAlarmTypeBgSize[1] / 2);

						m_iAlarmBg[0]->Draw2DQuadScaled(iX - iAlarmTypeBgSize[0] / 2 - m_iAlarmBg[0]->w() * 2, iY - m_iAlarmBg[0]->h() / 2, iX - iAlarmTypeBgSize[0] / 2, iY + m_iAlarmBg[0]->h() / 2);
						m_iAlarmBg[1]->Draw2DQuadScaled(iX + iAlarmTypeBgSize[0] / 2, iY - m_iAlarmBg[0]->h() / 2, iX + iAlarmTypeBgSize[0] / 2 + m_iAlarmBg[1]->w() * 2, iY + m_iAlarmBg[0]->h() / 2);
						m_iAlarmBg[2]->Draw2DQuadScaled(iX - iAlarmTypeBgSize[0] / 2, iY - m_iAlarmBg[0]->h() / 2, iX + iAlarmTypeBgSize[0] / 2, iY + m_iAlarmBg[0]->h() / 2);

						auto RedirectSkill = (std::get<3>(FindSkillByIndex->second));
						if (m_iSkillIcon.at(RedirectSkill))
							m_iSkillIcon.at(RedirectSkill)->Draw2DQuadScaled(iX - iAlarmSkillSize[0] / 2, iY - iAlarmSkillSize[1], iX + iAlarmSkillSize[0] / 2, iY, 0.0F, 0.0F, 1.0F, 1.0F, ZBZ_IfIgnoreRgbSkill(FindSkillByIndex->first) ? 255 : g_SkillIndexColor[FindSkillType][0], ZBZ_IfIgnoreRgbSkill(FindSkillByIndex->first) ? 255 : g_SkillIndexColor[FindSkillType][1], ZBZ_IfIgnoreRgbSkill(FindSkillByIndex->first) ? 255 : g_SkillIndexColor[FindSkillType][2]);

						int TextX = iX; int TextY = iY;
						TextY += 10;

						char* SzSkillDes = new char[strlen(std::get<1>(FindSkillByIndex->second)) + 1];
						sprintf(SzSkillDes, "%s", std::get<1>(FindSkillByIndex->second));

						int iLenText = gHUD.m_DrawFontText.GetFontTextWide("Default", 20, gHUD.m_DeathInfo.UTF8ToUnicode(SzSkillDes));
						gHUD.m_DrawFontText.DrawFontText("Default", 20, iX - iLenText / 2, TextY, g_SkillIndexColor[FindSkillType][0], g_SkillIndexColor[FindSkillType][1], g_SkillIndexColor[FindSkillType][2], 255, gHUD.m_DeathInfo.UTF8ToUnicode(SzSkillDes));
						//ZBZ_DrawHudText(SzSkillDes, iX - DrawUtils::HudStringLen(SzSkillDes) / 4 - 2, TextY, g_SkillIndexColor[FindSkillType][0], g_SkillIndexColor[FindSkillType][1], g_SkillIndexColor[FindSkillType][2], 1.2);
						TextY += 20;

						delete[]SzSkillDes;

						SzSkillDes = new char[strlen(std::get<2>(FindSkillByIndex->second)) + 1];
						sprintf(SzSkillDes, "%s", std::get<2>(FindSkillByIndex->second));

						iLenText = gHUD.m_DrawFontText.GetFontTextWide("Default", 16, gHUD.m_DeathInfo.UTF8ToUnicode(SzSkillDes));
						gHUD.m_DrawFontText.DrawFontText("Default", 16, iX - iLenText / 2, TextY, g_SkillIndexColor[FindSkillType][0], g_SkillIndexColor[FindSkillType][1], g_SkillIndexColor[FindSkillType][2], 255, gHUD.m_DeathInfo.UTF8ToUnicode(SzSkillDes));
						//ZBZ_DrawHudText(SzSkillDes, iX - DrawUtils::HudStringLen(SzSkillDes) / 4 - 2, TextY, g_SkillIndexColor[FindSkillType][0], g_SkillIndexColor[FindSkillType][1], g_SkillIndexColor[FindSkillType][2], 0.5);

						delete[]SzSkillDes;
						//Skill Type Anim
						ZBZ_PlayAlarmAnim(FindSkillType);

					}
				}
			}
		}
	}

	
	return 1;
}

}
