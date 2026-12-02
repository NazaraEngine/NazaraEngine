// Copyright (C) 2026 Jérôme "SirLynix" Leclercq (lynix680@gmail.com)
// This file is part of the "Nazara Engine - Graphics module"
// For conditions of distribution and use, see copyright notice in Export.hpp

#include <Nazara/Graphics/Plugins/ScriptableFrameGraph.hpp>
#include <Nazara/Graphics/Plugins/ScriptableFrameGraphPlugin.hpp>
#include <NazaraUtils/Assert.hpp>

namespace Nz
{
	ScriptableFrameGraph::~ScriptableFrameGraph() = default;

	std::shared_ptr<ScriptableFrameGraph> ScriptableFrameGraph::LoadFromFile(const std::filesystem::path& filePath)
	{
		ScriptableFrameGraphPlugin* plugin = ScriptableFrameGraphPlugin::Instance();
		NazaraAssertMsg(plugin, "Scriptable FrameGraph Plugin is not loaded");

		return plugin->LoadFrameGraphFromFile(filePath);
	}

	std::shared_ptr<ScriptableFrameGraph> ScriptableFrameGraph::LoadFromMemory(const void* data, std::size_t size)
	{
		ScriptableFrameGraphPlugin* plugin = ScriptableFrameGraphPlugin::Instance();
		NazaraAssertMsg(plugin, "Scriptable FrameGraph Plugin is not loaded");

		return plugin->LoadFrameGraphFromMemory(data, size);
	}

	std::shared_ptr<ScriptableFrameGraph> ScriptableFrameGraph::LoadFromStream(Stream& stream)
	{
		ScriptableFrameGraphPlugin* plugin = ScriptableFrameGraphPlugin::Instance();
		NazaraAssertMsg(plugin, "Scriptable FrameGraph Plugin is not loaded");

		return plugin->LoadFrameGraphFromStream(stream);
	}
}
