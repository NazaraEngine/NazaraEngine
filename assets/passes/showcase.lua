return function (config)
	local frameGraph = FrameGraph.new()

	local depthBuffer = frameGraph:AddAttachment("DepthBuffer", { Format = PixelFormat.Depth32F })
	local forwardOutput = frameGraph:AddAttachment("ForwardOutput", { Format = PixelFormat.RGBA16F })

	local forwardPass = frameGraph:AddPass("ForwardPass", "Raster", {
		Config = {
			RenderQueues = "ForwardOpaque + ForwardTransparent + UI"
		},
		DepthStencil = {
			Clear = ClearDepth.Viewer,
			Output = depthBuffer
		},
		Outputs = {
			Output0 = {
				Attachment = forwardOutput,
				Clear = ClearColor.Viewer
			}
		},
		Flags = FramePipelinePassFlags.LightShadowing
	})

	local toneMappingOutput
	if config.ToneMapping then
		toneMappingOutput = frameGraph:AddAttachment("Tone mapping output", { Format = PixelFormat.RGBA8 })

		local gammaCorrectionPass = frameGraph:AddPass("Tone mapping", "PostProcess", { 
			Config = {
				Shader = "Examples.ToneMapping"
			},
			Inputs = {
				Input0 = forwardOutput
			},
			Outputs = {
				Output0 = toneMappingOutput
			}
		})
	else
		toneMappingOutput = forwardOutput
	end

	local gammaCorrected = frameGraph:AddAttachment("Gamma corrected", { Format = PixelFormat.RGBA8 })

	local gammaCorrectionPass = frameGraph:AddPass("Gamma correction", "PostProcess", { 
		Config = {
			Shader = "PostProcess.GammaCorrection"
		},
		Inputs = {
			Input0 = toneMappingOutput
		},
		Outputs = {
			Output0 = gammaCorrected
		}
	})

	local imguiPass = frameGraph:AddPass("ImGui", "ImGui", {
		Inputs = {
			Input = gammaCorrected
		},
		Outputs = {
			Output = gammaCorrected
		}
	})

	frameGraph:SetFinalOutput(gammaCorrected)

	return frameGraph
end