/*
z4_tips.cpp - CSMoE Client HUD : Zombie 4 Tips
Copyright (C) 2021 Moemod Hyakuya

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

#include "z4.h"
#include "z4_tips.h"

namespace cl {

const char* g_szTipsText[] = {
	// RoundStart5 0 - 2
	"Phát hiện vật thể lây nhiễm, hãy cảnh giác xung quanh!",
	"Có phản ứng lây nhiễm, nguy hiểm! Nguy hiểm!",
	"Đã có người bị Zombie lây nhiễm, vào trạng thái chiến đấu!",

	// RoundStart22 3 - 5
	"Zombie bị hạ bằng kỹ năng Đánh Chính Xác sẽ không thể hồi sinh (Phím 6)",
	"Zombie xuất hiện! Bị lây nhiễm sẽ biến thành Zombie!!",
	"Dùng cú đá ngang để đẩy lùi Zombie! (Phím 5)",

	// NightBegin Human 6 - 8
	"Màn đêm sắp buông xuống, hãy cảnh giác, Zombie sắp phản công!",
	"Màn đêm đã đến! Yểm trợ lẫn nhau và canh chừng xung quanh!",
	"Màn đêm giúp Zombie trở nên bất tử!",

	// NightEnd Human 9 - 11
	"Đã bổ sung đầy đạn dược! Hãy chiến đấu hết mình!",
	"Ánh mặt trời khiến Zombie suy yếu, đừng bỏ lỡ cơ hội này!",
	"Màn đêm đã qua, đạn dược và lựu đạn đã được tiếp tế đầy đủ!",

	// FirstZombie 12 - 14
	"Ta.. là.. vật lây nhiễm.. Tấn công.. loài người!!!",
	"Zombie.. có.. kỹ năng đặc biệt! (Nhấn đúp phím W)",
	"Loài người.. là kẻ thù.. Zombie.. bất tử!",

	// NightBegin Zombie 15 - 17
	"Màn đêm.. chúng ta.. sẽ.. mạnh.. hơn nữa!",
	"Aaa.. trong màn đêm.. tràn đầy.. sức mạnh!",
	"Trong màn đêm tối, năng lượng của Zombie hồi phục nhanh hơn!",

	// NightEnd Zombie 18 - 20
	"A.. mặt trời.. xuất hiện rồi.. sức mạnh.. đang.. cạn dần...",
	"Không ổn.. mặt trời.. sắp.. mọc rồi..",
	"Aaa.. trời sắp.. sáng rồi.. không thể bỏ cuộc.."
};

CHudZ4Tips::CHudZ4Tips(void)
{
	InitHUDData();
}

void CHudZ4Tips::InitHUDData()
{
	m_iCount = -1;
}

int CHudZ4Tips::VidInit(void)
{
	return 1;
}

int CHudZ4Tips::Draw(float flTime)
{
	if (gHUD.m_iIntermission || gEngfuncs.IsSpectateOnly())
		return 0;

	int index = gEngfuncs.GetLocalPlayer()->index;
	if(g_PlayerExtraInfo[index].teamnumber != 1 && g_PlayerExtraInfo[index].teamnumber != 2)
		return 0;

	int time = flTime - gHUD.m_Timer.m_fStartTime + 1;

	bool isZombie = g_PlayerExtraInfo[index].zombie;
	if (isZombie)
	{
		/*if (time > m_iNightEnd - 10 && time <= m_iNightStart + 10)
		{
			g_CHudZB4UI.m_Retina[2].SetCanDraw(true);
			g_CHudZB4UI.m_Retina[2].SetEndTime(flTime + 9999.0);
		}

		if (time >= m_iNightStart && time <= m_iNightStart + 10)
			g_CHudZB4UI.m_Retina[2].SetColor(255, 255, 255, float(m_iNightStart + 10.0 - (m_flTimeEnd - flTime + 1.0)) / 10.0 * 255);

		if (time >= m_iNightEnd - 10 && time <= m_iNightEnd)
			g_CHudZB4UI.m_Retina[2].SetColor(255, 255, 255, float((m_flTimeEnd - flTime + 1.0) - m_iNightEnd) / 10.0 * 255 + 255);*/
	}
	else
	{
		/*g_CHudZB4UI.m_Retina[2].SetCanDraw(false);*/
	}

	if (m_iCount != time)
	{
		if (time == 1)
		{
			gHUD.m_ZB4.SetStatus(0, Z4_POWERUP, Z4_ICON_FLASH);
		}

		if (isZombie)
			gHUD.m_ZB4.SetStatus(0, Z4_POWERUP, Z4_ICON_HIDE);

		if (time == m_iNightStart)
		{
			if (!isZombie)
			{
				gHUD.m_ZB4.SetStatus(5, Z4_MIDNIGHTDOWN, Z4_ICON_FLASH);

                gHUD.m_CenterTips.Show(g_szTipsText[gEngfuncs.pfnRandomLong(6, 8)], 3, 0);
			}
			else
			{
				gHUD.m_ZB4.SetStatus(5, Z4_MIDNIGHTUP, Z4_ICON_FLASH);
				gHUD.m_ZB4.SetStatus(4, Z4_HPUP, Z4_ICON_FLASH);

                gHUD.m_CenterTips.Show(g_szTipsText[gEngfuncs.pfnRandomLong(15, 17)], 3, 1);
			}
		}

		if (time == m_iNightEnd - 1)
		{
			if (!isZombie)
			{
				gHUD.m_ZB4.SetStatus(5, Z4_MIDNIGHTDOWN, Z4_ICON_FLASH2);
			}
			else
			{
				gHUD.m_ZB4.SetStatus(5, Z4_MIDNIGHTUP, Z4_ICON_FLASH2);
				gHUD.m_ZB4.SetStatus(4, Z4_HPUP, Z4_ICON_FLASH2);
			}
		}

		if (time == m_iNightEnd - 1)
		{
			if (!isZombie)
			{
				gHUD.m_ZB4.SetStatus(5, Z4_MIDNIGHTDOWN, Z4_ICON_FLASH2);

                gHUD.m_CenterTips.Show(g_szTipsText[gEngfuncs.pfnRandomLong(9, 11)], 3, 0);
			}
			else
			{
				gHUD.m_ZB4.SetStatus(5, Z4_MIDNIGHTUP, Z4_ICON_FLASH2);
				gHUD.m_ZB4.SetStatus(4, Z4_HPUP, Z4_ICON_FLASH2);
				gHUD.m_ZB4.SetStatus(7, Z4_SPEEDDOWN, Z4_ICON_SHOW);

                gHUD.m_CenterTips.Show(g_szTipsText[gEngfuncs.pfnRandomLong(18, 20)], 3, 1);
			}
		}


		if (time == m_iNightEnd - 4 && isZombie)
		{
			gHUD.m_ZB4.SetStatus(7, Z4_SPEEDDOWN, Z4_ICON_FLASH2);
		}

		// RoundStart Tips
		if (time == 5)
		{
            gHUD.m_CenterTips.Show(g_szTipsText[gEngfuncs.pfnRandomLong(0, 2)], 3, 0);
		}

		// FirstZombie Tips
		if (time == 21)
		{
			if (!isZombie)
			{
                gHUD.m_CenterTips.Show(g_szTipsText[gEngfuncs.pfnRandomLong(3, 5)], 3, 0);
			}
			else
			{
                gHUD.m_CenterTips.Show(g_szTipsText[gEngfuncs.pfnRandomLong(12, 14)], 3, 0);
			}
		}

		m_iCount = time;
	}
	return 1;
}

}