/*
imgui_cl_main.cpp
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

#include "imgui.h"
#include "hud.h"
#include "cl_util.h"
#include "cl_dll.h"
#include "imgui_cl_menu.h"
#include "imgui_cl_buy.h"
#include "luash_cl/lua_cl.h"

namespace cl {

extern "C"
void DLLEXPORT HUD_OnGUI( struct ImGuiContext *context )
{
    ImGui::SetCurrentContext(context);
	ImGui::PushStyleColor(ImGuiCol_Text, ImColor(255, 255, 255, 255).Value);
	ImGui::PushStyleColor(ImGuiCol_Border, ImColor(255, 255, 255, 0).Value);
	ImGui::PushStyleColor(ImGuiCol_BorderShadow, ImColor(255, 255, 255, 0).Value);
	ImGui::PushStyleColor(ImGuiCol_WindowBg, ImColor(0, 0, 0, 100).Value);
	ImGui::PushStyleColor(ImGuiCol_Button, ImColor(0.72f, 0.72f, 0.33f, 0.40f).Value);
	ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImColor(0.72f, 0.72f, 0.33f, 1.00f).Value);
	ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImColor(0.74f, 0.74f, 0.18f, 1.00f).Value);

	ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 10);
	
	LuaCL_OnGUI();
	CImGuiBuyMenu::Instance().OnGUI();

	ImGui::PopStyleVar(1);
	ImGui::PopStyleColor(7);
}

}