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
};

in MeshData meshData;
uniform MaterialData materialData;

layout (location = 0) out vec4 FragColor;
layout (location = 1) out vec4 sceneBaseColor;
layout (location = 2) out vec4 sceneLighting;


vec4 GetAlbedo()
{
	vec4 baseColor = texture(materialData.baseColor, meshData.uv);
	return materialData.albedo * baseColor;
}

void main()
{
	vec4 colorLinear = GetAlbedo();

	// apply gamma correction (assume ambientColor, diffuseColor and specColor
	// have been linearized, i.e. have no gamma correction in them)
	vec3 colorGammaCorrected = pow(vec3(colorLinear), vec3(1.0 / 2.2));

	// use the gamma corrected color in the fragment
	FragColor = vec4(colorGammaCorrected, colorLinear.a);
	sceneBaseColor = colorLinear;
	sceneLighting = vec4(1.0, 1.0, 1.0, colorLinear.a);
}
