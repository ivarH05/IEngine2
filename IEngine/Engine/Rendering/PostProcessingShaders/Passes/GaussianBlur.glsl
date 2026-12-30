#version 330 core

in vec2 uv;
uniform sampler2D screenTexture;
uniform vec2 direction = vec2(1.0, 0.0);
out vec4 FragColor;

void main()
{
	const float weights[5] = float[](0.227027, 0.1945946, 0.1216216, 0.054054, 0.016216);
	vec2 stepSize = direction / vec2(textureSize(screenTexture, 0));
	vec4 color = texture(screenTexture, uv) * weights[0];
	for (int i = 1; i <= 4; ++i)
		color += (texture(screenTexture, uv + stepSize * float(i)) +
			texture(screenTexture, uv - stepSize * float(i))) * weights[i];
	FragColor = color;
}
