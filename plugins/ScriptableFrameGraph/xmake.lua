option("scriptable_framegraph", { description = "Build ScriptableFrameGraph plugin", default = true, category = "Plugins" })

if has_config("scriptable_framegraph") and has_config("graphics") then
	add_requires("sol2")

	target("PluginScriptableFrameGraph")
		set_group("Plugins")
		add_rpathdirs("$ORIGIN")

		add_deps("NazaraGraphics")
		add_packages("sol2")
		add_defines("SOL_ALL_SAFETIES_ON")

		add_headerfiles("**.hpp", "**.inl", { prefixdir = "private", install = false })
		add_includedirs(".")
		add_files("**.cpp")
end
