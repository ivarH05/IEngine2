#pragma once
#include "MonoBehaviour.h"
#include "MeshRenderer.h"

namespace IEngine
{
    class UIElement :
		public MonoBehaviour<UIElement>
    {
    protected:
		Pointer<MeshRenderer> _meshRenderer = nullptr;
        virtual void OnAwake();

    public:
        void Awake();
    };
}
