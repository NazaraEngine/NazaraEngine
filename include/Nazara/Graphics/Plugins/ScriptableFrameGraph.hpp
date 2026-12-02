// Copyright (C) 2026 Jérôme "SirLynix" Leclercq (lynix680@gmail.com)
// This file is part of the "Nazara Engine - Graphics module"
// For conditions of distribution and use, see copyright notice in Export.hpp

#pragma once

#ifndef NAZARA_GRAPHICS_PLUGINS_SCRIPTABLEFRAMEGRAPH_HPP
#define NAZARA_GRAPHICS_PLUGINS_SCRIPTABLEFRAMEGRAPH_HPP

#include <NazaraUtils/Prerequisites.hpp>
#include <Nazara/Core/ObjectLibrary.hpp>
#include <Nazara/Graphics/Export.hpp>
#include <filesystem>
#include <memory>
#include <string_view>

namespace Nz
{
	class Color;
	class PipelinePassList;
	class ScriptableFrameGraph;
	class Stream;

	using ScriptableFrameGraphLibrary = ObjectLibrary<ScriptableFrameGraph>;

	class NAZARA_GRAPHICS_API ScriptableFrameGraph
	{
		public:
			ScriptableFrameGraph() = default;
			ScriptableFrameGraph(ScriptableFrameGraph&) = delete;
			ScriptableFrameGraph(ScriptableFrameGraph&&) = delete;
			virtual ~ScriptableFrameGraph();

			virtual std::shared_ptr<PipelinePassList> Build() const = 0;

			virtual void SetConfig(std::string_view name, const Color& value) = 0;
			virtual void SetConfig(std::string_view name, std::string value) = 0;
			virtual void SetConfig(std::string_view name, bool value) = 0;
			virtual void SetConfig(std::string_view name, double value) = 0;
			virtual void SetConfig(std::string_view name, long long value) = 0;

			ScriptableFrameGraph& operator=(const ScriptableFrameGraph&) = delete;
			ScriptableFrameGraph& operator=(ScriptableFrameGraph&&) = delete;

			static std::shared_ptr<ScriptableFrameGraph> LoadFromFile(const std::filesystem::path& filePath);
			static std::shared_ptr<ScriptableFrameGraph> LoadFromMemory(const void* data, std::size_t size);
			static std::shared_ptr<ScriptableFrameGraph> LoadFromStream(Stream& stream);
	};
}

#include <Nazara/Graphics/Plugins/ScriptableFrameGraph.inl>

#endif // NAZARA_GRAPHICS_PLUGINS_SCRIPTABLEFRAMEGRAPH_HPP
