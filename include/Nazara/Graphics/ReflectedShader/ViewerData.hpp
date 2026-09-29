// this file was automatically generated and should not be edited

#pragma once

#ifndef NAZARA_RENDERER_VIEWERDATA_REFLECTION_HPP
#define NAZARA_RENDERER_VIEWERDATA_REFLECTION_HPP

#include <NZSL/Math/Matrix.hpp>
#include <NZSL/Math/Vector.hpp>

namespace Nz::ShaderReflect
{
	class ViewerDataView
	{
		public:
			static constexpr std::size_t Size = 516;
			static constexpr std::size_t Alignment = 16;

			ViewerDataView(void* ptr) :
			m_basePtr(static_cast<std::uint8_t*>(ptr))
			{
			}

			nzsl::Matrix4f32& projectionMatrix() { return *std::launder(reinterpret_cast<nzsl::Matrix4f32*>(&m_basePtr[0])); }
			const nzsl::Matrix4f32& projectionMatrix() const { return *std::launder(reinterpret_cast<const nzsl::Matrix4f32*>(&m_basePtr[0])); }

			nzsl::Matrix4f32& invProjectionMatrix() { return *std::launder(reinterpret_cast<nzsl::Matrix4f32*>(&m_basePtr[64])); }
			const nzsl::Matrix4f32& invProjectionMatrix() const { return *std::launder(reinterpret_cast<const nzsl::Matrix4f32*>(&m_basePtr[64])); }

			nzsl::Matrix4f32& viewMatrix() { return *std::launder(reinterpret_cast<nzsl::Matrix4f32*>(&m_basePtr[128])); }
			const nzsl::Matrix4f32& viewMatrix() const { return *std::launder(reinterpret_cast<const nzsl::Matrix4f32*>(&m_basePtr[128])); }

			nzsl::Matrix4f32& invViewMatrix() { return *std::launder(reinterpret_cast<nzsl::Matrix4f32*>(&m_basePtr[192])); }
			const nzsl::Matrix4f32& invViewMatrix() const { return *std::launder(reinterpret_cast<const nzsl::Matrix4f32*>(&m_basePtr[192])); }

			nzsl::Matrix4f32& viewProjMatrix() { return *std::launder(reinterpret_cast<nzsl::Matrix4f32*>(&m_basePtr[256])); }
			const nzsl::Matrix4f32& viewProjMatrix() const { return *std::launder(reinterpret_cast<const nzsl::Matrix4f32*>(&m_basePtr[256])); }

			nzsl::Matrix4f32& invViewProjMatrix() { return *std::launder(reinterpret_cast<nzsl::Matrix4f32*>(&m_basePtr[320])); }
			const nzsl::Matrix4f32& invViewProjMatrix() const { return *std::launder(reinterpret_cast<const nzsl::Matrix4f32*>(&m_basePtr[320])); }

			std::array<nzsl::Vector4f32, 6>& frustumPlanes() { return *std::launder(reinterpret_cast<std::array<nzsl::Vector4f32, 6>*>(&m_basePtr[384])); }
			const std::array<nzsl::Vector4f32, 6>& frustumPlanes() const { return *std::launder(reinterpret_cast<const std::array<nzsl::Vector4f32, 6>*>(&m_basePtr[384])); }

			nzsl::Vector2f32& renderTargetSize() { return *std::launder(reinterpret_cast<nzsl::Vector2f32*>(&m_basePtr[480])); }
			const nzsl::Vector2f32& renderTargetSize() const { return *std::launder(reinterpret_cast<const nzsl::Vector2f32*>(&m_basePtr[480])); }

			nzsl::Vector2f32& invRenderTargetSize() { return *std::launder(reinterpret_cast<nzsl::Vector2f32*>(&m_basePtr[488])); }
			const nzsl::Vector2f32& invRenderTargetSize() const { return *std::launder(reinterpret_cast<const nzsl::Vector2f32*>(&m_basePtr[488])); }

			nzsl::Vector3f32& eyePosition() { return *std::launder(reinterpret_cast<nzsl::Vector3f32*>(&m_basePtr[496])); }
			const nzsl::Vector3f32& eyePosition() const { return *std::launder(reinterpret_cast<const nzsl::Vector3f32*>(&m_basePtr[496])); }

			float& nearPlane() { return *std::launder(reinterpret_cast<float*>(&m_basePtr[508])); }
			const float& nearPlane() const { return *std::launder(reinterpret_cast<const float*>(&m_basePtr[508])); }

			float& farPlane() { return *std::launder(reinterpret_cast<float*>(&m_basePtr[512])); }
			const float& farPlane() const { return *std::launder(reinterpret_cast<const float*>(&m_basePtr[512])); }

		private:
			std::uint8_t* m_basePtr;
	};

	class ViewerDataStorage : public ViewerDataView
	{
		public:
			ViewerDataStorage() :
			ViewerDataView(&m_storage[0])
			{
			}

		private:
			alignas(ViewerDataView::Alignment) std::uint8_t m_storage[ViewerDataView::Size];
	};
}

#endif // NAZARA_RENDERER_VIEWERDATA_REFLECTION_HPP
