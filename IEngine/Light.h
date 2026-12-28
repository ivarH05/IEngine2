#pragma once
#include "MonoBehaviour.h"
#include "LightSourceData.h"
#include "Color.h"
#include <vector>

namespace IEngine
{
	class Light : public MonoBehaviour<Light>
	{
	public:
		void Awake();
		void OnDestruction() override;

		virtual LightSourceData GetLightSourceData() const;
	};
}