#include "Exer2.h"
#include <cstdlib>
#include <ctime>

Exer2::Exer2()
{
	// Cria a camera
	pCamera = NULL;
	pCamera = new CCamera(glm::vec3(0.0f, 6.0f, 18.0f));
	pCamera->MovementSpeed = 100.0f;

	// Cria o Timer
	pTimer = NULL;
	pTimer = new CTimer();
	pTimer->Init();

	// Cria gerenciador de impressao de texto na tela
	pText = NULL;
	pText = new CText();
	pText->InitTextManager();

	// Cria os shaders
	pShader = NULL;
	pShader = new CShader();
	pShader->LoadShader("Grid", "Scenes/Common/grid.vert", "Scenes/Common/grid.frag");
	pShader->LoadShader("Axis", "Scenes/Common/axis.vert", "Scenes/Common/axis.frag");
	pShader->LoadShader("Text2D", "Scenes/Common/Text2D.vert", "Scenes/Common/Text2D.frag");
	pShader->LoadShader("Primitives", "Scenes/Common/Primitives.vert", "Scenes/Common/Primitives.frag");

	// Cria o gerenciador de grid e axis
	pGridAxis = NULL;
	pGridAxis = new CGridAxis(50.0f);
	bShowGrid = true;

	// Esta cena nao usa texturas
	pTextures = NULL;

	// Cubo de tamanho 1
	cube.generateCube(CUBE_SIZE);
	cube.setupBuffers();

	// Semente aleatoria diferente a cada execucao
	srand((unsigned int)time(NULL));

	iRestarts = 0;
	ResetSimulation();
}

Exer2::~Exer2()
{
	cube.cleanup();

	if (pCamera)
	{
		delete pCamera;
		pCamera = NULL;
	}

	if (pShader)
	{
		delete pShader;
		pShader = NULL;
	}

	if (pGridAxis)
	{
		delete pGridAxis;
		pGridAxis = NULL;
	}

	if (pTextures)
	{
		delete pTextures;
		pTextures = NULL;
	}

	if (pTimer)
	{
		delete pTimer;
		pTimer = NULL;
	}

	if (pText)
	{
		delete pText;
		pText = NULL;
	}
}

void Exer2::ResetSimulation()
{
	for (int i = 0; i < NUM_PILES; i++)
		piles[i].clear();

	fSpawnTimer = 0.0f;
	iTotalCubes = 0;
}

void Exer2::SpawnCube()
{
	// Pilhas que ainda tem espaco
	int available[NUM_PILES];
	int numAvailable = 0;
	for (int i = 0; i < NUM_PILES; i++)
		if ((int)piles[i].size() < MAX_PER_PILE)
			available[numAvailable++] = i;

	// Todas completas: reinicia a simulacao
	if (numAvailable == 0)
	{
		iRestarts++;
		std::cout << "Todas as pilhas estao completas - reiniciando a simulacao (reinicio " << iRestarts << ")" << std::endl;
		ResetSimulation();
		return;
	}

	// Sorteia uma das pilhas disponiveis e uma cor aleatoria
	int pile = available[rand() % numAvailable];
	glm::vec3 color((float)rand() / RAND_MAX, (float)rand() / RAND_MAX, (float)rand() / RAND_MAX);

	piles[pile].push_back(color);
	iTotalCubes++;

	std::cout << std::format("Cubo {0:2d} -> pilha {1} (altura {2}) cor ({3:.2f}, {4:.2f}, {5:.2f})",
		iTotalCubes, pile, (int)piles[pile].size(), color.r, color.g, color.b) << std::endl;
}

