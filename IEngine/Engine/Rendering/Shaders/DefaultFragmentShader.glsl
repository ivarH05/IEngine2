#version 330 core

in vec3 worldPosition;
in vec3 worldNormal;

const int MAX_POINT_LIGHTS = 16;
uniform int pointLightCount;

struct LightSourceData
{
	vec3 position;
	vec3 color;
	float brightness;
};

uniform LightSourceData pointLights[MAX_POINT_LIGHTS];

out vec4 FragColor;

void main()
{
	vec3 normal = normalize(worldNormal);

	vec3 lighting = vec3(0.08f, 0.08f, 0.12f); // ambient light
	for (int i = 0; i < pointLightCount; ++i)
	{
		vec3 toLight = pointLights[i].position - worldPosition;

		float squareMagnitude = dot(toLight, toLight); // Somehow the OpenGL variant of SquareMagnitude
		float magnitude = sqrt(squareMagnitude);
		vec3 lightDirection = toLight / magnitude;
		float diffuse = max(dot(normal, lightDirection), 0.0);
		float intensity = max(pointLights[i].brightness, 0.0) / 100.0;

		float attenuation = intensity / (1.0 + 0.1 * magnitude + 0.05 * squareMagnitude);
		lighting += pointLights[i].color * diffuse * attenuation;
	}

	FragColor = vec4(clamp(lighting, 0.0, 1.0), 1.0);
}