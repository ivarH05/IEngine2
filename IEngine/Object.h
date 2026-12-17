#pragma once
#include "PointerControlBlock.h"

namespace IEngine
{
	template <typename T>
	struct Pointer;

	class Object
	{
	public:
		Object();
		virtual ~Object();
		const std::size_t guid;

		static void Destroy(Pointer<Object> object);
		static void DestroyImmediate(Pointer<Object> object);

		PointerControlBlock<Object>* _controlBlock;

		virtual void OnDestroy() {}

	private:
		template <typename T>
		friend class PointerControlBlock;

		void InvokeOnDestroy();
		bool _isDestroying = false;
	};
}