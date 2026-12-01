/*
imgui_cl_buy.cpp - Full Touch-Friendly Vietnamese CSN:Z / CSO / CS1.6 Buy Menu
Copyright (C) 2020 Moemod Haoyuan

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
#include "imgui.h"
#include "imgui_cl_buy.h"
#include "imgui_utils.h"
#include "weapons_moe_buy.h"
#include "gamemode/mods_const.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <string>

namespace cl {

struct CImGuiBuyMenu::impl_t {
	bool draw = false;
	int selectedCategory = -1; // -1 = All, 0..6 = MoEWeaponBuyType
	int selectedFilter = 0;    // 0 = All, 1 = CSN:Z / Epic, 2 = CSO / Z4B, 3 = CS 1.6
	char searchBuf[64] = {};
	bool closeAfterBuy = false;
};

CImGuiBuyMenu::CImGuiBuyMenu() : pimpl(std::make_unique<impl_t>()) {
}

CImGuiBuyMenu::~CImGuiBuyMenu() = default;

CImGuiBuyMenu &CImGuiBuyMenu::Instance() {
	static CImGuiBuyMenu s_instance;
	return s_instance;
}

void CImGuiBuyMenu::Open() { pimpl->draw = true; }
void CImGuiBuyMenu::Close() { pimpl->draw = false; }
void CImGuiBuyMenu::Toggle() { pimpl->draw = !pimpl->draw; }
bool CImGuiBuyMenu::IsOpen() const { return pimpl->draw; }

static void Cmd_MoEBuyMenu() {
	CImGuiBuyMenu::Instance().Toggle();
}

static void Cmd_MoEBuyMenuOpen() {
	CImGuiBuyMenu::Instance().Open();
}

static void Cmd_MoEBuyMenuClose() {
	CImGuiBuyMenu::Instance().Close();
}

void CImGuiBuyMenu::RegisterCommands() {
	static bool s_registered = false;
	if (s_registered)
		return;
	s_registered = true;
	gEngfuncs.pfnAddCommand("moe_buymenu", Cmd_MoEBuyMenu);
	gEngfuncs.pfnAddCommand("toggle_moe_buymenu", Cmd_MoEBuyMenu);
	gEngfuncs.pfnAddCommand("open_moe_buymenu", Cmd_MoEBuyMenuOpen);
	gEngfuncs.pfnAddCommand("close_moe_buymenu", Cmd_MoEBuyMenuClose);
}

static bool ContainsCaseInsensitive(const char *haystack, const char *needle) {
	if (!needle || !needle[0])
		return true;
	if (!haystack || !haystack[0])
		return false;
	const size_t nlen = std::strlen(needle);
	const size_t hlen = std::strlen(haystack);
	if (nlen > hlen)
		return false;
	for (size_t i = 0; i <= hlen - nlen; ++i) {
		bool ok = true;
		for (size_t j = 0; j < nlen; ++j) {
			if (std::tolower(static_cast<unsigned char>(haystack[i + j])) !=
				std::tolower(static_cast<unsigned char>(needle[j]))) {
				ok = false;
				break;
			}
		}
		if (ok)
			return true;
	}
	return false;
}

static bool IsCS16Classic(const MoEWeaponBuyInfo_s &item) {
	return item.iID >= WEAPON_P228 && item.iID <= WEAPON_P90;
}

static bool IsCSNZModern(const MoEWeaponBuyInfo_s &item) {
	if (!item.pszDisplayName)
		return false;
	return std::strncmp(item.pszDisplayName, "[20", 3) == 0 ||
		std::strncmp(item.pszDisplayName, "[Epic]", 6) == 0 ||
		std::strncmp(item.pszDisplayName, "[CSN:Z]", 7) == 0 ||
		std::strncmp(item.pszDisplayName, "[Trans]", 7) == 0;
}

static const char *CategoryLabel(int cat) {
	switch (cat) {
		case -1:         return "Tất cả";
		case BUY_PISTOL: return "Súng lục";
		case BUY_SHOTGUN:return "Shotgun";
		case BUY_SMG:    return "Tiểu liên";
		case BUY_RIFLE:  return "Trường / Tỉa";
		case BUY_MG:     return "Súng máy";
		case BUY_EQUIP:  return "Đặc biệt";
		case BUY_KNIFE:  return "Cận chiến";
		default:         return "Khác";
	}
}

void CImGuiBuyMenu::OnGUI() {
	if (!pimpl->draw)
		return;

	if (gHUD.m_iIntermission || gEngfuncs.IsSpectateOnly()) {
		pimpl->draw = false;
		return;
	}

	const auto &io = ImGui::GetIO();
	const ImVec2 winSize(
		std::min(io.DisplaySize.x * 0.94f, ImGuiUtils::GetScaledValue(860.0f)),
		std::min(io.DisplaySize.y * 0.90f, ImGuiUtils::GetScaledValue(580.0f))
	);
	ImGuiUtils::CenterNextWindow(ImGuiCond_Always);
	ImGui::SetNextWindowSize(winSize, ImGuiCond_Always);

	const bool bFreeMode = gHUD.IsZombieMod() ||
		gHUD.m_iModRunning == MOD_DM ||
		gHUD.m_iModRunning == MOD_TDM ||
		gHUD.m_iModRunning == MOD_GD;
	const bool bIsCT = g_iTeamNumber != TEAM_TERRORIST;
	const int iMoney = gHUD.m_Money.m_iMoneyCount;

	ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.06f, 0.08f, 0.12f, 0.94f));
	ImGui::PushStyleColor(ImGuiCol_Header, ImVec4(0.18f, 0.36f, 0.62f, 0.85f));
	ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.12f, 0.16f, 0.24f, 0.90f));

	bool openFlag = pimpl->draw;
	if (ImGui::Begin("KHO VŨ KHÍ CSN:Z / CSO / CS 1.6 (MUA SÚNG)", &openFlag,
		ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize))
	{
		// Top info bar: money, weapon count, AFK toggle, close-after-buy option
		if (bFreeMode)
			ImGui::TextColored(ImVec4(0.35f, 1.0f, 0.45f, 1.0f), "Chế độ miễn phí vũ khí | Tổng: %d vũ khí", (int)g_MoEWeaponBuyInfo.size());
		else
			ImGui::TextColored(ImVec4(1.0f, 0.88f, 0.35f, 1.0f), "Tiền hiện có: $%d | Tổng: %d vũ khí", iMoney, (int)g_MoEWeaponBuyInfo.size());

		ImGui::SameLine();
		ImGui::Checkbox("Tự đóng sau khi mua", &pimpl->closeAfterBuy);

		ImGui::SameLine();
		if (ImGui::Button("Bật/Tắt Bot tự đi AFK")) {
			ClientCmd("toggle_afk_automove");
		}

		ImGui::SameLine();
		if (ImGui::Button("Đóng [X]")) {
			openFlag = false;
		}

		ImGui::Separator();

		// Quick equipment & ammo row
		const float eqH = ImGuiUtils::GetScaledValue(28.0f);
		if (ImGui::Button("Đạn chính", ImVec2(0, eqH))) ClientCmd("primammo");
		ImGui::SameLine();
		if (ImGui::Button("Đạn phụ", ImVec2(0, eqH))) ClientCmd("secammo");
		ImGui::SameLine();
		if (ImGui::Button("Giáp+Mũ", ImVec2(0, eqH))) ClientCmd("vesthelm");
		ImGui::SameLine();
		if (ImGui::Button("Giáp", ImVec2(0, eqH))) ClientCmd("vest");
		ImGui::SameLine();
		if (ImGui::Button("Bom nổ", ImVec2(0, eqH))) ClientCmd("hegren");
		ImGui::SameLine();
		if (ImGui::Button("Bom mù", ImVec2(0, eqH))) ClientCmd("flash");
		ImGui::SameLine();
		if (ImGui::Button("Bom khói", ImVec2(0, eqH))) ClientCmd("sgren");
		if (bIsCT) {
			ImGui::SameLine();
			if (ImGui::Button("Gỡ bom", ImVec2(0, eqH))) ClientCmd("defuser");
		}
		ImGui::SameLine();
		if (ImGui::Button("Kính đêm", ImVec2(0, eqH))) ClientCmd("nvgs");

		ImGui::Separator();

		// Category tabs
		static const int kCategories[] = { -1, BUY_PISTOL, BUY_SHOTGUN, BUY_SMG, BUY_RIFLE, BUY_MG, BUY_EQUIP, BUY_KNIFE };
		for (int idx = 0; idx < (int)(sizeof(kCategories) / sizeof(kCategories[0])); ++idx) {
			const int cat = kCategories[idx];
			if (idx > 0)
				ImGui::SameLine();
			const bool active = (pimpl->selectedCategory == cat);
			if (active)
				ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.88f, 0.52f, 0.12f, 1.0f));
			if (ImGui::Button(CategoryLabel(cat), ImVec2(0, ImGuiUtils::GetScaledValue(30.0f)))) {
				pimpl->selectedCategory = cat;
			}
			if (active)
				ImGui::PopStyleColor();
		}

		// Filter pills + search input
		static const char *const kFilters[] = { "Tất cả", "CSN:Z / Epic", "CSO / Z4B", "CS 1.6" };
		for (int f = 0; f < 4; ++f) {
			if (f > 0)
				ImGui::SameLine();
			const bool active = (pimpl->selectedFilter == f);
			if (active)
				ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.20f, 0.58f, 0.85f, 1.0f));
			if (ImGui::Button(kFilters[f])) {
				pimpl->selectedFilter = f;
			}
			if (active)
				ImGui::PopStyleColor();
		}
		ImGui::SameLine();
		ImGui::SetNextItemWidth(ImGuiUtils::GetScaledValue(220.0f));
		ImGui::InputTextWithHint("##wpn_search", "Tìm tên súng...", pimpl->searchBuf, sizeof(pimpl->searchBuf));
		if (pimpl->searchBuf[0]) {
			ImGui::SameLine();
			if (ImGui::Button("Xóa lọc")) {
				pimpl->searchBuf[0] = '\0';
			}
		}

		ImGui::Separator();

		// Scrollable 2-column grid of touch-friendly weapon cards
		ImGui::BeginChild("WeaponGridRegion", ImVec2(0, 0), true);
		const int cols = (winSize.x >= ImGuiUtils::GetScaledValue(680.0f)) ? 3 : 2;
		const float btnHeight = ImGuiUtils::GetScaledValue(44.0f);
		const float colWidth = (ImGui::GetContentRegionAvail().x - ImGui::GetStyle().ItemSpacing.x * (cols - 1)) / cols;

		int shown = 0;
		for (size_t i = 0; i < g_MoEWeaponBuyInfo.size(); ++i) {
			const auto &w = g_MoEWeaponBuyInfo[i];
			if (!w.pszClassName || !w.pszClassName[0])
				continue;

			if (pimpl->selectedCategory != -1 && (int)w.iMenu != pimpl->selectedCategory)
				continue;

			if (pimpl->selectedFilter == 1 && !IsCSNZModern(w))
				continue;
			if (pimpl->selectedFilter == 2 && (IsCS16Classic(w) || IsCSNZModern(w)))
				continue;
			if (pimpl->selectedFilter == 3 && !IsCS16Classic(w))
				continue;

			if (pimpl->searchBuf[0]) {
				if (!ContainsCaseInsensitive(w.pszDisplayName, pimpl->searchBuf) &&
					!ContainsCaseInsensitive(w.pszClassName, pimpl->searchBuf))
					continue;
			}

			if (shown % cols != 0)
				ImGui::SameLine();

			const char *dispName = (w.pszDisplayName && w.pszDisplayName[0]) ? w.pszDisplayName : w.pszClassName;
			const int cost = bFreeMode ? 0 : w.iCost;
			const bool affordable = bFreeMode || (iMoney >= cost);

			char label[160];
			if (cost <= 0)
				std::snprintf(label, sizeof(label), "%s\n[Miễn phí]##wpn_%zu", dispName, i);
			else
				std::snprintf(label, sizeof(label), "%s\n[$%d]##wpn_%zu", dispName, cost, i);

			if (!affordable)
				ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.32f, 0.16f, 0.16f, 0.70f));
			else if (IsCSNZModern(w))
				ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.26f, 0.34f, 0.62f, 0.85f));
			else
				ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.18f, 0.28f, 0.38f, 0.80f));

			if (ImGui::Button(label, ImVec2(colWidth, btnHeight))) {
				char cmd[128];
				std::snprintf(cmd, sizeof(cmd), "moe_buy %s", w.pszClassName);
				ClientCmd(cmd);
				if (pimpl->closeAfterBuy)
					openFlag = false;
			}
			ImGui::PopStyleColor();
			++shown;
		}

		if (shown == 0) {
			ImGui::TextDisabled("Không tìm thấy vũ khí phù hợp bộ lọc hiện tại.");
		}
		ImGui::EndChild();
	}
	ImGui::End();

	ImGui::PopStyleColor(3);
	pimpl->draw = openFlag;
}

}