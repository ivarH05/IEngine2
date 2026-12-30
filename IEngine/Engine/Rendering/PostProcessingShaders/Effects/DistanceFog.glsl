#version 330 core

struct WorldData
{
	vec3 ambientLight;
	vec3 cameraPosition;
};

in vec2 uv;

uniform sampler2D screenTexture;
uniform sampler2D depthTexture;
uniform WorldData worldData;
uniform float nearPlane;
uniform float farPlane;

out vec4 FragColor;

float GetDepth()
{
	float rawDepth = texture(depthTexture, uv).r;
	return nearPlane * farPlane / (farPlane - rawDepth * (farPlane - nearPlane));
}

void main()
{
	float depth = GetDepth() / 10;
	float depthClamped = clamp(depth, 0.0, 1.0);

	FragColor = mix(texture(screenTexture, uv), vec4(worldData.ambientLight, 1.0), depthClamped);
}
