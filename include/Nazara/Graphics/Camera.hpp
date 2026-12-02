// Copyright (C) 2026 Jérôme "SirLynix" Leclercq (lynix680@gmail.com)
// This file is part of the "Nazara Engine - Graphics module"
// For conditions of distribution and use, see copyright notice in Export.hpp

#pragma once

#ifndef NAZARA_GRAPHICS_CAMERA_HPP
#define NAZARA_GRAPHICS_CAMERA_HPP

#include <NazaraUtils/Prerequisites.hpp>
#include <Nazara/Graphics/Enums.hpp>
#include <Nazara/Graphics/PipelineViewer.hpp>
#include <Nazara/Graphics/RenderTarget.hpp>
#include <Nazara/Graphics/ViewerInstance.hpp>
#include <Nazara/Math/Rect.hpp>
#include <Nazara/Math/Vector2.hpp>
#include <Nazara/Renderer/DebugDrawer.hpp>
#include <memory>

namespace Nz
{
	class PipelinePassList;

	class NAZARA_GRAPHICS_API Camera : public PipelineViewer
	{
		public:
			inline Camera(std::shared_ptr<const RenderTarget> renderTarget, std::shared_ptr<PipelinePassList> pipelinePasses, ProjectionType projectionType = ProjectionType::Perspective);
			Camera(std::shared_ptr<const RenderTarget> renderTarget, ProjectionType projectionType = ProjectionType::Perspective);
			inline Camera(const Camera& camera);
			Camera(Camera&& camera) = delete;
			~Camera() = default;

			DebugDrawer* AccessDebugDrawer();

			std::vector<std::unique_ptr<FramePipelinePass>> BuildPasses(FramePipelinePass::PassData& passData) const override;

			inline void EnableInfiniteZFar(bool enable);
			inline void EnableReversedZ(bool enable);

			inline float GetAspectRatio() const;
			const Color& GetClearColor() const override;
			float GetClearDepth() const override;
			inline DegreeAnglef GetFOV() const;
			inline ProjectionType GetProjectionType() const;
			UInt32 GetRenderMask() const override;
			inline Int32 GetRenderOrder() const;
			const RenderTarget& GetRenderTarget() const override;
			inline const Vector2f& GetSize() const;
			inline const Rectf& GetTargetRegion() const;
			const ViewerInstancePtr& GetViewerInstance() override;
			const ViewerInstance& GetViewerInstance() const override;
			const Recti& GetViewport() const override;
			float GetZFar() const override;
			float GetZNear() const override;

			inline bool IsInfiniteZFarEnabled() const;
			inline bool IsReversedZEnabled() const;
			bool IsZReversed() const override;

			std::size_t RegisterPasses(const std::vector<std::unique_ptr<FramePipelinePass>>& passes, FrameGraph& frameGraph, std::optional<unsigned int> viewerIndex, const FunctionRef<void(std::size_t passIndex, FramePass& framePass, FramePipelinePassFlags flags)>& passCallback = nullptr) const override;

			inline void UpdateClearColor(Color color);
			inline void UpdateClearDepth(float depth);
			inline void UpdateFOV(DegreeAnglef fov);
			inline void UpdateNearFarPlanes(float nearPlane, float farPlane);
			inline void UpdatePipelinePasses(std::shared_ptr<PipelinePassList> pipelinePasses);
			inline void UpdateProjectionType(ProjectionType projectionType);
			inline void UpdateRenderMask(UInt32 renderMask);
			inline void UpdateRenderOrder(Int32 renderOrder);
			inline void UpdateSize(const Vector2f& size);
			void UpdateTarget(std::shared_ptr<const RenderTarget> renderTarget);
			inline void UpdateTargetRegion(const Rectf& targetRegion);
			inline void UpdateViewport(const Recti& viewport);
			inline void UpdateZFar(float zFar);
			inline void UpdateZNear(float zNear);

			inline Camera& operator=(const Camera& camera);
			Camera& operator=(Camera&& camera) = delete;

			NazaraSignal(OnCameraRenderOrderUpdated, Camera* /*camera*/, Int32 /*newRenderOrder*/);

		private:
			DebugDrawer* GetDebugDrawer() override;

			inline void UpdateProjectionMatrix();
			inline void UpdateViewport();
			inline void UpdateViewport(Vector2ui renderTargetSize);

			NazaraSlot(RenderTarget, OnRenderTargetRelease, m_onRenderTargetRelease);
			NazaraSlot(RenderTarget, OnRenderTargetSizeChange, m_onRenderTargetSizeChange);

			std::shared_ptr<PipelinePassList> m_framePipelinePasses;
			std::shared_ptr<const RenderTarget> m_renderTarget;
			std::unique_ptr<DebugDrawer> m_debugDrawer;
			Color m_clearColor;
			DegreeAnglef m_fov;
			Int32 m_renderOrder;
			ProjectionType m_projectionType;
			Rectf m_targetRegion;
			Recti m_viewport;
			Vector2f m_size;
			ViewerInstancePtr m_viewerInstance;
			UInt32 m_renderMask;
			bool m_isInfiniteFarEnabled;
			bool m_isReversedZEnabled;
			float m_aspectRatio;
			float m_clearDepth;
			float m_zFar;
			float m_zNear;
	};
}

#include <Nazara/Graphics/Camera.inl>

#endif // NAZARA_GRAPHICS_CAMERA_HPP
