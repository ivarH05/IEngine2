#version 330 core

in vec2 uv;
uniform sampler2D screenTexture;
out vec4 FragColor;

void main()
{
	vec2 texel = 1.0 / vec2(textureSize(screenTexture, 0));
	vec4 color = vec4(0.0);
	for (int y = 0; y < 2; ++y)
		for (int x = 0; x < 2; ++x)
			color += texture(screenTexture, uv + (vec2(x, y) - 0.5) * texel);
	FragColor = color * 0.25;
}
