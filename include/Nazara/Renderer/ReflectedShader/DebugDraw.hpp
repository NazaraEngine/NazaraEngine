// this file was automatically generated and should not be edited

#pragma once

#ifndef NAZARA_RENDERER_DEBUGDRAW_REFLECTION_HPP
#define NAZARA_RENDERER_DEBUGDRAW_REFLECTION_HPP

#include <NZSL/Math/Matrix.hpp>
#include <NZSL/Math/Vector.hpp>

namespace Nz::ShaderReflect
{
	class ViewerDataView
	{
		public:
			static constexpr std::size_t Size = 64;
			static constexpr std::size_t Alignment = 16;

			ViewerDataView(void* ptr) :
			m_basePtr(static_cast<std::uint8_t*>(ptr))
			{
			}

			nzsl::Matrix4f32& viewProjMatrix() { return *std::launder(reinterpret_cast<nzsl::Matrix4f32*>(&m_basePtr[0])); }
			const nzsl::Matrix4f32& viewProjMatrix() const { return *std::launder(reinterpret_cast<const nzsl::Matrix4f32*>(&m_basePtr[0])); }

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

#endif // NAZARA_RENDERER_DEBUGDRAW_REFLECTION_HPP
