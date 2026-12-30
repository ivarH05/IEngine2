#pragma once
#include "Graphics.h"
#include "Input.h"
#include "GameObject.h"
#include "Transform.h"
#include "MeshRenderer.h"
#include "SpriteRenderer.h"
#include "Pointer.h"
#include "MonoBehaviourManager.h"
#include "ObjectManager.h"
#include "Time.h"
#include "Camera.h"
#include "PointLight.h"
#include "DirectionalLight.h"
#include "Texture2D.h"
#include "Button.h"
#include "UIEventSystem.h"
#include <iostream>
#include <string>
#include "TextArea.h"
#include "SampleCameraMover.h"
#include "SampleFPSCounter.h"
#include "PostProcessingEffect.h"

using namespace IEngine;

int main()
{
	if (!Graphics::Initialize(1280, 720, "IEngine"))
		return -1;
	Graphics::SetAmbientLight(Color(0.15f, 0.17f, 0.25f));
	Graphics::AddPostProcessingEffect(new PostProcessingEffect("Engine/Rendering/PostProcessingShaders/Effects/DistanceFog.glsl"));
	Pointer<PostProcessingEffect> bloom = new PostProcessingEffect();
	bloom->SetUniform("threshold", 0.45f);
	bloom->SetUniform("intensity", 0.3f);
	const std::string shaderDir = "Engine/Rendering/PostProcessingShaders/Passes/";
	bloom->AddPass(shaderDir + "BrightPass.glsl", 2);
	constexpr int levelCount = 4;
	constexpr int passesPerLevel = 3;
	for (int level = 0; level < levelCount; ++level)
	{
		const int divisor = 2 << level;
		if (level > 0)
			bloom->AddPass(shaderDir + "Downsample.glsl", divisor);
		bloom->AddPass(shaderDir + "GaussianBlur.glsl", divisor)->SetUniform("direction", Vector2(1.0f, 0.0f));
		bloom->AddPass(shaderDir + "GaussianBlur.glsl", divisor)->SetUniform("direction", Vector2(0.0f, 1.0f));
	}
	for (int level = levelCount - 2; level >= 0; --level)
	{
		const int divisor = 2 << level;
		bloom->AddPass(shaderDir + "Upsample.glsl", divisor);
		bloom->AddPass(shaderDir + "Combine.glsl", divisor, { { "baseTexture", 2 + passesPerLevel * level } })->SetUniform("intensity", 0.5f);
	}
	bloom->AddPass(shaderDir + "Upsample.glsl");
	bloom->AddPass(shaderDir + "Combine.glsl", 1, { { "baseTexture", -1 } });
	Graphics::AddPostProcessingEffect(bloom);
	Graphics::AddPostProcessingEffect(new PostProcessingEffect("Engine/Rendering/PostProcessingShaders/Effects/ChromaticAberration.glsl"));
	//Graphics::AddPostProcessingEffect(new PostProcessingEffect("Engine/Rendering/PostProcessingShaders/Effects/GammaCorrection.glsl"));

	Pointer<Mesh> mesh = Mesh::Cube();

	Pointer<Material> material1 = new Material();
	material1->SetUniform("materialData.baseColor", new Texture2D("Engine/Rendering/Sprites/Circle.png"));
	material1->SetTransparency(true);
	material1->SetUniform("materialData.albedo", Color::White());
	material1->SetUniform("materialData.smoothness", 0.1f);
	material1->SetUniform("materialData.metallic", 0.0f);

	Pointer<Material> material2 = new Material();
	material2->SetUniform("materialData.albedo", Color::White());
	material2->SetUniform("materialData.smoothness", 1.0f);
	material2->SetUniform("materialData.metallic", 1.0f);

	Pointer<Material> material3 = new Material();
	material3->SetUniform("materialData.albedo", Color::White());
	material3->SetUniform("materialData.smoothness", 1.0f);
	material3->SetUniform("materialData.metallic", 0.0f);


	Pointer<GameObject> object = new GameObject();
	object->AddComponent<MeshRenderer>();
	object->GetComponent<MeshRenderer>()->SetMaterial(material1.Get());
	object->GetComponent<MeshRenderer>()->SetMesh(mesh);
	object->transform->name = "Object 0";

	Pointer<GameObject> textArea = GameObject::Create2D();
	textArea->transform->SetPosition(Vector3(160, 685, 0));
	Pointer<TextArea> text = textArea->AddComponent<TextArea>();
	text->GetRectTransform()->SetSize(Vector2(300, 50));
	text->SetFontSize(10);
	textArea->AddComponent<SampleFPSCounter>();

	Pointer<GameObject> object1 = new GameObject();
	object1->AddComponent<MeshRenderer>();
	object1->GetComponent<MeshRenderer>()->SetMaterial(material2.Get());
	object1->GetComponent<MeshRenderer>()->SetMesh(mesh);
	object1->transform->name = "Object 1";
	object1->transform->SetParent(object->transform);
	object1->transform->SetLocalEulerAngles(Vector3(0.0f, 90.0f, 0.0f));
	object1->transform->SetLocalPosition(Vector3(0.0f, 0.5f, 0.0f));
	object1->transform->SetLocalScale(Vector3(0.5f, 0.5f, 0.5f));

	Pointer<GameObject> object2 = new GameObject();
	object2->AddComponent<MeshRenderer>();
	object2->GetComponent<MeshRenderer>()->SetMaterial(material3.Get());
	object2->GetComponent<MeshRenderer>()->SetMesh(mesh);
	object2->transform->SetEulerAngles(Vector3(0, 45, 0));
	object2->transform->name = "Object 2";

	Pointer<GameObject> object3 = GameObject::Create2D();
	object3->AddComponent<SpriteRenderer>();
	object3->GetComponent<SpriteRenderer>()->SetSprite("Engine/Rendering/Sprites/Circle.png");
	object3->AddComponent<Button>();

	Pointer<GameObject> camera = new GameObject();
	camera->AddComponent<Camera>();
	camera->transform->SetPosition(Vector3(0, 0, 5));
	camera->AddComponent<SampleCameraMover>();

	Pointer<GameObject> sun = new GameObject();
	sun->AddComponent<DirectionalLight>();
	sun->GetComponent<DirectionalLight>()->SetBrightness(0.5f);
	sun->transform->SetEulerAngles(Vector3(-50.0f, 30.0f, 0.0f));

	Pointer<GameObject> light = new GameObject();
	light->AddComponent<PointLight>();
	light->GetComponent<PointLight>()->SetBrightness(3.5f);
	light->GetComponent<PointLight>()->SetColor(Color(0.8f, 0.75f, 0.2f));
	light->transform->SetPosition(Vector3(2.0f, 0, 1));


	Pointer<GameObject> light2 = new GameObject();
	light2->AddComponent<PointLight>();
	light2->GetComponent<PointLight>()->SetBrightness(8.0f);
	light2->GetComponent<PointLight>()->SetColor(Color(0.2f, 0.45f, 1.0f));
	light2->transform->SetPosition(Vector3(-3.0f, 0, 1));

	Vector3 rot = Vector3::Zero();

	while (Graphics::IsWindowOpen())
	{
		Time::Tick();
		Graphics::PollEvents();
		Input::Tick();

		MonoBehaviourManager::UpdateComponents();
		UIEventSystem::Tick();
		MonoBehaviourManager::LateUpdateComponents();
		/// TODO: Implemend a FixedUpdate cycle
		MonoBehaviourManager::FixedUpdateComponents();

		Graphics::BeginFrame();
		MonoBehaviourManager::RenderComponents();
		Graphics::EndFrame();

		ObjectManager::ProcessDestructionQueue();
	}

	Graphics::Shutdown();
	return 0;
}