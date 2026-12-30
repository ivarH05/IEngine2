#version 330 core

in vec2 uv;
uniform sampler2D screenTexture;
uniform sampler2D baseColorTexture;
uniform sampler2D lightingTexture;
uniform sampler2D depthTexture;
uniform sampler2D worldNormalTexture;
uniform sampler2D worldPositionTexture;
uniform sampler2D materialTexture;

struct WorldData
{
	vec3 ambientLight;
	vec3 cameraPosition;
};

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
	FragColor = vec4(texture(screenTexture, uv).r, 0.0f, 0.0f, 1.0f);
}
