#pragma once
#include "MonoBehaviour.h"
#include "MeshRenderer.h"
#include "RectTransform.h"

namespace IEngine
{
    class UIElement :
		public MonoBehaviour<UIElement>
    {
	protected:
		Pointer<MeshRenderer> _meshRenderer = nullptr;
		virtual void OnAwake() {}

	public:
		Pointer<RectTransform> GetRectTransform()
		{
			return transform.As<RectTransform>();
		}

		void Awake();

        virtual void Start() {}

        virtual void Update() {}

		virtual void OnMouseEnter() {}

		virtual void OnMouseExit() {}

		virtual void OnClick() {}

		virtual void OnUIDestruction() {}

		void OnDestruction() override final;
	};
}
