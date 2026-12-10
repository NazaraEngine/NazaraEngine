// this file was automatically generated and should not be edited

#pragma once

#ifndef NAZARA_RENDERER_LIGHTDATA_REFLECTION_HPP
#define NAZARA_RENDERER_LIGHTDATA_REFLECTION_HPP

#include <NZSL/Math/Matrix.hpp>
#include <NZSL/Math/Vector.hpp>

namespace Nz::ShaderReflect
{
	class DirectionalLightView
	{
		public:
			static constexpr std::size_t Size = 40;
			static constexpr std::size_t Alignment = 16;

			DirectionalLightView(void* ptr) :
			m_basePtr(static_cast<std::uint8_t*>(ptr))
			{
			}

			nzsl::Vector3f32& color() { return *std::launder(reinterpret_cast<nzsl::Vector3f32*>(&m_basePtr[0])); }
			const nzsl::Vector3f32& color() const { return *std::launder(reinterpret_cast<const nzsl::Vector3f32*>(&m_basePtr[0])); }

			nzsl::Vector3f32& direction() { return *std::launder(reinterpret_cast<nzsl::Vector3f32*>(&m_basePtr[16])); }
			const nzsl::Vector3f32& direction() const { return *std::launder(reinterpret_cast<const nzsl::Vector3f32*>(&m_basePtr[16])); }

			float& ambientFactor() { return *std::launder(reinterpret_cast<float*>(&m_basePtr[28])); }
			const float& ambientFactor() const { return *std::launder(reinterpret_cast<const float*>(&m_basePtr[28])); }

			float& diffuseFactor() { return *std::launder(reinterpret_cast<float*>(&m_basePtr[32])); }
			const float& diffuseFactor() const { return *std::launder(reinterpret_cast<const float*>(&m_basePtr[32])); }

			Nz::UInt32& shadowIndex() { return *std::launder(reinterpret_cast<Nz::UInt32*>(&m_basePtr[36])); }
			const Nz::UInt32& shadowIndex() const { return *std::launder(reinterpret_cast<const Nz::UInt32*>(&m_basePtr[36])); }

		private:
			std::uint8_t* m_basePtr;
	};

	class DirectionalLightStorage : public DirectionalLightView
	{
		public:
			DirectionalLightStorage() :
			DirectionalLightView(&m_storage[0])
			{
			}

		private:
			alignas(DirectionalLightView::Alignment) std::uint8_t m_storage[DirectionalLightView::Size];
	};
	class DirectionalLightsView
	{
		public:
			static constexpr std::size_t Size = 64;
			static constexpr std::size_t Alignment = 16;

			DirectionalLightsView(void* ptr) :
			m_basePtr(static_cast<std::uint8_t*>(ptr))
			{
			}

			Nz::UInt32& lightCount() { return *std::launder(reinterpret_cast<Nz::UInt32*>(&m_basePtr[0])); }
			const Nz::UInt32& lightCount() const { return *std::launder(reinterpret_cast<const Nz::UInt32*>(&m_basePtr[0])); }

			DirectionalLightStorage*& lights() { return *std::launder(reinterpret_cast<DirectionalLightStorage**>(&m_basePtr[16])); }
			const DirectionalLightStorage*& lights() const { return *std::launder(reinterpret_cast<const DirectionalLightStorage**>(&m_basePtr[16])); }

		private:
			std::uint8_t* m_basePtr;
	};

	class DirectionalLightsStorage : public DirectionalLightsView
	{
		public:
			DirectionalLightsStorage() :
			DirectionalLightsView(&m_storage[0])
			{
			}

		private:
			alignas(DirectionalLightsView::Alignment) std::uint8_t m_storage[DirectionalLightsView::Size];
	};
}

#endif // NAZARA_RENDERER_LIGHTDATA_REFLECTION_HPP
