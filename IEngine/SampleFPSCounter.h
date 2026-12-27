#pragma once
#include "MonoBehaviour.h"
#include "TextArea.h"
#include "Time.h"

using namespace IEngine;

class SampleFPSCounter :
    public MonoBehaviour<SampleFPSCounter>
{
private:
	Pointer<TextArea> _textArea;
public:
	void Awake()
	{
		_textArea = gameObject->GetComponent<TextArea>();
	}

	void Update()
	{
		float fps = 1.0f / Time::GetDeltaTime();
		_textArea->SetText("FPS: " + std::to_string(static_cast<int>(fps)));
	}
};
