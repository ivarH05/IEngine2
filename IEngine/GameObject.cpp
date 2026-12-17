#include "GameObject.h"
#include "Transform.h"
#include "RectTransform.h"

namespace IEngine
{

	GameObject::GameObject()
		: GameObject(new Transform())
	{ }

	GameObject::GameObject(Pointer<Transform> transform)
		: transform(transform)
	{
		_components.push_back(Pointer<Component>(transform));
		transform->InitializeComponent(Pointer<GameObject>(this));
	}

	void GameObject::OnDestroy()
	{
		std::vector<Pointer<GameObject>> children;
		for (int i = 0; i < transform->ChildCount(); ++i)
		{
			Pointer<Transform> childTransform = transform->GetChildAt(i);
			if (childTransform != nullptr && childTransform->gameObject != nullptr)
				children.push_back(childTransform->gameObject);
		}

		for (auto& child : children)
			Object::DestroyImmediate(Pointer<Object>(child));

		for (auto& component : _components)
			Object::DestroyImmediate(Pointer<Object>(component));
	}

	Pointer<GameObject> GameObject::Create2D()
	{
		return new GameObject(new RectTransform());
	}
}