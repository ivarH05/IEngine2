#version 330 core

in vec2 uv;
uniform sampler2D screenTexture;
uniform float threshold = 0.65;
out vec4 FragColor;

void main()
{
	vec2 texel = 1.0 / vec2(textureSize(screenTexture, 0));
	vec3 highlights = vec3(0.0);
	for (int y = 0; y < 2; ++y)
	{
		for (int x = 0; x < 2; ++x)
		{
			vec3 color = texture(screenTexture, uv + (vec2(x, y) - 0.5) * texel).rgb;
			float brightness = dot(color, vec3(0.2126, 0.7152, 0.0722));
			highlights += color * smoothstep(threshold, threshold + 0.15, brightness);
		}
	}
	FragColor = vec4(highlights * 0.25, 1.0);
}
