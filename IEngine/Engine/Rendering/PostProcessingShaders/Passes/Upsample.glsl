#version 330 core

in vec2 uv;
uniform sampler2D screenTexture;
out vec4 FragColor;

void main()
{
	vec2 texelDensity = 1.0 / vec2(textureSize(screenTexture, 0));
	vec4 color = vec4(0.0);
	for (int y = -1; y <= 1; ++y)
	{
		for (int x = -1; x <= 1; ++x)
		{
			vec2 offsetUV = uv + vec2(x, y) * texelDensity;
			vec4 screenColor = texture(screenTexture, offsetUV);
			color += screenColor * float((2 - abs(x)) * (2 - abs(y)));
		}
	}
	FragColor = color / 9.0;
}
