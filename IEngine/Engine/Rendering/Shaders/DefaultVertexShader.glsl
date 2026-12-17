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

    vec4 worldPosition4 = modelMatrix * vec4(aPos, 1.0);
    meshData.worldPosition = worldPosition4.xyz;
    meshData.worldNormal = transpose(inverse(mat3(modelMatrix))) * aNormal;
    vec4 viewPosition4 = viewMatrix * worldPosition4;
    meshData.viewPosition = viewPosition4.xyz;
    meshData.viewNormal = transpose(inverse(mat3(viewMatrix))) * meshData.worldNormal;
    vec4 clipPosition = projectionMatrix * viewPosition4;
    vec3 normalizedDevicePosition = clipPosition.xyz / clipPosition.w;
    meshData.screenPosition = vec3(
        (normalizedDevicePosition.xy + vec2(1.0)) / vec2(screenMatrix[0][0], screenMatrix[1][1]),
        normalizedDevicePosition.z);
    gl_Position = clipPosition;
}