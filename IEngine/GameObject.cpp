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

	Pointer<GameObject> GameObject::Create2D()
	{
		return new GameObject(new RectTransform());
	}
}