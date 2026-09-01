#pragma once
#include "Engine/CSceneBase.h"
#include "Engine/CCamera.h"
#include "Engine/CShader.h"
#include "Engine/CTextures.h"
#include "Engine/CTimer.h"
#include "Engine/CText.h"

#include "Engine/CPrimitives.h"

// Exercicio 3 - Casa, terreno e caixas com texturas (pasta Exer3)
class Exer3 : public CSceneBase
{
public:
		Exer3();
		~Exer3();

		virtual void DrawScene(float deltaTime);
		virtual void ProcessSceneInput(GLFWwindow* window, float deltaTime);

		// Monta a geometria da casa usando as regioes (quadrantes) do atlas CasaAtlas.jpg
		void BuildHouse();

		// Desenha uma caixa (cubo texturizado) apoiada no terreno
		void DrawCrate(glm::vec3 pos, float size, float rotY);

private:

	// Camera
	CCamera* pCamera;

	// Shader
	CShader* pShader;

	// Textures: 0 = atlas da casa, 1 = grama, 2 = caixa
	CTextures* pTextures;

	// Timer
	CTimer* pTimer;

	// Texto
	CText* pText;

	// Geometria
	CPrimitives cube, plane, house;
};
