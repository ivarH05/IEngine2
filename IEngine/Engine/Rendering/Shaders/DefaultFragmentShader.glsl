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

struct MeshData
{
	vec3 localPosition;
	vec3 worldPosition;
	vec3 viewPosition;
	vec3 screenPosition;
	vec3 localNormal;
	vec3 worldNormal;
	vec3 viewNormal;
	vec2 uv;
};

struct MaterialData
{
	sampler2D baseColor;
	vec4 albedo;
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


in MeshData meshData;
uniform MaterialData materialData;
uniform WorldData worldData;

layout (location = 0) out vec4 FragColor;
layout (location = 1) out vec4 sceneBaseColor;
layout (location = 2) out vec4 sceneLighting;
layout (location = 3) out vec4 sceneWorldNormal;
layout (location = 4) out vec4 sceneWorldPosition;
layout (location = 5) out vec4 sceneMaterial;


vec4 GetAlbedo()
{
	vec4 baseColor = texture(materialData.baseColor, meshData.uv);
	return materialData.albedo * baseColor;
}

LightingData GetLighting(LightSourceData light, vec3 lightDirection, float attenuation)
{
	vec3 albedo = GetAlbedo().rgb;

	vec3 normal = normalize(meshData.worldNormal);
	vec3 viewDirection = normalize(worldData.cameraPosition - meshData.worldPosition);
	float diffuse = max(dot(normal, lightDirection), 0.0);

	float fresnel = 0.04 + 0.96 * pow(1.0 - max(dot(normal, viewDirection), 0.0), 5.0);
	float metallic = clamp(materialData.metallic, 0.0, 1.0);
	float smoothness = clamp(materialData.smoothness, 0.0, 1.0);
	float specularPower = mix(8.0, 512.0, smoothness);

	vec3 halfVector = lightDirection + viewDirection;
	float halfMagnitudeSquared = dot(halfVector, halfVector);
	vec3 halfDirection = halfMagnitudeSquared > 0.000001
		? halfVector * inversesqrt(halfMagnitudeSquared)
		: normal;

	float specular = diffuse > 0.0
		? pow(max(dot(normal, halfDirection), 0.0), specularPower)
		: 0.0;

	float diffuseContribution = diffuse * (1.0 - metallic);
	float specularStrength = fresnel + (1.0 - fresnel) * metallic;

	vec3 shaded = light.color * (diffuseContribution * albedo + specular * specularStrength) * attenuation;
	vec3 incoming = light.color * diffuse * attenuation;
	return LightingData(shaded, incoming);
}

LightingData GetPointLightLighting(LightSourceData light)
{
	vec3 toLight = light.position - meshData.worldPosition;
	float lightDistanceSquared = dot(toLight, toLight);
	vec3 lightDirection = toLight / max(sqrt(lightDistanceSquared), 0.0001);
	return GetLighting(light, lightDirection, light.brightness / (1.0 + lightDistanceSquared));
}

LightingData GetDirectionalLightLighting(LightSourceData light)
{
	return GetLighting(light, -normalize(light.direction), light.brightness);
}

LightingData CalculateLightProperties()
{
	LightingData lighting = LightingData(worldData.ambientLight * GetAlbedo().rgb, worldData.ambientLight);

	int lightCount = clamp(worldData.lightSourceCount, 0, MAX_LIGHT_SOURCES);
	for (int i = 0; i < lightCount; ++i)
	{
		LightSourceData light = worldData.lightSources[i];
		LightingData contribution = LightingData(vec3(0.0), vec3(0.0));
		if (light.type == LIGHT_TYPE_POINT)
			contribution = GetPointLightLighting(light);
		else if (light.type == LIGHT_TYPE_DIRECTIONAL)
			contribution = GetDirectionalLightLighting(light);
		lighting.shaded += contribution.shaded;
		lighting.incoming += contribution.incoming;
	}

	return lighting;
}

void main()
{
	vec4 baseColor = GetAlbedo();
	LightingData lighting = CalculateLightProperties();
	vec4 colorLinear = vec4(lighting.shaded, baseColor.a);

	// apply gamma correction (assume ambientColor, diffuseColor and specColor
	// have been linearized, i.e. have no gamma correction in them)
	vec3 colorGammaCorrected = pow(colorLinear.rgb, vec3(1.0 / 2.2));
	// use the gamma corrected color in the fragment
	FragColor = vec4(colorGammaCorrected, colorLinear.a);
	sceneBaseColor = baseColor;
	sceneLighting = vec4(lighting.incoming, baseColor.a);
	sceneWorldNormal = vec4(normalize(meshData.worldNormal), 1.0);
	sceneWorldPosition = vec4(meshData.worldPosition, 1.0);
	sceneMaterial = vec4(clamp(materialData.metallic, 0.0, 1.0), clamp(materialData.smoothness, 0.0, 1.0), 0.0, 1.0);
}
