#version 330 core
const int MAX_LIGHT_SOURCES = 16;
const int LIGHT_TYPE_POINT = 0;
const int LIGHT_TYPE_DIRECTIONAL = 1;

struct LightSourceData
{
	vec3 position;
	vec3 direction;
	vec3 color;
	float brightness;
	int type;
};

// Must match the declaration in every surface shader that calls ApplyLighting.
struct SurfaceData
{
	vec4 baseColor;
	vec3 worldPosition;
	vec3 worldNormal;
	float metallic;
	float smoothness;
};

struct LightingData
{
	vec3 shaded;
	vec3 incoming;
};

struct WorldData
{
	vec3 ambientLight;
	vec3 cameraPosition;
	LightSourceData lightSources[MAX_LIGHT_SOURCES];
	int lightSourceCount;
};


uniform WorldData worldData;

layout (location = 0) out vec4 FragColor;
layout (location = 2) out vec4 sceneLighting;


LightingData GetLighting(SurfaceData surface, LightSourceData light, vec3 lightDirection, float attenuation)
{
	vec3 normal = surface.worldNormal;
	vec3 viewDirection = normalize(worldData.cameraPosition - surface.worldPosition);
	float diffuse = max(dot(normal, lightDirection), 0.0);

	float fresnel = 0.04 + 0.96 * pow(1.0 - max(dot(normal, viewDirection), 0.0), 5.0);
	float specularPower = mix(8.0, 512.0, surface.smoothness);

	vec3 halfVector = lightDirection + viewDirection;
	float halfMagnitudeSquared = dot(halfVector, halfVector);
	vec3 halfDirection = halfMagnitudeSquared > 0.000001
		? halfVector * inversesqrt(halfMagnitudeSquared)
		: normal;

	float specular = diffuse > 0.0
		? pow(max(dot(normal, halfDirection), 0.0), specularPower)
		: 0.0;

	float diffuseContribution = diffuse * (1.0 - surface.metallic);
	float specularStrength = fresnel + (1.0 - fresnel) * surface.metallic;

	vec3 shaded = light.color * (diffuseContribution * surface.baseColor.rgb + specular * specularStrength) * attenuation;
	vec3 incoming = light.color * diffuse * attenuation;
	return LightingData(shaded, incoming);
}

LightingData GetPointLightLighting(SurfaceData surface, LightSourceData light)
{
	vec3 toLight = light.position - surface.worldPosition;
	float lightDistanceSquared = dot(toLight, toLight);
	vec3 lightDirection = toLight / max(sqrt(lightDistanceSquared), 0.0001);
	return GetLighting(surface, light, lightDirection, light.brightness / (1.0 + lightDistanceSquared));
}

LightingData GetDirectionalLightLighting(SurfaceData surface, LightSourceData light)
{
	return GetLighting(surface, light, -normalize(light.direction), light.brightness);
}

LightingData CalculateLightProperties(SurfaceData surface)
{
	LightingData lighting = LightingData(worldData.ambientLight * surface.baseColor.rgb, worldData.ambientLight);

	int lightCount = clamp(worldData.lightSourceCount, 0, MAX_LIGHT_SOURCES);
	for (int i = 0; i < lightCount; ++i)
	{
		LightSourceData light = worldData.lightSources[i];
		LightingData contribution = LightingData(vec3(0.0), vec3(0.0));
		if (light.type == LIGHT_TYPE_POINT)
			contribution = GetPointLightLighting(surface, light);
		else if (light.type == LIGHT_TYPE_DIRECTIONAL)
			contribution = GetDirectionalLightLighting(surface, light);
		lighting.shaded += contribution.shaded;
		lighting.incoming += contribution.incoming;
	}

	return lighting;
}

void ApplyLighting(SurfaceData surface)
{
	LightingData lighting = CalculateLightProperties(surface);
	FragColor = vec4(lighting.shaded, surface.baseColor.a);
	sceneLighting = vec4(lighting.incoming, surface.baseColor.a);
}
