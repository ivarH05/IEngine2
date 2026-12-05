#include "MonoBehaviour.h"
#include "Color.h"
#include <vector>

namespace IEngine
{
	class PointLight : public MonoBehaviour<PointLight>
	{
	public:
		PointLight();
		~PointLight();

		float GetBrightness() const;
		void SetBrightness(float value);
		Color GetColor() const;
		void SetColor(const Color& value);

	private:
		float _brightness = 100.0f;
		Color _color = Color::White();
	};
}