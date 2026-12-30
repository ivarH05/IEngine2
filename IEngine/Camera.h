#include "MonoBehaviour.h"
#include "Matrix4x4.h"

namespace IEngine
{
	class Camera : public MonoBehaviour<Camera>
	{
	public:
		void Start();
		~Camera();

		float GetFieldOfView() const;
		void SetFieldOfView(float value);
		float GetNearPlane() const;
		void SetNearPlane(float value);
		float GetFarPlane() const;
		void SetFarPlane(float value);

		static Matrix4x4 GetViewMatrix();
		static Matrix4x4 GetProjectionMatrix();
		static Vector3 GetPosition();
		static void GetClipPlanes(float& nearPlane, float& farPlane);

	private:
		float _fieldOfView = 60.0f;
		float _nearPlane = 0.01f;
		float _farPlane = 1000.0f;
	};
}