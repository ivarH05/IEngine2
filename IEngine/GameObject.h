#pragma once
#include <iostream>
#include <string>
#include <vector>

#include "Vector3.h"
#include "Matrix4x4.h"
#include "Object.h"
#include "Pointer.h"

namespace IEngine
{
	class Transform;
	class Component;

	class GameObject : public Object
	{
	public:
		GameObject();
		void OnDestroy() override;
		static Pointer<GameObject> Create2D();

		template <typename T>
		Pointer<T> AddComponent();

		template <typename T>
		Pointer<T> GetComponent();

		const Pointer<Transform> transform;

	private:
		explicit GameObject(Pointer<Transform> transform);

		std::vector<Pointer<Component>> _components;
	};
}

#include "GameObject.inl"