void Exer2::DrawScene(float deltaTime)
{
	// Update timer (must be called at start of frame)
	pTimer->Update();

	// Simulacao: 1 cubo a cada 1 segundo (acumula o tempo dos quadros; nao perde tempo se um quadro demorar)
	fSpawnTimer += deltaTime;
	while (fSpawnTimer >= SPAWN_INTERVAL)
	{
		fSpawnTimer -= SPAWN_INTERVAL;
		SpawnCube();
	}

	// Clear the color and depth buffers
	glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glm::mat4 projection = glm::perspective(glm::radians(pCamera->Zoom), ASPECT_RATIO, Z_NEAR, Z_FAR);
	glm::mat4 view = pCamera->GetViewMatrix();

	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	if (bShowGrid)
	{
		// Draw the 3D grid
		pShader->Use("Grid");
		pShader->SetMat4("uProj", projection);
		pShader->SetMat4("uView", view);
		pShader->SetFloat("uGridSpacing", 1.0f);
		pShader->SetFloat("uFadeStart", 18.f);
		pShader->SetFloat("uFadeEnd", 100.f);
		pShader->SetVec3("uCamPos", pCamera->Position);
		pGridAxis->DrawGrid();
		// Draw the 3D axis
		pShader->Use("Axis");
		pShader->SetMat4("uProj", projection);
		pShader->SetMat4("uView", view);
		pGridAxis->DrawAxis();
	}

	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//                               DESENHA OS OBJETOS DA CENA (INICIO)
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	pShader->Use("Primitives");
	pShader->SetMat4("projection", projection);
	pShader->SetMat4("view", view);
	pShader->SetBool("isLighted", true);
	pShader->SetVec3("lightPos", glm::vec3(8.0f, 25.0f, 20.0f));
	pShader->SetVec3("viewPos", pCamera->Position);
	pShader->SetVec3("lightColor", glm::vec3(1.0f, 1.0f, 1.0f));
	pShader->SetFloat("ambientStrenght", 0.45f);
	pShader->SetBool("isTextured", false);

	// Desenha as pilhas. Pilha i fica em x = (i - 2) * espacamento (centralizadas na origem).
	// O cubo k (k = 0 e o de baixo) tem o centro em y = k * tamanho + tamanho / 2, ou seja,
	// apoia exatamente em cima do cubo anterior (sem folga nem sobreposicao).
	for (int i = 0; i < NUM_PILES; i++)
	{
		for (size_t k = 0; k < piles[i].size(); k++)
		{
			glm::mat4 model = glm::mat4(1.0f);
			model = glm::translate(model, glm::vec3((i - (NUM_PILES - 1) / 2.0f) * PILE_SPACING,
													k * CUBE_SIZE + CUBE_SIZE / 2.0f,
													0.0f));
			pShader->SetMat4("model", model);
			pShader->SetVec4("Color", glm::vec4(piles[i][k], 1.0f));
			cube.render();
		}
	}

	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//                               DESENHA OS OBJETOS DA CENA (FIM)
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Draw text on the screen (disable depth test and use orthographic projection)
	glDisable(GL_DEPTH_TEST);
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	projection = glm::ortho(0.0f, static_cast<float>(SCR_WIDTH), 0.0f, static_cast<float>(SCR_HEIGHT));

	pShader->Use("Text2D");
	pShader->SetMat4("projection", projection);
	pShader->SetVec3("textColor", 1.0f, 1.0f, 0.0f);

	pText->RenderText("Exercicio 2 - Empilhamento de cubos   [1-4: troca de exercicio | G: grid]", 5.0f, 700.0f, 0.4f);
	pText->RenderText(std::format("Cubos: {0}/{1}   Proximo cubo em: {2:.1f}s   Reinicios: {3}",
		iTotalCubes, NUM_PILES * MAX_PER_PILE, SPAWN_INTERVAL - fSpawnTimer, iRestarts), 5.0f, 670.0f, 0.4f);

	std::string sPiles = "Pilhas:";
	for (int i = 0; i < NUM_PILES; i++)
		sPiles += std::format("  P{0}: {1}/{2}", i, (int)piles[i].size(), MAX_PER_PILE);
	pText->RenderText(sPiles, 5.0f, 640.0f, 0.4f);

	pShader->SetVec3("textColor", 1.0f, 1.0f, 1.0f);
	pText->RenderText(std::format("CamPosition\tx: {0:.2f} \t y: {1:.2f} \t z: {2:.2f}", pCamera->Position.x, pCamera->Position.y, pCamera->Position.z), 5.0f, 100.0f, 0.3f);
	pText->RenderText(std::format("CamFoward\tx: {0:.2f} \t y: {1:.2f} \t z: {2:.2f}", pCamera->Front.x, pCamera->Front.y, pCamera->Front.z), 5.0f, 80.0f, 0.3f);

	pText->RenderText(std::format("FPS: {0:.0f}\tDeltatime: {1:.2f}ms\tTimer: {2:.2f}s", pTimer->GetFPS(), pTimer->GetDeltaTime(), pTimer->GetTime() / 1000), 5.0f, 10.0f, 0.3f);
	glEnable(GL_DEPTH_TEST);
}


void Exer2::ProcessSceneInput(GLFWwindow* window, float deltaTime)
{
	InputManager& input = InputManager::GetInstance();

	// Liga/desliga o grid
	if (input.IsKeyJustPressed(GLFW_KEY_G))
		bShowGrid = !bShowGrid;

	// Camera movement
	if (input.IsKeyPressed(GLFW_KEY_W))
		pCamera->ProcessKeyboard(FORWARD, deltaTime);
	if (input.IsKeyPressed(GLFW_KEY_S))
		pCamera->ProcessKeyboard(BACKWARD, deltaTime);
	if (input.IsKeyPressed(GLFW_KEY_A))
		pCamera->ProcessKeyboard(LEFT, deltaTime);
	if (input.IsKeyPressed(GLFW_KEY_D))
		pCamera->ProcessKeyboard(RIGHT, deltaTime);
	if (input.IsKeyPressed(GLFW_KEY_E))
		pCamera->ProcessKeyboard(UP, deltaTime);
	if (input.IsKeyPressed(GLFW_KEY_Q))
		pCamera->ProcessKeyboard(DOWN, deltaTime);

	// Increase/decrease movement speed
	if (input.IsKeyPressed(GLFW_KEY_LEFT_SHIFT))
		pCamera->MovementSpeed = SPEED_MULTIPLIER;
	else
		pCamera->MovementSpeed = SPEED;

	// Process mouse movement
	glm::vec2 mouseDelta = input.GetMouseDelta();
	if (mouseDelta.x != 0.0f || mouseDelta.y != 0.0f)
	{
		pCamera->ProcessMouseMovement(mouseDelta.x, mouseDelta.y);
	}

	// Process scroll
	float scrollOffset = input.GetScrollOffset();
	if (scrollOffset != 0.0f)
	{
		pCamera->ProcessMouseScroll(scrollOffset);
	}
}
