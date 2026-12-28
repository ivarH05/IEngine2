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

out vec4 FragColor;


vec4 GetAlbedo()
{
	vec4 baseColor = texture(materialData.baseColor, meshData.uv);
	return materialData.albedo * baseColor;
}

vec3 GetLighting(LightSourceData light, vec3 lightDirection, float attenuation)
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

	return light.color * (diffuseContribution * albedo + specular * specularStrength) * attenuation;
}

vec3 GetPointLightLighting(LightSourceData light)
{
	vec3 toLight = light.position - meshData.worldPosition;
	float lightDistanceSquared = dot(toLight, toLight);
	vec3 lightDirection = toLight / max(sqrt(lightDistanceSquared), 0.0001);
	return GetLighting(light, lightDirection, light.brightness / (1.0 + lightDistanceSquared));
}

vec3 GetDirectionalLightLighting(LightSourceData light)
{
	return GetLighting(light, -normalize(light.direction), light.brightness);
}

vec4 CalculateLightProperties()
{
	vec4 albedo = GetAlbedo();
	vec3 lighting = worldData.ambientLight * albedo.rgb;

	int lightCount = clamp(worldData.lightSourceCount, 0, MAX_LIGHT_SOURCES);
	for (int i = 0; i < lightCount; ++i)
	{
		LightSourceData light = worldData.lightSources[i];
		if (light.type == LIGHT_TYPE_POINT)
			lighting += GetPointLightLighting(light);
		else if (light.type == LIGHT_TYPE_DIRECTIONAL)
			lighting += GetDirectionalLightLighting(light);
	}

	return vec4(lighting, albedo.a);
}

void main()
{
	vec4 colorLinear = CalculateLightProperties();

	// apply gamma correction (assume ambientColor, diffuseColor and specColor
	// have been linearized, i.e. have no gamma correction in them)
	vec3 colorGammaCorrected = pow(colorLinear.rgb, vec3(1.0 / 2.2));
	// use the gamma corrected color in the fragment
	FragColor = vec4(colorGammaCorrected, colorLinear.a);
}
