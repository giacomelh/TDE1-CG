#pragma once
#include "Engine/CSceneBase.h"
#include "Engine/CCamera.h"
#include "Engine/CShader.h"
#include "Engine/CTextures.h"
#include "Engine/CTimer.h"
#include "Engine/CText.h"

#include "Engine/CPrimitives.h"

// Exercicio 1 - Cena com arvores e boneco de neve (somente primitivas basicas)
class Exer1 : public CSceneBase
{
public:
		Exer1();
		~Exer1();

		virtual void DrawScene(float deltaTime);
		virtual void ProcessSceneInput(GLFWwindow* window, float deltaTime);

		// Desenha uma arvore (tronco + 2 cones).
		// Posicao (x,y,z) = centro da base do tronco; escala (x,y,z) da arvore.
		void DrawTree(float posX, float posY, float posZ, float scaleX, float scaleY, float scaleZ);

		// Desenha o boneco de neve; fSwingAngle = inclinacao (graus) da esquerda para a direita
		void DrawSnowman(glm::vec3 pos, float fSwingAngle);

		// Desenha uma primitiva (unitaria) com transformacao e cor solida
		void DrawPart(CPrimitives& prim, const glm::mat4& model, const glm::vec4& color);

private:

	// Camera
	CCamera* pCamera;

	// Shader
	CShader* pShader;

	// Textures
	CTextures* pTextures;

	// Timer
	CTimer* pTimer;

	// Texto
	CText* pText;

	// Primitivas (todas unitarias: cubo de lado 1, esferas/cones/cilindros de raio 1 e altura 1)
	CPrimitives sphere, cylinder, cone, plane, flake;

	// Animacao do boneco de neve
	float fSwingTime;
	float fSwingAngle;

	// Neve caindo
	struct SnowFlake { float x, y, z, speed; };
	std::vector<SnowFlake> snow;
};
