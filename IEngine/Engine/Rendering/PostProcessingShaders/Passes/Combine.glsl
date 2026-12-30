#version 330 core

in vec2 uv;
uniform sampler2D screenTexture;
uniform sampler2D baseTexture;
uniform float intensity = 1.0;
out vec4 FragColor;

void main()
{
	vec4 base = texture(baseTexture, uv);
	vec3 addition = texture(screenTexture, uv).rgb;
	FragColor = vec4(base.rgb + addition * intensity, base.a);
}
