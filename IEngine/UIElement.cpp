#include "UIElement.h"

namespace IEngine
{
	void UIElement::OnAwake()
	{
	}

	void UIElement::Awake()
	{
		_meshRenderer = gameObject->GetComponent<MeshRenderer>();
		if (_meshRenderer == nullptr)
			_meshRenderer = gameObject->AddComponent<MeshRenderer>();
		OnAwake();
	}
}
