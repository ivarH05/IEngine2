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

float GetDepth(vec2 position)
{
	float rawDepth = texture(depthTexture, position).r;
	return nearPlane * farPlane / (farPlane - rawDepth * (farPlane - nearPlane));
}

void main()
{
	vec2 left = vec2(uv.x - 0.005, uv.y);
	vec2 right = vec2(uv.x + 0.005, uv.y);

	float red = texture(screenTexture, left).r;
	float green = texture(screenTexture, uv).g;
	float blue = texture(screenTexture, right).b;

	FragColor = vec4(red, green, blue, 1.0);
}
