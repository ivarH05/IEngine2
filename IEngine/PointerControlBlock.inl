#pragma once
#include <type_traits>
#include "PointerControlBlock.h"
#include "Object.h"

namespace IEngine
{

	template <typename T>
	PointerControlBlock<T>::PointerControlBlock(T* object) : _linkCount(0), _target(object)
	{
		static_assert(!std::is_abstract<T>::value, "Type cannot be abstract");
		static_assert(std::is_base_of_v<Object, T>, "T must inherit from Object");
	}

	template <typename T>
	PointerControlBlock<T>::~PointerControlBlock()
	{
		if (_target != nullptr)
			Destroy();
	}

	template <typename T>
	void PointerControlBlock<T>::Destroy()
	{
		if (_target == nullptr || _isDestroying)
			return;

		_isDestroying = true;
		T* target = _target;
		target->InvokeOnDestroy();
		_target = nullptr;
		delete target;
		_isDestroying = false;
	}

	template <typename T>
	void PointerControlBlock<T>::Disassemble()
	{
		_target = nullptr;
	}


	template <typename T>
	void PointerControlBlock<T>::AddLink()
	{
		_linkCount++;
	}

	template <typename T>
	void PointerControlBlock<T>::RemoveLink()
	{
		_linkCount--;

		if (_linkCount > 0 || _isDestroying)
			return;

		if (_target != nullptr)
			Destroy();

		if (_linkCount <= 0)
			delete this;
	}
}