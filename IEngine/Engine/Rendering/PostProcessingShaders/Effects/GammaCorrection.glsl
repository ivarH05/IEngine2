#version 330 core

in vec2 uv;
uniform sampler2D screenTexture;
uniform float gamma = 2.2;

out vec4 FragColor;

void main()
{
	// apply gamma correction (assume ambientColor, diffuseColor and specColor
	// have been linearized, i.e. have no gamma correction in them)
	vec3 colorGammaCorrected = pow(texture(screenTexture, uv).rgb, vec3(1.0 / gamma));
	// use the gamma corrected color in the fragment
	FragColor = vec4(colorGammaCorrected, 1.0);
}
