#include "LightSourceData.h"

namespace IEngine
{
	LightSourceData::LightSourceData(const Vector3& position, const Color& color, float brightness)
		: position(position), color(color), brightness(brightness)
	{
	}
}
