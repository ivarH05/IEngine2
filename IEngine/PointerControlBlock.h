#pragma once
#include <type_traits>

namespace IEngine
{
	// forward decl
	template <typename T>
	struct Pointer;

	class Object;

	template <typename T>
	class PointerControlBlock
	{
	public:
		PointerControlBlock(T* object);
		~PointerControlBlock();

		void Destroy();
		void Disassemble();
		void AddLink();
		void RemoveLink();

		T* _target = nullptr;
		int _linkCount = 0;

	private:
		bool _isDestroying = false;
	};
}

#include "PointerControlBlock.inl"