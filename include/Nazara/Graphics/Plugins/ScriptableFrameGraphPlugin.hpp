// Copyright (C) 2026 Jérôme "SirLynix" Leclercq (lynix680@gmail.com)
// This file is part of the "Nazara Engine - Graphics module"
// For conditions of distribution and use, see copyright notice in Export.hpp

#pragma once

#ifndef NAZARA_GRAPHICS_PLUGINS_SCRIPTABLEFRAMEGRAPHPLUGIN_HPP
#define NAZARA_GRAPHICS_PLUGINS_SCRIPTABLEFRAMEGRAPHPLUGIN_HPP

#include <NazaraUtils/Prerequisites.hpp>
#include <Nazara/Core/PluginInterface.hpp>
#include <Nazara/Graphics/Export.hpp>
#include <filesystem>
#include <memory>

namespace Nz
{
	class ScriptableFrameGraph;
	class Stream;

	// Don't export class due to MinGW bug, export every method instead
	class ScriptableFrameGraphPlugin : public PluginInterface
	{
		public:
#ifdef NAZARA_DEBUG
			static constexpr inline std::string_view Filename = NazaraPluginPrefix "PluginScriptableFrameGraph-d";
#else
			static constexpr inline std::string_view Filename = NazaraPluginPrefix "PluginScriptableFrameGraph";
#endif

			ScriptableFrameGraphPlugin() = default;
			ScriptableFrameGraphPlugin(const ScriptableFrameGraphPlugin&) = delete;
			ScriptableFrameGraphPlugin(ScriptableFrameGraphPlugin&&) = delete;
			~ScriptableFrameGraphPlugin() = default;

			virtual std::shared_ptr<ScriptableFrameGraph> LoadFrameGraphFromFile(const std::filesystem::path& filePath) = 0;
			virtual std::shared_ptr<ScriptableFrameGraph> LoadFrameGraphFromMemory(const void* data, std::size_t size) = 0;
			virtual std::shared_ptr<ScriptableFrameGraph> LoadFrameGraphFromStream(Stream& stream) = 0;

			ScriptableFrameGraphPlugin& operator=(const ScriptableFrameGraphPlugin&) = delete;
			ScriptableFrameGraphPlugin& operator=(ScriptableFrameGraphPlugin&&) = delete;

			static inline ScriptableFrameGraphPlugin* Instance();

		protected:
			NAZARA_GRAPHICS_API bool ActivateImpl() override;
			NAZARA_GRAPHICS_API void DeactivateImpl() override;

		private:
			NAZARA_GRAPHICS_API static ScriptableFrameGraphPlugin* s_instance;
	};

#ifdef NAZARA_PLUGINS_STATIC
	template<>
	struct StaticPluginProvider<ScriptableFrameGraphPlugin>
	{
		static std::unique_ptr<ScriptableFrameGraphPlugin> Instantiate();
	};
#endif
}

#include <Nazara/Graphics/Plugins/ScriptableFrameGraphPlugin.inl>

#endif // NAZARA_GRAPHICS_PLUGINS_SCRIPTABLEFRAMEGRAPHPLUGIN_HPP
