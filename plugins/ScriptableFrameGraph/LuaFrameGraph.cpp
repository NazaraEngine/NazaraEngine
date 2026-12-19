// Copyright (C) 2026 Jérôme "SirLynix" Leclercq (lynix680@gmail.com)
// This file is part of the "Nazara Engine - Graphics module"
// For conditions of distribution and use, see copyright notice in Export.hpp

#include <LuaFrameGraph.hpp>
#include <NazaraUtils/PathUtils.hpp>
#include <Nazara/Core/Format.hpp>
#include <Nazara/Graphics/Graphics.hpp>
#include <Nazara/Graphics/PipelinePassList.hpp>
#include <stdexcept>

namespace sol
{
	// Don't treat Nz::Flags as containers (despite having begin() and end())
	template<typename E>
	struct is_container<Nz::Flags<E>> : std::false_type {};

	// Not sure why it's required for sol::var_wrapper as well
	template<typename E>
	struct is_container<sol::var_wrapper<Nz::Flags<E>>> : std::false_type {};
}

namespace Nz
{
	LuaFrameGraph::LuaFrameGraph(Stream& stream)
	{
		m_state.open_libraries();
		BindFunctions();

		sol::protected_function_result result = m_state.do_reader([](lua_State* /*L*/, void* data, std::size_t* size) -> const char*
		{
			static char buffer[4096];

			Stream& stream = *static_cast<Stream*>(data);
			*size = stream.Read(&buffer[0], sizeof(buffer));
			return buffer;
		}, &stream, PathToString(stream.GetPath()), sol::load_mode::text);

		if (!result.valid())
		{
			sol::error err = result;

			std::string errMsg = Format("failed to load framegraph script: {})", err.what());
			NazaraError(errMsg);
			throw std::runtime_error(errMsg);
		}

		sol::object returnedValue = result;
		if (!returnedValue.is<sol::protected_function>())
		{
			NazaraError("frame graph script did not return a function");
			throw std::runtime_error("frame graph script did not return a function");
		}

		m_entryPoint = result;
		m_configTable = m_state.create_table();
	}

	std::shared_ptr<Nz::PipelinePassList> LuaFrameGraph::Build() const
	{
		sol::protected_function_result result = m_entryPoint(m_configTable);
		if (!result.valid())
		{
			sol::error err = result;

			std::string errMsg = Format("failed to evaluate framegraph script: {})", err.what());
			NazaraError(errMsg);
			throw std::runtime_error(errMsg);
		}

		std::shared_ptr<Nz::PipelinePassList> pipelinePassList = result;
		return pipelinePassList;
	}

	void LuaFrameGraph::SetConfig(std::string_view name, const Color& value)
	{
		m_configTable[name] = value;
	}

	void LuaFrameGraph::SetConfig(std::string_view name, std::string value)
	{
		m_configTable[name] = value;
	}

	void LuaFrameGraph::SetConfig(std::string_view name, bool value)
	{
		m_configTable[name] = value;
	}

	void LuaFrameGraph::SetConfig(std::string_view name, double value)
	{
		m_configTable[name] = value;
	}

	void LuaFrameGraph::SetConfig(std::string_view name, long long value)
	{
		m_configTable[name] = value;
	}

