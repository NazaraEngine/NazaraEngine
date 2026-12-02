// Copyright (C) 2026 Jérôme "SirLynix" Leclercq (lynix680@gmail.com)
// This file is part of the "Nazara Engine - Graphics module"
// For conditions of distribution and use, see copyright notice in Export.hpp

#pragma once

#ifndef NAZARA_SCRIPTABLEFRAMEGRAPH_LUAFRAMEGRAPH_HPP
#define NAZARA_SCRIPTABLEFRAMEGRAPH_LUAFRAMEGRAPH_HPP

#include <NazaraUtils/Prerequisites.hpp>
#include <Nazara/Core/ParameterList.hpp>
#include <Nazara/Graphics/Plugins/ScriptableFrameGraph.hpp>
#include <sol/sol.hpp>

namespace Nz
{
	class PipelinePassList;

	class LuaFrameGraph final : public ScriptableFrameGraph
	{
		public:
			LuaFrameGraph(Stream& stream);
			LuaFrameGraph(LuaFrameGraph&) = delete;
			LuaFrameGraph(LuaFrameGraph&&) = delete;
			~LuaFrameGraph() = default;

			std::shared_ptr<PipelinePassList> Build() const override;

			void SetConfig(std::string_view name, const Color& value) override;
			void SetConfig(std::string_view name, std::string value) override;
			void SetConfig(std::string_view name, bool value) override;
			void SetConfig(std::string_view name, double value) override;
			void SetConfig(std::string_view name, long long value) override;

			LuaFrameGraph& operator=(const LuaFrameGraph&) = delete;
			LuaFrameGraph& operator=(LuaFrameGraph&&) = delete;

		private:
			void BindFunctions();

			// Order matters
			sol::state m_state;
			sol::protected_function m_entryPoint;
			sol::table m_configTable;
	};
}

#include <LuaFrameGraph.inl>

#endif // NAZARA_SCRIPTABLEFRAMEGRAPH_LUAFRAMEGRAPH_HPP
