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

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aUV;

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;
uniform mat4 screenMatrix;

out MeshData meshData;

void main()
{
    meshData.localPosition = aPos;
    meshData.localNormal = aNormal;
    meshData.uv = aUV;

    vec4 worldPosition = modelMatrix * vec4(aPos, 1.0);
    meshData.worldPosition = worldPosition.xyz;
    meshData.worldNormal = transpose(inverse(mat3(modelMatrix))) * aNormal;

    vec4 screenPosition = screenMatrix * worldPosition;

    meshData.screenPosition = vec3(screenPosition);

    gl_Position = screenPosition;
}
