#version 330 core

// Baseado no shader "Primitives" da Scene1 (mesma entrada, mesmos uniforms model/view/projection),
// com duas adicoes opcionais: repeticao de textura (fTileS/fTileT, como em Scene0/Textured.vert)
// e iluminacao (variaveis normal/FragPos como em Common/Light.vert).

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoord;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

uniform float fTileS = 1.0f;
uniform float fTileT = 1.0f;

out vec3 Normal;
out vec2 TexCoord;
out vec3 FragPos;

void main()
{
	// Matriz normal: correta mesmo com escala nao uniforme (ex.: arvores)
	Normal = mat3(transpose(inverse(model))) * aNormal;

	FragPos = vec3(model * vec4(aPos, 1.0));

	TexCoord = vec2(aTexCoord.s * fTileS, aTexCoord.t * fTileT);

	gl_Position = projection * view * model * vec4(aPos, 1.0);
}
