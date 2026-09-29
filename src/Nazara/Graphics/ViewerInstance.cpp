// Copyright (C) 2026 Jérôme "SirLynix" Leclercq (lynix680@gmail.com)
// This file is part of the "Nazara Engine - Graphics module"
// For conditions of distribution and use, see copyright notice in Export.hpp

#include <Nazara/Graphics/ViewerInstance.hpp>
#include <Nazara/Graphics/Graphics.hpp>
#include <Nazara/Graphics/Material.hpp>
#include <Nazara/Graphics/MaterialSettings.hpp>
#include <Nazara/Graphics/ReflectedShader/ViewerData.hpp>
#include <Nazara/Renderer/GpuCommandBufferBuilder.hpp>
#include <Nazara/Renderer/GpuResources.hpp>
#include <Nazara/Renderer/GpuUploadPool.hpp>
#include <NazaraUtils/StackVector.hpp>

namespace Nz
{
	ViewerInstance::ViewerInstance() :
	m_invProjectionMatrix(Matrix4f::Identity()),
	m_invViewProjMatrix(Matrix4f::Identity()),
	m_invViewMatrix(Matrix4f::Identity()),
	m_projectionMatrix(Matrix4f::Identity()),
	m_viewProjMatrix(Matrix4f::Identity()),
	m_viewMatrix(Matrix4f::Identity()),
	m_targetSize(Vector2f::Zero()),
	m_eyePosition(Vector3f::Zero()),
	m_dataInvalidated(true),
	m_isZReversed(false),
	m_farPlane(-1.f),
	m_nearPlane(-1.f)
	{
		m_viewerDataBuffer = Graphics::Instance()->GetGpuDevice()->InstantiateBuffer(ShaderReflect::ViewerDataStorage::Size, BufferUsage::UniformBuffer | BufferUsage::DeviceLocal);
		m_viewerDataBuffer->UpdateDebugName("Viewer data");
	}

	void ViewerInstance::OnTransfer(GpuResources& renderResources, GpuCommandBufferBuilder& builder)
	{
		if (!m_dataInvalidated)
			return;

		auto& allocation = renderResources.GetUploadPool().Allocate(ShaderReflect::ViewerDataStorage::Size);

		ShaderReflect::ViewerDataView viewerData(allocation.mappedPtr);
		viewerData.eyePosition() = m_eyePosition;
		viewerData.invRenderTargetSize() = 1.0f / m_targetSize;
		viewerData.renderTargetSize() = m_targetSize;

		viewerData.invProjectionMatrix() = m_invProjectionMatrix;
		viewerData.invViewMatrix() = m_invViewMatrix;
		viewerData.invViewProjMatrix() = m_invViewProjMatrix;
		viewerData.projectionMatrix() = m_projectionMatrix;
		viewerData.viewProjMatrix() = m_viewProjMatrix;
		viewerData.viewMatrix() = m_viewMatrix;

		viewerData.nearPlane() = m_nearPlane;
		viewerData.farPlane() = m_farPlane;

		viewerData.frustumPlanes()

		float* frustumPlanesPtr = AccessByOffset<float*>(allocation.mappedPtr, viewerDataOffsets.frustumPlaneOffset);
		static_assert(sizeof(Planef) == 4 * sizeof(float));
		std::memcpy(frustumPlanesPtr, m_frustum.GetPlanes().data(), 6 * 4 * sizeof(float));

		AccessByOffset<float&>(allocation.mappedPtr, viewerDataOffsets.nearPlaneOffset) = m_nearPlane;
		AccessByOffset<float&>(allocation.mappedPtr, viewerDataOffsets.farPlaneOffset) = m_farPlane;

		builder.CopyBuffer(allocation, m_viewerDataBuffer.get());

		m_dataInvalidated = false;
	}
}
