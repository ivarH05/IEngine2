#include "Graphics.h"
#include "Input.h"
#include "GameObject.h"
#include "Transform.h"
#include "MeshRenderer.h"
#include "Pointer.h"
#include "MonoBehaviourManager.h"
#include "Time.h"

using namespace IEngine;

int main()
{
	if (!Graphics::Initialize(800, 600, "Triangle"))
		return -1;

	Pointer<Mesh> mesh = Mesh::Cube();
	Pointer<Material> material = new Material();

	Pointer<GameObject> object = new GameObject();
	object->AddComponent<MeshRenderer>();
	object->transform->name = "Object 0";

	object->GetComponent<MeshRenderer>()->SetMaterial(material.Get());
	object->GetComponent<MeshRenderer>()->SetMesh(mesh);

	Pointer<GameObject> object1 = new GameObject();
	object1->AddComponent<MeshRenderer>();
	object1->GetComponent<MeshRenderer>()->SetMaterial(material.Get());
	object1->GetComponent<MeshRenderer>()->SetMesh(mesh);
	object1->transform->name = "Object 1";
	object1->transform->SetParent(object->transform);
	object1->transform->SetLocalEulerAngles(Vector3(0.0f, 90.0f, 0.0f));
	object1->transform->SetLocalPosition(Vector3(0.0f, 0.5f, 0.0f));
	object1->transform->SetLocalScale(Vector3(0.5f, 0.5f, 0.5f));

	Pointer<GameObject> object2 = new GameObject();
	object2->AddComponent<MeshRenderer>();
	object2->GetComponent<MeshRenderer>()->SetMaterial(material.Get());
	object2->GetComponent<MeshRenderer>()->SetMesh(mesh.Get());
	object2->transform->name = "Object 2";

	Vector3 rot = Vector3::Zero();

	while (Graphics::IsWindowOpen())
	{
		Time::Tick();
		Graphics::PollEvents();
		Input::Tick();

		MonoBehaviourManager::UpdateComponents();
		MonoBehaviourManager::LateUpdateComponents();
		/// TODO: Implemend a FixedUpdate cycle
		MonoBehaviourManager::FixedUpdateComponents();

		Graphics::BeginFrame(0.1f, 0.1f, 0.15f, 1.0f, 0.0);
		MonoBehaviourManager::RenderComponents();
		Graphics::EndFrame();

		int framerate = (int)(1.0f / Time::GetDeltaTime());
		std::cout << "Framerate: " << framerate << std::endl;
		float moveSpeed = Time::GetDeltaTime();
		float scaleSpeed = Time::GetDeltaTime();
		float rotSpeed = Time::GetDeltaTime() * 100;

		Vector3 pos = object->transform->GetPosition();
		Vector3 scale = object->transform->GetLossyScale();

		if (Input::GetKey(KeyCode::W)) pos.y += moveSpeed;
		if (Input::GetKey(KeyCode::S)) pos.y -= moveSpeed;
		if (Input::GetKey(KeyCode::A)) pos.x -= moveSpeed;
		if (Input::GetKey(KeyCode::D)) pos.x += moveSpeed;

		if (Input::GetKey(KeyCode::Z)) pos.z -= moveSpeed;
		if (Input::GetKey(KeyCode::X)) pos.z += moveSpeed;

		if (Input::GetKey(KeyCode::Right)) scale.x += scaleSpeed;
		if (Input::GetKey(KeyCode::Left)) scale.x -= scaleSpeed;
		if (Input::GetKey(KeyCode::Up)) scale.y += scaleSpeed;
		if (Input::GetKey(KeyCode::Down)) scale.y -= scaleSpeed;
		if (Input::GetKey(KeyCode::Period)) scale.z += scaleSpeed;
		if (Input::GetKey(KeyCode::Comma)) scale.z -= scaleSpeed;

		if (Input::GetKey(KeyCode::Q)) rot.y += rotSpeed;
		if (Input::GetKey(KeyCode::E)) rot.y -= rotSpeed;
		if (Input::GetKey(KeyCode::I)) rot.x += rotSpeed;
		if (Input::GetKey(KeyCode::K)) rot.x -= rotSpeed;
		if (Input::GetKey(KeyCode::J)) rot.z += rotSpeed;
		if (Input::GetKey(KeyCode::L)) rot.z -= rotSpeed;

		object->transform->SetPosition(pos);
		object->transform->SetLocalEulerAngles(rot);
		object->transform->SetLossyScale(scale);
	}

	Graphics::Shutdown();
	return 0;
}