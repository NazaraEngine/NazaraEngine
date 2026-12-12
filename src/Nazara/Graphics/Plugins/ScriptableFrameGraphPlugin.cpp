// Copyright (C) 2026 Jérôme "SirLynix" Leclercq (lynix680@gmail.com)
// This file is part of the "Nazara Engine - Graphics module"
// For conditions of distribution and use, see copyright notice in Export.hpp

#include <Nazara/Graphics/Plugins/ScriptableFrameGraphPlugin.hpp>
#include <NazaraUtils/Assert.hpp>

namespace Nz
{
	ScriptableFrameGraphPlugin::ScriptableFrameGraphPlugin() = default;

	ScriptableFrameGraphPlugin::~ScriptableFrameGraphPlugin() = default;

	bool ScriptableFrameGraphPlugin::ActivateImpl()
	{
		NazaraAssertMsg(!s_instance, "ScriptableFrameGraphPlugin is already activated");
		s_instance = this;

		return true;
	}

	void ScriptableFrameGraphPlugin::DeactivateImpl()
	{
		NazaraAssertMsg(s_instance, "ScriptableFrameGraphPlugin is already deactivated");
		s_instance = nullptr;
	}

	ScriptableFrameGraphPlugin* ScriptableFrameGraphPlugin::s_instance = nullptr;
}
