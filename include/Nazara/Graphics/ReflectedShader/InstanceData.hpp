// this file was automatically generated and should not be edited

#pragma once

#ifndef NAZARA_RENDERER_INSTANCEDATA_REFLECTION_HPP
#define NAZARA_RENDERER_INSTANCEDATA_REFLECTION_HPP

#include <NZSL/Math/Matrix.hpp>
#include <NZSL/Math/Vector.hpp>

namespace Nz::ShaderReflect
{
	class InstanceDataView
	{
		public:
			static constexpr std::size_t Size = 128;
			static constexpr std::size_t Alignment = 16;

			InstanceDataView(void* ptr) :
			m_basePtr(static_cast<std::uint8_t*>(ptr))
			{
			}

			nzsl::Matrix4f32& worldMatrix() { return *std::launder(reinterpret_cast<nzsl::Matrix4f32*>(&m_basePtr[0])); }
			const nzsl::Matrix4f32& worldMatrix() const { return *std::launder(reinterpret_cast<const nzsl::Matrix4f32*>(&m_basePtr[0])); }

			nzsl::Matrix4f32& invWorldMatrix() { return *std::launder(reinterpret_cast<nzsl::Matrix4f32*>(&m_basePtr[64])); }
			const nzsl::Matrix4f32& invWorldMatrix() const { return *std::launder(reinterpret_cast<const nzsl::Matrix4f32*>(&m_basePtr[64])); }

		private:
			std::uint8_t* m_basePtr;
	};

	class InstanceDataStorage : public InstanceDataView
	{
		public:
			InstanceDataStorage() :
			InstanceDataView(&m_storage[0])
			{
			}

		private:
			alignas(InstanceDataView::Alignment) std::uint8_t m_storage[InstanceDataView::Size];
	};
}

#endif // NAZARA_RENDERER_INSTANCEDATA_REFLECTION_HPP
