#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;

uniform mat4 transformMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

out vec3 worldPosition;
out vec3 worldNormal;

void main()
{
    vec4 worldPosition4 = transformMatrix * vec4(aPos, 1.0);
    worldPosition = worldPosition4.xyz;
    worldNormal = transpose(inverse(mat3(transformMatrix))) * aNormal;
    gl_Position = projectionMatrix * viewMatrix * worldPosition4;
}