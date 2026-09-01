#pragma once
#include "Engine/CSceneBase.h"
#include "Engine/CCamera.h"
#include "Engine/CGridAxis.h"
#include "Engine/CShader.h"
#include "Engine/CTextures.h"
#include "Engine/CTimer.h"
#include "Engine/CText.h"

#include "Engine/CPrimitives.h"

// Exercicio 2 - Empilhamento de cubos
//   - 5 pilhas, no maximo 10 cubos por pilha, cubos de tamanho 1
//   - 1 cubo novo (cor aleatoria) a cada 1 segundo, em uma pilha aleatoria que ainda nao esteja cheia
//   - quando as 5 pilhas estiverem completas, a simulacao reinicia
class Exer2 : public CSceneBase
{
public:
		Exer2();
		~Exer2();

		virtual void DrawScene(float deltaTime);
		virtual void ProcessSceneInput(GLFWwindow* window, float deltaTime);

		// Gera um cubo em uma pilha aleatoria (ou reinicia se todas estiverem cheias)
		void SpawnCube();

		// Esvazia todas as pilhas
		void ResetSimulation();

		static constexpr int NUM_PILES = 5;			// numero de pilhas
		static constexpr int MAX_PER_PILE = 10;		// capacidade de cada pilha
		static constexpr float CUBE_SIZE = 1.0f;	// tamanho do cubo
		static constexpr float PILE_SPACING = 1.5f;	// distancia entre o centro de pilhas vizinhas
		static constexpr float SPAWN_INTERVAL = 1.0f;	// segundos entre cubos

private:

	// Camera
	CCamera* pCamera;

	// Axis
	CGridAxis* pGridAxis;

	// Shader
	CShader* pShader;

	// Textures
	CTextures* pTextures;

	// Timer
	CTimer* pTimer;

	// Texto
	CText* pText;

	// Primitivas
	CPrimitives cube;

	// Dados da simulacao: a cor de cada cubo de cada pilha. O numero de cubos da pilha e piles[i].size().
	std::vector<glm::vec3> piles[NUM_PILES];

	float fSpawnTimer;		// tempo acumulado desde o ultimo cubo
	int iTotalCubes;		// cubos gerados desde o ultimo reinicio
	int iRestarts;			// quantas vezes a simulacao foi reiniciada
	bool bShowGrid;
};
