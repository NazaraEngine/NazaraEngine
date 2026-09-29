// this file was automatically generated and should not be edited

#pragma once

#ifndef NAZARA_RENDERER_SKELETALDATA_REFLECTION_HPP
#define NAZARA_RENDERER_SKELETALDATA_REFLECTION_HPP

#include <NZSL/Math/Matrix.hpp>
#include <NZSL/Math/Vector.hpp>

namespace Nz::ShaderReflect
{
	class SkeletalDataView
	{
		public:
			static constexpr std::size_t Size = 16384;
			static constexpr std::size_t Alignment = 16;

			SkeletalDataView(void* ptr) :
			m_basePtr(static_cast<std::uint8_t*>(ptr))
			{
			}

			std::array<nzsl::Matrix4f32, 256>& jointMatrices() { return *std::launder(reinterpret_cast<std::array<nzsl::Matrix4f32, 256>*>(&m_basePtr[0])); }
			const std::array<nzsl::Matrix4f32, 256>& jointMatrices() const { return *std::launder(reinterpret_cast<const std::array<nzsl::Matrix4f32, 256>*>(&m_basePtr[0])); }

		private:
			std::uint8_t* m_basePtr;
	};

	class SkeletalDataStorage : public SkeletalDataView
	{
		public:
			SkeletalDataStorage() :
			SkeletalDataView(&m_storage[0])
			{
			}

		private:
			alignas(SkeletalDataView::Alignment) std::uint8_t m_storage[SkeletalDataView::Size];
	};
}

#endif // NAZARA_RENDERER_SKELETALDATA_REFLECTION_HPP
