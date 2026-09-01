#pragma once
#include "Engine/CSceneBase.h"
#include "Engine/CCamera.h"
#include "Engine/CGridAxis.h"
#include "Engine/CShader.h"
#include "Engine/CTextures.h"
#include "Engine/CTimer.h"
#include "Engine/CText.h"

#include "Engine/CPrimitives.h"
#include "Engine/CCasaLoader.h"

// Exercicio 4 - Loader do objeto descrito em Casa.txt
class Exer4 : public CSceneBase
{
public:
		Exer4();
		~Exer4();

		virtual void DrawScene(float deltaTime);
		virtual void ProcessSceneInput(GLFWwindow* window, float deltaTime);

private:

	// Camera
	CCamera* pCamera;

	// Axis
	CGridAxis* pGridAxis;

	// Shader
	CShader* pShader;

	// Textures: 0 = CasaTex.jpg (textura da casa), 1 = grama
	CTextures* pTextures;

	// Timer
	CTimer* pTimer;

	// Texto
	CText* pText;

	// Casa lida de Casa.txt em tempo de execucao
	CCasaLoader loader;	// le Casa.txt
	CPrimitives casa;	// malha da casa
	bool bCasaLoaded;

	// Terreno
	CPrimitives plane;

	bool bShowGrid;
};
