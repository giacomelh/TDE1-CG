#version 330 core

// Baseado no shader "Primitives" da Scene1 (cor solida ou textura), com iluminacao opcional
// usando o mesmo modelo de Phong de Common/Light.frag (ambiente + difusa + especular).

out vec4 FragColor;

in vec3 Normal;
in vec2 TexCoord;
in vec3 FragPos;

uniform sampler2D Texture0;
uniform vec4 Color = vec4(1.0, 1.0, 1.0, 1.0);
uniform bool isTextured = false;

// Iluminacao (mesmos nomes de Light.frag)
uniform bool isLighted = false;
uniform vec3 lightPos;
uniform vec3 viewPos;
uniform vec3 lightColor = vec3(1.0, 1.0, 1.0);
uniform float ambientStrenght = 0.3;

vec3 CalculateColorFromLight()
{
	// Reflexao ambiente
	vec3 ambient = ambientStrenght * lightColor;

	// Reflexao difusa
	vec3 norm = normalize(Normal);
	vec3 lightDir = normalize(lightPos - FragPos);
	float diff = max(dot(norm, lightDir), 0.0);
	vec3 diffuse = diff * lightColor;

	// Reflexao especular
	vec3 viewDir = normalize(viewPos - FragPos);
	vec3 reflectDir = reflect(-lightDir, norm);
	float spec = pow(max(dot(viewDir, reflectDir), 0.0), 8);
	vec3 specular = 0.3 * spec * lightColor;

	return ambient + diffuse + specular;
}

void main()
{
	vec4 base;
	if (isTextured)
		base = texture(Texture0, TexCoord);
	else
		base = Color;

	if (isLighted)
		FragColor = vec4(min(base.rgb * CalculateColorFromLight(), vec3(1.0)), base.a);
	else
		FragColor = base;
}