	void LuaFrameGraph::BindFunctions()
	{
		m_state.create_named_table("ClearColor",
			"Viewer", FramePipelinePass::ViewerClearValue{}
		);

		m_state.create_named_table("ClearDepth",
			"Viewer", FramePipelinePass::ViewerClearValue{}
		);

		m_state.new_enum("FramePassAttachmentSize",
			"Fixed",              FramePassAttachmentSize::Fixed,
			"ViewerTargetFactor", FramePassAttachmentSize::ViewerTargetFactor
		);

		m_state.new_enum("PixelFormat",
			"Depth32F", PixelFormat::Depth32F,
			"R8",       PixelFormat::R8,
			"RG8",      PixelFormat::RG8,
			"R32F",     PixelFormat::R32F,
			"RGBA8",    PixelFormat::RGBA8,
			"RGBA16F",  PixelFormat::RGBA16F,
			"RGBA32F",  PixelFormat::RGBA32F
		);
		
		m_state.new_usertype<FramePipelinePassFlags>("FramePipelinePassFlags",
			sol::no_constructor,

			"None", sol::var(FramePipelinePassFlags{}),
			"LightShadowing", sol::var(FramePipelinePassFlags(FramePipelinePassFlag::LightShadowing)),

			sol::meta_function::bitwise_and, &Nz::FramePipelinePassFlags::operator&,
			sol::meta_function::bitwise_or, &Nz::FramePipelinePassFlags::operator|,
			sol::meta_function::bitwise_not, &Nz::FramePipelinePassFlags::operator~,
			sol::meta_function::bitwise_xor, &Nz::FramePipelinePassFlags::operator^
		);

		struct PipelinePassAttachment
		{
			std::size_t attachmentIndex;
		};

		struct PipelinePassEntry
		{
			PipelinePassList* pipelinePassList;
			std::size_t implIndex;
			std::size_t passIndex;
		};

		struct PipelinePassAttachmentInput
		{
			PipelinePassEntry passEntry;
			std::size_t inputIndex;
		};

		struct PipelinePassAttachmentOutput
		{
			PipelinePassEntry passEntry;
			std::size_t outputIndex;
		};

		m_state.new_usertype<Color>("Color",
			sol::call_constructor, sol::constructors<Color(float, float, float), Color(float, float, float, float)>(),
			"r", &Color::r,
			"g", &Color::g,
			"b", &Color::b,
			"a", &Color::a
		);

		m_state.new_usertype<PipelinePassAttachmentInput>("FramePassInput",
			"new", sol::no_constructor,

			"Bind", [](PipelinePassAttachmentInput& input, PipelinePassAttachment attachment)
			{
				input.passEntry.pipelinePassList->SetPassInput(input.passEntry.passIndex, input.inputIndex, attachment.attachmentIndex);
			}
		);

		m_state.new_usertype<PipelinePassAttachmentOutput>("FramePassInput",
			"new", sol::no_constructor,

			"Bind", [](PipelinePassAttachmentOutput& output, PipelinePassAttachment attachment)
			{
				output.passEntry.pipelinePassList->SetPassOutput(output.passEntry.passIndex, output.outputIndex, attachment.attachmentIndex);
			},

			"SetClearColor", [](PipelinePassAttachmentOutput& output, const Color& clearColor)
			{
				output.passEntry.pipelinePassList->SetPassOutputClearColor(output.passEntry.passIndex, output.outputIndex, clearColor);
			},

			"SetClearColorByViewer", [](PipelinePassAttachmentOutput& output)
			{
				output.passEntry.pipelinePassList->SetPassOutputClearColor(output.passEntry.passIndex, output.outputIndex, FramePipelinePass::ViewerClearValue{});
			}
		);

		m_state.new_usertype<PipelinePassEntry>("FramePass",
			"new", sol::no_constructor,

			"BindDepthStencilInput", [](PipelinePassEntry& entry, PipelinePassAttachment attachment)
			{
				entry.pipelinePassList->SetPassDepthStencilInput(entry.passIndex, attachment.attachmentIndex);
			},

			"BindDepthStencilOutput", [](PipelinePassEntry& entry, PipelinePassAttachment attachment)
			{
				entry.pipelinePassList->SetPassDepthStencilOutput(entry.passIndex, attachment.attachmentIndex);
			},

			"BindInput", [](PipelinePassEntry& entry, std::size_t inputIndex, PipelinePassAttachment attachment)
			{
				entry.pipelinePassList->SetPassInput(entry.passIndex, inputIndex, attachment.attachmentIndex);
			},

			"BindInput", [](PipelinePassEntry& entry, std::string_view inputName, PipelinePassAttachment attachment, sol::this_state L)
			{
				FramePipelinePassRegistry& passRegistry = Graphics::Instance()->GetFramePipelinePassRegistry();

				std::size_t inputIndex = passRegistry.GetPassOutputIndex(entry.implIndex, inputName);
				if (inputIndex == FramePipelinePassRegistry::InvalidIndex)
					luaL_error(L, "pass %s has no input %s", passRegistry.GetPassName(entry.implIndex).c_str(), inputName.data());

				entry.pipelinePassList->SetPassInput(entry.passIndex, inputIndex, attachment.attachmentIndex);
			},

			"BindOutput", [](PipelinePassEntry& entry, std::string_view outputName, PipelinePassAttachment attachment, sol::this_state L)
			{
				FramePipelinePassRegistry& passRegistry = Graphics::Instance()->GetFramePipelinePassRegistry();

				std::size_t outputIndex = passRegistry.GetPassOutputIndex(entry.implIndex, outputName);
				if (outputIndex == FramePipelinePassRegistry::InvalidIndex)
					luaL_error(L, "pass %s has no output %s", passRegistry.GetPassName(entry.implIndex).c_str(), outputName.data());

				entry.pipelinePassList->SetPassOutput(entry.passIndex, outputIndex, attachment.attachmentIndex);
			},

			"Flags", [](PipelinePassEntry& entry, FramePipelinePassFlags flags)
			{
				entry.pipelinePassList->EnablePassFlags(entry.passIndex, flags);
			},

			"Input", [](PipelinePassEntry& entry, std::string_view inputName, sol::this_state L)
			{
				FramePipelinePassRegistry& passRegistry = Graphics::Instance()->GetFramePipelinePassRegistry();

				std::size_t inputIndex = passRegistry.GetPassInputIndex(entry.implIndex, inputName);
				if (inputIndex == FramePipelinePassRegistry::InvalidIndex)
					luaL_error(L, "pass %s has no input named %s", passRegistry.GetPassName(entry.implIndex).c_str(), inputName.data());

				return PipelinePassAttachmentInput{ entry, inputIndex };
			},

			"Output", [](PipelinePassEntry& entry, std::string_view outputName, sol::this_state L)
			{
				FramePipelinePassRegistry& passRegistry = Graphics::Instance()->GetFramePipelinePassRegistry();

				std::size_t outputIndex = passRegistry.GetPassOutputIndex(entry.implIndex, outputName);
				if (outputIndex == FramePipelinePassRegistry::InvalidIndex)
					luaL_error(L, "pass %s has no output named %s", passRegistry.GetPassName(entry.implIndex).c_str(), outputName.data());

				return PipelinePassAttachmentOutput{ entry, outputIndex };
			},

			"SetDepthClearValue", [](PipelinePassEntry& entry, float clearDepth)
			{
				entry.pipelinePassList->SetPassDepthClearValue(entry.passIndex, clearDepth);
			},

			"SetDepthClearValueByViewer", [](PipelinePassEntry& entry)
			{
				entry.pipelinePassList->SetPassDepthClearValue(entry.passIndex, FramePipelinePass::ViewerClearValue{});
			}
		);

		m_state.new_usertype<PipelinePassList>("FrameGraph",
			"new", sol::factories([]{ return std::make_shared<PipelinePassList>(); }),

			"AddAttachment", [](PipelinePassList& passList, std::string attachmentName, sol::stack_table attachmentData)
			{
				FramePassAttachment attachment;
				attachment.name = std::move(attachmentName),
				attachment.format = attachmentData["Format"];
				attachment.size = attachmentData.get_or("Size", attachment.size);
				attachment.width = attachmentData.get_or("Width", attachment.width);
				attachment.height = attachmentData.get_or("Height", attachment.height);
				attachment.viewerIndex = attachmentData.get_or("ViewerIndex", attachment.viewerIndex);

				std::size_t attachmentId = passList.AddAttachment(std::move(attachment));
				return PipelinePassAttachment{ attachmentId };
			},

			"AddAttachmentProxy", [](PipelinePassList& passList, std::string name, PipelinePassAttachment attachment)
			{
				return PipelinePassAttachment{ passList.AddAttachmentProxy(std::move(name), attachment.attachmentIndex) };
			},

			"AddAttachmentView", [](PipelinePassList& passList, std::string name, PipelinePassAttachment attachment, PixelFormat pixelFormat)
			{
				return PipelinePassAttachment{ passList.AddAttachmentView(std::move(name), attachment.attachmentIndex, pixelFormat) };
			},

			"AddPass", [](PipelinePassList& passList, std::string name, std::string_view impl, sol::stack_table parameters, sol::this_state L)
			{
				FramePipelinePassRegistry& passRegistry = Graphics::Instance()->GetFramePipelinePassRegistry();

				std::size_t implIndex = passRegistry.GetPassIndex(impl);
				if (implIndex == FramePipelinePassRegistry::InvalidIndex)
					luaL_error(L, "unknown pass %s", impl.data());

				Nz::ParameterList parameterList;
				if (sol::optional<sol::table> configTable = parameters["Config"])
				{
					for (auto&& [key, value] : *configTable)
					{
						const std::string& parameterKey = key.as<std::string>();

						if (value.is<lua_Number>())
							parameterList.SetParameter(parameterKey, value.as<double>());
						else if (value.is<lua_Integer>())
							parameterList.SetParameter(parameterKey, value.as<long long>());
						else if (value.is<std::string>())
							parameterList.SetParameter(parameterKey, value.as<std::string>());
						else if (value.is<bool>())
							parameterList.SetParameter(parameterKey, value.as<bool>());
						else if (value.is<Color>())
							parameterList.SetParameter(parameterKey, value.as<Color>());
						else
							luaL_error(L, "unhandled type of config %s", parameterKey.c_str());
					}
				}

				std::size_t passId = passList.AddPass(std::move(name), implIndex, std::move(parameterList));

				if (sol::optional<sol::table> inputTableOpt = parameters["Inputs"])
				{
					for (auto&& [key, value] : *inputTableOpt)
					{
						const std::string& inputName = key.as<std::string>();

						std::size_t inputIndex = passRegistry.GetPassInputIndex(implIndex, inputName);
						if (inputIndex == FramePipelinePassRegistry::InvalidIndex)
							luaL_error(L, "pass %s has no input named %s", impl.data(), inputName.data());

						PipelinePassAttachment inputAttachment = value.as<PipelinePassAttachment>();
						passList.SetPassInput(passId, inputIndex, inputAttachment.attachmentIndex);
					}
				}

				if (sol::optional<sol::table> outputTableOpt = parameters["Outputs"])
				{
					for (auto&& [key, value] : *outputTableOpt)
					{
						const std::string& outputName = key.as<std::string>();

						std::size_t outputIndex = passRegistry.GetPassOutputIndex(implIndex, outputName);
						if (outputIndex == FramePipelinePassRegistry::InvalidIndex)
							luaL_error(L, "pass %s has no output named %s", impl.data(), outputName.data());

						if (value.is<PipelinePassAttachment>())
						{
							PipelinePassAttachment outputAttachment = value.as<PipelinePassAttachment>();
							passList.SetPassOutput(passId, outputIndex, outputAttachment.attachmentIndex);
						}
						else
						{
							const sol::table& attachmentDesc = value.as<sol::table>();
							PipelinePassAttachment outputAttachment = attachmentDesc["Attachment"];
							passList.SetPassOutput(passId, outputIndex, outputAttachment.attachmentIndex);

							std::variant<FramePipelinePass::ViewerClearValue, Color> clearColor = attachmentDesc["Clear"];
							std::visit([&](auto&& arg)
							{
								passList.SetPassOutputClearColor(passId, outputIndex, arg);
							}, clearColor);
						}
					}
				}

				if (sol::optional<sol::table> depthStencilTableOpt = parameters["DepthStencil"])
				{
					const sol::table& depthStencilTable = *depthStencilTableOpt;

					if (sol::optional<std::variant<FramePipelinePass::ViewerClearValue, float>> clearDepthOpt = depthStencilTable["Clear"])
					{
						std::visit([&](auto&& arg)
						{
							passList.SetPassDepthClearValue(passId, arg);
						}, *clearDepthOpt);
					}

					if (sol::optional<PipelinePassAttachment> inputAttachment = depthStencilTable["Input"])
						passList.SetPassDepthStencilInput(passId, inputAttachment->attachmentIndex);

					if (sol::optional<PipelinePassAttachment> outputAttachment = depthStencilTable["Output"])
						passList.SetPassDepthStencilOutput(passId, outputAttachment->attachmentIndex);
				}

				if (sol::optional<FramePipelinePassFlags> passFlags = parameters["Flags"])
					passList.EnablePassFlags(passId, *passFlags);

				return PipelinePassEntry{ &passList, implIndex, passId };
			},

			"SetFinalOutput", [](PipelinePassList& passList, PipelinePassAttachment attachment)
			{
				passList.SetFinalOutput(attachment.attachmentIndex);
			}
		);
	}
}
