#version 330 core

out vec2 uv;

void main()
{
	vec2 position;
	switch (gl_VertexID)
	{
		case 0: position = vec2(-1.0, -1.0); break;
		case 1: position = vec2( 1.0, -1.0); break;
		case 2: position = vec2( 1.0,  1.0); break;

		case 3: position = vec2(-1.0, -1.0); break;
		case 4: position = vec2( 1.0,  1.0); break;
		case 5: position = vec2(-1.0,  1.0); break;
	}

	uv = position * 0.5 + 0.5;
	gl_Position = vec4(position, 0.0, 1.0);
}
