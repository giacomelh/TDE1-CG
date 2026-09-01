#include "Exer4.h"

Exer4::Exer4()
{
	// Cria a camera (posicao e direcao parecidas com as da imagem de referencia)
	pCamera = NULL;
	pCamera = new CCamera(glm::vec3(-17.7f, 8.1f, 21.7f), glm::vec3(0.0f, 1.0f, 0.0f), -48.9f, -6.9f);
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

	// Cria o gerenciador de texturas (caminhos relativos a pasta do projeto)
	pTextures = NULL;
	pTextures = new CTextures();
	pTextures->LoadTextureAnisotropic(0, "Scenes/Exer4/CasaTex.jpg");
	pTextures->LoadTextureAnisotropic(1, "Scenes/Exer3/grama.bmp");

	// Terreno
	plane.generatePlane(1.0f, 1.0f);
	plane.setupBuffers();

	// LOADER: le o arquivo Casa.txt (posicoes e coordenadas de textura dos triangulos) e cria a malha
	bCasaLoaded = loader.Load("Scenes/Exer4/Casa.txt", casa);
	if (bCasaLoaded)
		casa.setupBuffers();
}

Exer4::~Exer4()
{
	plane.cleanup();
	casa.cleanup();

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

void Exer4::DrawScene(float deltaTime)
{
	// Update timer (must be called at start of frame)
	pTimer->Update();

	// Fundo preto, como na imagem de referencia
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glm::mat4 projection = glm::perspective(glm::radians(pCamera->Zoom), ASPECT_RATIO, Z_NEAR, Z_FAR);
	glm::mat4 view = pCamera->GetViewMatrix();
	glm::mat4 model = glm::mat4(1.0f);

	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//                               DESENHA OS OBJETOS DA CENA (INICIO)
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	pShader->Use("Primitives");
	pShader->SetMat4("projection", projection);
	pShader->SetMat4("view", view);
	pShader->SetBool("isLighted", false);
	pShader->SetBool("isTextured", true);
	pShader->SetInt("Texture0", 0);

	// Terreno de grama (um pouco abaixo de y = 0 para nao brigar com o grid)
	glActiveTexture(GL_TEXTURE0);
	pTextures->ApplyTexture(1);
	pShader->SetFloat("fTileS", 40.0f);
	pShader->SetFloat("fTileT", 40.0f);
	model = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, -0.02f, 0.0f));
	model = glm::scale(model, glm::vec3(100.0f, 1.0f, 100.0f));
	pShader->SetMat4("model", model);
	plane.render();
	pShader->SetFloat("fTileS", 1.0f);
	pShader->SetFloat("fTileT", 1.0f);

	// Casa carregada do arquivo
	if (bCasaLoaded)
	{
		glActiveTexture(GL_TEXTURE0);
		pTextures->ApplyTexture(0);
		pShader->SetMat4("model", glm::mat4(1.0f));
		casa.render();
	}

	// Grid e eixos (opcionais)
	if (bShowGrid)
	{
		pShader->Use("Grid");
		pShader->SetMat4("uProj", projection);
		pShader->SetMat4("uView", view);
		pShader->SetFloat("uGridSpacing", 1.0f);
		pShader->SetFloat("uFadeStart", 18.f);
		pShader->SetFloat("uFadeEnd", 100.f);
		pShader->SetVec3("uCamPos", pCamera->Position);
		pGridAxis->DrawGrid();

		pShader->Use("Axis");
		pShader->SetMat4("uProj", projection);
		pShader->SetMat4("uView", view);
		pGridAxis->DrawAxis();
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

	pText->RenderText("Exercicio 4 - Loader de Casa.txt   [1-4: troca de exercicio | G: grid | CapsLock: wireframe]", 5.0f, 700.0f, 0.4f);
	if (bCasaLoaded)
		pText->RenderText(std::format("Casa.txt: {0} vertices, {1} triangulos", casa.getVertices().size(), casa.getVertices().size() / 3), 5.0f, 670.0f, 0.4f);
	else
		pText->RenderText("ERRO: nao foi possivel ler Scenes/Exer4/Casa.txt", 5.0f, 670.0f, 0.4f);

	pShader->SetVec3("textColor", 1.0f, 1.0f, 1.0f);
	pText->RenderText(std::format("CamPosition\tx: {0:.2f} \t y: {1:.2f} \t z: {2:.2f}", pCamera->Position.x, pCamera->Position.y, pCamera->Position.z), 5.0f, 100.0f, 0.3f);
	pText->RenderText(std::format("CamFoward\tx: {0:.2f} \t y: {1:.2f} \t z: {2:.2f}", pCamera->Front.x, pCamera->Front.y, pCamera->Front.z), 5.0f, 80.0f, 0.3f);

	pText->RenderText(std::format("FPS: {0:.0f}\tDeltatime: {1:.2f}ms\tTimer: {2:.2f}s", pTimer->GetFPS(), pTimer->GetDeltaTime(), pTimer->GetTime() / 1000), 5.0f, 10.0f, 0.3f);
	glEnable(GL_DEPTH_TEST);
}


void Exer4::ProcessSceneInput(GLFWwindow* window, float deltaTime)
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
