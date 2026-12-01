/*
event_csnz_super.cpp - Client-side visual & audio prediction event for
CSN:Z 2020-2026 Super Weapons in CSMoE.
*/

#include "events.h"

namespace cl::event::csnz_super {

void EV_FireCSNZSuper(event_args_t* args)
{
	int idx = args->entindex;
	Vector origin(args->origin);
	Vector angles(args->angles);
	Vector forward, right, up;
	AngleVectors(angles, forward, right, up);

	// iparam1 = viewmodel shoot animation index (default 3 for CS rifle/pistol shoot1)
	// iparam2 = RGB color (supports 24-bit 0x00RRGGBB or delta-truncated 18-bit value)
	// bparam1, bparam2 = 1-bit flags in delta.lst:
	//   (0, 0) = energy rifle, (1, 0) = heavy cannon/shotgun, (0, 1) = MG/pistol, (1, 1) = heavy blast
	int iAnim = args->iparam1 >= 0 ? args->iparam1 : 3;
	int iRgb = args->iparam2;

	if (EV_IsLocal(idx))
	{
		++g_iShotsFired;
		EV_MuzzleFlash();
		gEngfuncs.pEventAPI->EV_WeaponAnimation(iAnim, 0);
	}

	const char* szSound = "weapons/m4a1_unsil-1.wav";
	if (args->bparam1 && !args->bparam2)
		szSound = "weapons/awp1.wav";
	else if (!args->bparam1 && args->bparam2)
		szSound = "weapons/m249-1.wav";
	else if (args->bparam1 && args->bparam2)
		szSound = "weapons/deagle-1.wav";

	PLAY_EVENT_SOUND(szSound);

	if (iRgb != 0)
	{
		dlight_t* dl = gEngfuncs.pEfxAPI->CL_AllocDlight(idx);
		if (dl)
		{
			dl->origin = origin + forward * 32.0f + Vector(0, 0, 16);
			dl->radius = 160.0f;
			unsigned int u = static_cast<unsigned int>(iRgb);
			if (u > 0xFFFF)
			{
				dl->color.r = (u >> 16) & 0xFF;
				dl->color.g = (u >> 8) & 0xFF;
				dl->color.b = u & 0xFF;
			}
			else
			{
				dl->color.r = ((u >> 10) & 0x1F) * 8 + 7;
				dl->color.g = ((u >> 5) & 0x1F) * 8 + 7;
				dl->color.b = (u & 0x1F) * 8 + 7;
			}
			dl->die = gEngfuncs.GetClientTime() + 0.08f;
		}
	}
}

} // namespace cl::event::csnz_super
