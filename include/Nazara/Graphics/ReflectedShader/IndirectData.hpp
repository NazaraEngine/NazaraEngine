// this file was automatically generated and should not be edited

#pragma once

#ifndef NAZARA_RENDERER_INDIRECTDATA_REFLECTION_HPP
#define NAZARA_RENDERER_INDIRECTDATA_REFLECTION_HPP

#include <NZSL/Math/Matrix.hpp>
#include <NZSL/Math/Vector.hpp>

namespace Nz::ShaderReflect
{
	class DrawIndirectCommandView
	{
		public:
			static constexpr std::size_t Size = 16;
			static constexpr std::size_t Alignment = 4;

			DrawIndirectCommandView(void* ptr) :
			m_basePtr(static_cast<std::uint8_t*>(ptr))
			{
			}

			Nz::UInt32& vertexCount() { return *std::launder(reinterpret_cast<Nz::UInt32*>(&m_basePtr[0])); }
			const Nz::UInt32& vertexCount() const { return *std::launder(reinterpret_cast<const Nz::UInt32*>(&m_basePtr[0])); }

			Nz::UInt32& instanceCount() { return *std::launder(reinterpret_cast<Nz::UInt32*>(&m_basePtr[4])); }
			const Nz::UInt32& instanceCount() const { return *std::launder(reinterpret_cast<const Nz::UInt32*>(&m_basePtr[4])); }

			Nz::UInt32& firstVertex() { return *std::launder(reinterpret_cast<Nz::UInt32*>(&m_basePtr[8])); }
			const Nz::UInt32& firstVertex() const { return *std::launder(reinterpret_cast<const Nz::UInt32*>(&m_basePtr[8])); }

			Nz::UInt32& firstInstance() { return *std::launder(reinterpret_cast<Nz::UInt32*>(&m_basePtr[12])); }
			const Nz::UInt32& firstInstance() const { return *std::launder(reinterpret_cast<const Nz::UInt32*>(&m_basePtr[12])); }

		private:
			std::uint8_t* m_basePtr;
	};

	class DrawIndirectCommandStorage : public DrawIndirectCommandView
	{
		public:
			DrawIndirectCommandStorage() :
			DrawIndirectCommandView(&m_storage[0])
			{
			}

		private:
			alignas(DrawIndirectCommandView::Alignment) std::uint8_t m_storage[DrawIndirectCommandView::Size];
	};
	class DrawIndexedIndirectCommandView
	{
		public:
			static constexpr std::size_t Size = 20;
			static constexpr std::size_t Alignment = 4;

			DrawIndexedIndirectCommandView(void* ptr) :
			m_basePtr(static_cast<std::uint8_t*>(ptr))
			{
			}

			Nz::UInt32& indexCount() { return *std::launder(reinterpret_cast<Nz::UInt32*>(&m_basePtr[0])); }
			const Nz::UInt32& indexCount() const { return *std::launder(reinterpret_cast<const Nz::UInt32*>(&m_basePtr[0])); }

			Nz::UInt32& instanceCount() { return *std::launder(reinterpret_cast<Nz::UInt32*>(&m_basePtr[4])); }
			const Nz::UInt32& instanceCount() const { return *std::launder(reinterpret_cast<const Nz::UInt32*>(&m_basePtr[4])); }

			Nz::UInt32& firstIndex() { return *std::launder(reinterpret_cast<Nz::UInt32*>(&m_basePtr[8])); }
			const Nz::UInt32& firstIndex() const { return *std::launder(reinterpret_cast<const Nz::UInt32*>(&m_basePtr[8])); }

			Nz::Int32& vertexOffset() { return *std::launder(reinterpret_cast<Nz::Int32*>(&m_basePtr[12])); }
			const Nz::Int32& vertexOffset() const { return *std::launder(reinterpret_cast<const Nz::Int32*>(&m_basePtr[12])); }

			Nz::UInt32& firstInstance() { return *std::launder(reinterpret_cast<Nz::UInt32*>(&m_basePtr[16])); }
			const Nz::UInt32& firstInstance() const { return *std::launder(reinterpret_cast<const Nz::UInt32*>(&m_basePtr[16])); }

		private:
			std::uint8_t* m_basePtr;
	};

	class DrawIndexedIndirectCommandStorage : public DrawIndexedIndirectCommandView
	{
		public:
			DrawIndexedIndirectCommandStorage() :
			DrawIndexedIndirectCommandView(&m_storage[0])
			{
			}

		private:
			alignas(DrawIndexedIndirectCommandView::Alignment) std::uint8_t m_storage[DrawIndexedIndirectCommandView::Size];
	};
}

#endif // NAZARA_RENDERER_INDIRECTDATA_REFLECTION_HPP
