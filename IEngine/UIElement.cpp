#include "UIElement.h"
#include "UIEventSystem.h"

namespace IEngine
{
	void UIElement::Awake()
	{
		_meshRenderer = gameObject->GetComponent<MeshRenderer>();
		if (_meshRenderer == nullptr)
			_meshRenderer = gameObject->AddComponent<MeshRenderer>();
		UIEventSystem::Register(Pointer<UIElement>(this));
		OnAwake();
	}

	void UIElement::OnDestruction()
	{
		UIEventSystem::Unregister(Pointer<UIElement>(this));
		OnUIDestruction();
	}
}
