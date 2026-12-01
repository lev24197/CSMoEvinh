/*
imgui_lcsm_warning.cpp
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

#include "imgui_lcsm_warning.h"
#include "imgui.h"
#include "imgui_utils.h"
#include "QRCode.h"

#include "common.h"
#include "crtlib.h"
#include "eiface.h"
#include "gl_local.h"

#include <vector>
#include <algorithm>

#define JM_XORSTR_DISABLE_AVX_INTRINSICS
#include <xorstr.hpp>

static bool lcsm_enabled = true;

static bool CheckIsNameValid(const char* name)
{
	if (!name || !*name)
		return false;

	// exclude some default names, that may be set from engine or just come with config files
	static struct
	{
		const char* name;
		bool substring;
	} prohibitedNames[] =
	{
	{ "default", false, },
	{ "unnamed", false, },
	{ "Player", false, },
	{ "<Warrior> Player", false, },
	{ "Shinji", false, },
	{ "CSDuragiCOM", true },
	{ "Nero Claudius", true }, // *purrrt* you found a secret area!
	{ "CSWGE", true },
	};

	for (size_t i = 0; i < ARRAYSIZE(prohibitedNames); i++)
	{
		if (prohibitedNames[i].substring)
		{
			if (strstr(name, prohibitedNames[i].name))
			{
				return false;
			}
		}
		else
		{
			if (!strcmp(name, prohibitedNames[i].name))
			{
				return false;
			}
		}
	}

	return true;
}

void ImGui_LCSM_OnGUI(void)
{
	if (!lcsm_enabled)
		return;

	ImGuiUtils::CenterNextWindow(ImGuiCond_Always);
	ImGui::OpenPopup(xorstr("Thông Báo CSMoE Tiếng Việt").crypt_get());
	if (ImGui::BeginPopupModal(xorstr("Thông Báo CSMoE Tiếng Việt").crypt_get(), &lcsm_enabled, ImGuiWindowFlags_AlwaysAutoResize)) {
		ImGui::Text(xorstr("CSMoE v23 Tiếng Việt - Counter-Strike Mobile-oriented Edition (181 Vũ Khí CSN:Z)").crypt_get());
		ImGui::Text(xorstr("Bản quyền gốc: BTE Team | CSMoE Team | Faith Zone | CitruS").crypt_get());
		ImColor warning_color(1.0f, 0.45f, 0.35f, 1.0f);
		ImGui::TextColored(warning_color, xorstr("1. Trò chơi hoàn toàn miễn phí cho cộng đồng, nghiêm cấm mọi hành vi mua bán thương mại.").crypt_get());
		ImGui::TextColored(warning_color, xorstr("2. Bao gồm đầy đủ 181 vũ khí CS 1.6 & CSN:Z/CSO đã sửa lỗi hoạt động hoàn chỉnh.").crypt_get());
		ImGui::TextColored(warning_color, xorstr("3. Nhấn nút [CSN:Z] trên màn hình hoặc gõ moe_buymenu để mở kho vũ khí đầy đủ.").crypt_get());
		ImGui::TextColored(warning_color, xorstr("4. Chế độ bot tự đi hộ khi đứng im mặc định đã TẮT (bật/tắt tại nút AFK hoặc Cài đặt).").crypt_get());

		ImGui::BeginGroup();
		ImGui::NewLine();
		ImGui::SameLine(0, ImGuiUtils::GetScaledValue(40));
		ImGui::BeginGroup();
		ImColor tipssss_color(0.3f, 0.8f, 0.4f, 1.0f);
		ImGui::TextColored(tipssss_color, xorstr("-----------------------------------------------").crypt_get());
		ImGui::TextColored(tipssss_color, xorstr("Chào mừng bạn đến với CSMoE Phiên Bản Tiếng Việt!").crypt_get());
		ImGui::TextColored(tipssss_color, xorstr("Bạn có thể đổi tên người chơi bên dưới rồi vào trận ngay.").crypt_get());
		ImGui::TextColored(tipssss_color, xorstr("-----------------------------------------------").crypt_get());
		ImGui::EndGroup();

		ImGui::NewLine();
		ImGui::SameLine(ImGuiUtils::GetScaledValue(40));
		char buf[32] = {};
		strncpy(buf, Cvar_VariableString("name"), sizeof(buf) - 1);
		if (ImGui::InputText(xorstr("<- Tên người chơi").crypt_get(), buf, sizeof(buf), ImGuiInputTextFlags_CharsNoBlank | ImGuiInputTextFlags_CallbackCharFilter, [](ImGuiInputTextCallbackData* data)
		{
			return (int)CheckIsNameValid(data->Buf);
		}))
		{
			Cvar_Set("name", buf);
		}

		ImGui::NewLine();
		ImGui::SameLine(ImGuiUtils::GetScaledValue(40));
		if (ImGui::Button(xorstr("Đồng Ý & Vào Game").crypt_get(), ImGuiUtils::GetScaledSize({ 190, 36 }))) {
			lcsm_enabled = false;
		}
		ImGui::SameLine(0, ImGuiUtils::GetScaledValue(12));
		if (ImGui::Button(xorstr("Danh Sách Máy Chủ").crypt_get(), ImGuiUtils::GetScaledSize({ 190, 36 }))) {
			lcsm_enabled = false;
			Cbuf_AddText(xorstr("citrus_servers\n").crypt_get());
		}

		ImGui::EndGroup();
		ImGui::SameLine(0, ImGuiUtils::GetScaledValue(50));

		static ImTextureID qrTexture = 0;
		if(!qrTexture)
		{
			qrcode::QRCode s_qrcode;
			std::vector<uint8_t> s_qrCodeBytes;
			s_qrCodeBytes.resize(qrcode::getBufferSize(9));
			qrcode::initText(&s_qrcode, s_qrCodeBytes.data(), 9, qrcode::ECC_LOW, xorstr("https://qm.qq.com/cgi-bin/qm/qr?k=m-wI8acAT7XurfGiy_2JZy9DBupc1tXe&authKey=ZgiTHa6sHJjpkKqMLE8XQH31pHL1gFGF4mOi3xH5zW6D169YuTGbKJqcRI0B7cVX").crypt_get());

			auto	r_image = Image_NewTemp();
			char	texName[32];

			Q_strncpy( texName, xorstr("*citrus_qrcode").crypt_get(), sizeof( texName ) );

			static std::vector<ImU32> pixels(s_qrcode.size * s_qrcode.size, ImColor(255, 255, 255, 255));

			for (std::uint8_t y = 0; y < s_qrcode.size; y++) {
				for (std::uint8_t x = 0; x < s_qrcode.size; x++) {
					if(qrcode::getModule(&s_qrcode, x, y))
						pixels[x * s_qrcode.size + y] = ImColor(0, 0, 0, 255);
				}
			}

			r_image->width = s_qrcode.size;
			r_image->height = s_qrcode.size;
			r_image->depth = 4;
			r_image->type = PF_RGBA_32;
			r_image->size = r_image->width * r_image->height * r_image->depth;
			r_image->flags = IMAGE_HAS_COLOR|IMAGE_HAS_ALPHA|IMAGE_TEMP;
			r_image->buffer = (byte *)pixels.data();

			qrTexture = (void *)(ptrdiff_t)GL_LoadTextureInternal( xorstr("*citrus_qrcode").crypt_get(), r_image, (texFlags_t)(TF_IMAGE | TF_NEAREST), false );
		}

		ImGui::Image(qrTexture, ImGuiUtils::GetScaledSize({ 160, 160 }));
		ImGui::EndPopup();
	}
}