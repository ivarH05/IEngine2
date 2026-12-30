#version 330 core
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

struct SurfaceData
{
	vec4 baseColor;
	vec3 worldPosition;
	vec3 worldNormal;
	float metallic;
	float smoothness;
};


in MeshData meshData;
uniform MaterialData materialData;

layout (location = 1) out vec4 sceneBaseColor;
layout (location = 3) out vec4 sceneWorldNormal;
layout (location = 4) out vec4 sceneWorldPosition;
layout (location = 5) out vec4 sceneMaterial;


vec4 GetAlbedo()
{
	vec4 baseColor = texture(materialData.baseColor, meshData.uv);
	return materialData.albedo * baseColor;
}

SurfaceData GetSurface()
{
	return SurfaceData(
		GetAlbedo(),
		meshData.worldPosition,
		normalize(meshData.worldNormal),
		clamp(materialData.metallic, 0.0, 1.0),
		clamp(materialData.smoothness, 0.0, 1.0));
}

void ApplyLighting(SurfaceData surface);

void main()
{
	SurfaceData surface = GetSurface();

	sceneBaseColor = surface.baseColor;
	sceneWorldNormal = vec4(surface.worldNormal, 1.0);
	sceneWorldPosition = vec4(surface.worldPosition, 1.0);
	sceneMaterial = vec4(surface.metallic, surface.smoothness, 0.0, 1.0);

	ApplyLighting(surface);
}
