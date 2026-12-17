#include "Object.h"
#include "ObjectManager.h"
#include "Pointer.h"

namespace IEngine
{
	Object::Object() : _controlBlock(nullptr), guid(ObjectManager::GenerateGUID()) {}

	void Object::Destroy(Pointer<Object> object)
	{
		ObjectManager::Destroy(object);
	}

	void Object::DestroyImmediate(Pointer<Object> object)
	{
		if (object == nullptr)
			return;

		object.GetControlBlock()->Destroy();
	}

	void Object::InvokeOnDestroy()
	{
		if (_isDestroying)
			return;

		_isDestroying = true;
		OnDestroy();
	}

	Object::~Object()
	{
		if (_controlBlock != nullptr)
			_controlBlock->Disassemble();
	}
}