// Copyright (C) 2026 Jérôme "SirLynix" Leclercq (lynix680@gmail.com)
// This file is part of the "Nazara Engine - Renderer module"
// For conditions of distribution and use, see copyright notice in Export.hpp

#include <Nazara/Renderer/Plugins/ImGuiPlugin.hpp>
#include <NazaraUtils/Assert.hpp>

namespace Nz
{
	ImGuiPlugin::ImGuiPlugin() = default;

	ImGuiPlugin::~ImGuiPlugin() = default;

	bool ImGuiPlugin::ActivateImpl()
	{
		NazaraAssertMsg(!s_instance, "ImGuiPlugin is already activated");
		s_instance = this;

		return true;
	}

	void ImGuiPlugin::DeactivateImpl()
	{
		NazaraAssertMsg(s_instance, "ImGuiPlugin is already deactivated");
		s_instance = nullptr;
	}

	ImGuiPlugin* ImGuiPlugin::s_instance = nullptr;
}
