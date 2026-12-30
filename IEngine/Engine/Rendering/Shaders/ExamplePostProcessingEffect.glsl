#version 330 core

in vec2 uv;
uniform sampler2D screenTexture;

out vec4 FragColor;

void main()
{
	float blue = texture(screenTexture, uv).b;
	FragColor = vec4(0.0, 0.0, blue, 1.0);
}
