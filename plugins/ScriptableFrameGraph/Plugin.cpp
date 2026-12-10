/*
Nazara Engine - Scriptable FrameGraph Plugin

Copyright (C) 2026 Jérôme "SirLynix" Leclercq (lynix680@gmail.com)

Permission is hereby granted, free of charge, to any person obtaining a copy of
this software and associated documentation files (the "Software"), to deal in
the Software without restriction, including without limitation the rights to
use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies
of the Software, and to permit persons to whom the Software is furnished to do
so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

#include <Nazara/Core/File.hpp>
#include <Nazara/Core/MemoryView.hpp>
#include <Nazara/Graphics/Graphics.hpp>
#include <Nazara/Graphics/Plugins/ScriptableFrameGraphPlugin.hpp>
#include <LuaFrameGraph.hpp>

namespace
{
	class ScriptableFrameGraphPluginImpl final : public Nz::ScriptableFrameGraphPlugin
	{
		public:
			std::string_view GetDescription() const override
			{
				return "Adds supports to script framegraph using Lua";
			}

			std::string_view GetName() const override
			{
				return "Scriptable FrameGraph";
			}

			Nz::UInt32 GetVersion() const override
			{
				return 100;
			}

			std::shared_ptr<Nz::ScriptableFrameGraph> LoadFrameGraphFromFile(const std::filesystem::path& filePath) override
			{
				Nz::File stream(filePath, Nz::OpenMode::Read);
				return LoadFrameGraphFromStream(stream);
			}

			std::shared_ptr<Nz::ScriptableFrameGraph> LoadFrameGraphFromMemory(const void* data, std::size_t size) override
			{
				Nz::MemoryView stream(data, size);
				return LoadFrameGraphFromStream(stream);
			}

			std::shared_ptr<Nz::ScriptableFrameGraph> LoadFrameGraphFromStream(Nz::Stream& stream) override
			{
				return std::make_shared<Nz::LuaFrameGraph>(stream);
			}
	};
}

#ifdef NAZARA_PLUGINS_STATIC
namespace Nz
{
	std::unique_ptr<ScriptableFrameGraphPlugin> StaticPluginProvider<ScriptableFrameGraphPlugin>::Instantiate()
	{
		return std::make_unique<ScriptableFrameGraphPluginImpl>();
	}
}
#else
extern "C"
{
	NAZARA_EXPORT Nz::PluginInterface* PluginLoad()
	{
		Nz::Graphics* graphics = Nz::Graphics::Instance();
		if (!graphics)
		{
			NazaraError("Graphics module must be initialized");
			return nullptr;
		}

		std::unique_ptr<ScriptableFrameGraphPluginImpl> plugin = std::make_unique<ScriptableFrameGraphPluginImpl>();
		return plugin.release();
	}
}
#endif
