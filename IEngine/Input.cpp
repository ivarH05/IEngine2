#include "Input.h"
#include "Graphics.h"
#include <GLFW/glfw3.h>
#include <array>

namespace IEngine
{
	namespace
	{
		std::array<bool, GLFW_KEY_LAST + 1> _currentKeys = {};
		std::array<bool, GLFW_KEY_LAST + 1> _previousKeys = {};
		std::array<bool, GLFW_MOUSE_BUTTON_LAST + 1> _currentMouseButtons = {};
		std::array<bool, GLFW_MOUSE_BUTTON_LAST + 1> _previousMouseButtons = {};
	}

	void Input::Tick()
	{
		_previousKeys = _currentKeys;
		_previousMouseButtons = _currentMouseButtons;

		GLFWwindow* window = Graphics::GetWindow();
		for (int key = 0; key <= GLFW_KEY_LAST; ++key)
			_currentKeys[key] = window != nullptr && glfwGetKey(window, key) == GLFW_PRESS;

		for (int button = 0; button <= GLFW_MOUSE_BUTTON_LAST; ++button)
			_currentMouseButtons[button] = window != nullptr && glfwGetMouseButton(window, button) == GLFW_PRESS;
	}

	bool Input::GetKey(const KeyCode key)
	{
		const int keyCode = static_cast<int>(key);
		return keyCode >= 0 && keyCode <= GLFW_KEY_LAST && _currentKeys[keyCode];
	}

	bool Input::GetKeyDown(const KeyCode key)
	{
		const int keyCode = static_cast<int>(key);
		return keyCode >= 0 && keyCode <= GLFW_KEY_LAST && _currentKeys[keyCode] && !_previousKeys[keyCode];
	}

	bool Input::GetKeyUp(const KeyCode key)
	{
		const int keyCode = static_cast<int>(key);
		return keyCode >= 0 && keyCode <= GLFW_KEY_LAST && !_currentKeys[keyCode] && _previousKeys[keyCode];
	}

	Vector2 Input::GetMousePosition()
	{
		GLFWwindow* window = Graphics::GetWindow();
		if (window == nullptr)
			return Vector2::Zero();

		int windowWidth = 0;
		int windowHeight = 0;
		int framebufferWidth = 0;
		int framebufferHeight = 0;
		glfwGetWindowSize(window, &windowWidth, &windowHeight);
		glfwGetFramebufferSize(window, &framebufferWidth, &framebufferHeight);
		if (windowWidth <= 0 || windowHeight <= 0 || framebufferWidth <= 0 || framebufferHeight <= 0)
			return Vector2::Zero();

		double x;
		double y;
		glfwGetCursorPos(window, &x, &y);
		const float scaleX = static_cast<float>(framebufferWidth) / windowWidth;
		const float scaleY = static_cast<float>(framebufferHeight) / windowHeight;
		return Vector2(
			static_cast<float>(x) * scaleX,
			static_cast<float>(framebufferHeight) - static_cast<float>(y) * scaleY);
	}

	bool Input::GetMouseButton(const int button)
	{
		return button >= 0 && button <= GLFW_MOUSE_BUTTON_LAST && _currentMouseButtons[button];
	}

	bool Input::GetMouseButtonDown(const int button)
	{
		return button >= 0 && button <= GLFW_MOUSE_BUTTON_LAST && _currentMouseButtons[button] && !_previousMouseButtons[button];
	}

	bool Input::GetMouseButtonUp(const int button)
	{
		return button >= 0 && button <= GLFW_MOUSE_BUTTON_LAST && !_currentMouseButtons[button] && _previousMouseButtons[button];
	}
}
