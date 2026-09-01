#include "Exer3.h"

Exer3::Exer3()
{
	// Cria a camera
	pCamera = NULL;
	pCamera = new CCamera(glm::vec3(-9.0f, 2.2f, 15.0f), glm::vec3(0.0f, 1.0f, 0.0f), -60.0f, -2.0f);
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
	pShader->LoadShader("Text2D", "Scenes/Common/Text2D.vert", "Scenes/Common/Text2D.frag");
	pShader->LoadShader("Primitives", "Scenes/Common/Primitives.vert", "Scenes/Common/Primitives.frag");

	// Cria o gerenciador de texturas (caminhos relativos a pasta do projeto)
	pTextures = NULL;
	pTextures = new CTextures();
	pTextures->LoadTextureAnisotropic(0, "Scenes/Exer3/CasaAtlas.jpg");
	pTextures->LoadTextureAnisotropic(1, "Scenes/Exer3/grama.bmp");
	pTextures->LoadTextureAnisotropic(2, "Scenes/Exer3/CRATE.BMP");

	// Primitivas
	cube.generateCube(1.0f);
	cube.setupBuffers();

	plane.generatePlane(1.0f, 1.0f);
	plane.setupBuffers();

	// Casa
	BuildHouse();
	house.setupBuffers();
}

Exer3::~Exer3()
{
	cube.cleanup();
	plane.cleanup();
	house.cleanup();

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

// O atlas CasaAtlas.jpg (512x512) tem 4 quadrantes:
//   superior esquerdo  = parede de madeira com a PORTA
//   superior direito   = telhado (telhas)
//   inferior esquerdo  = parede de madeira lisa
//   inferior direito   = parede de madeira com a JANELA (venezianas)
// As coordenadas de textura do OpenGL tem origem no canto inferior esquerdo (a imagem e invertida
// ao carregar), por isso o quadrante "superior" da imagem corresponde a v em [0.5, 1].
void Exer3::BuildHouse()
{
	house.clear();

	// Pequena folga para nao "vazar" pixels do quadrante vizinho (filtro linear / mipmap)
	const float e = 0.004f;
	struct Rect { float u0, v0, u1, v1; };
	const Rect DOOR   = { 0.0f + e, 0.5f + e, 0.5f - e, 1.0f - e };	// superior esquerdo
	const Rect ROOF   = { 0.5f + e, 0.5f + e, 1.0f - e, 1.0f - e };	// superior direito
	const Rect PLAIN  = { 0.0f + e, 0.0f + e, 0.5f - e, 0.5f - e };	// inferior esquerdo
	const Rect WINDOW = { 0.5f + e, 0.0f + e, 1.0f - e, 0.5f - e };	// inferior direito

	// Medidas da casa
	const float halfX = 5.0f;		// meia largura (eixo X)
	const float halfZ = 3.0f;		// meia profundidade (eixo Z)
	const float ridgeY = 5.8f;		// altura da cumeeira
	const float eaveY = 3.35f;		// altura da beirada do telhado
	const float eaveZ = 3.7f;		// beirada do telhado (sobra para fora das paredes)
	const float roofX = 5.6f;		// o telhado tambem avanca nas laterais

	// Altura em que o telhado encontra a parede (z = halfZ), para nao deixar frestas
	const float H = ridgeY - (ridgeY - eaveY) * (halfZ / eaveZ);

	auto uv = [](const Rect& r, float s, float t) { return glm::vec2(r.u0 + (r.u1 - r.u0) * s, r.v0 + (r.v1 - r.v0) * t); };

	// Parede frontal (z = +halfZ, voltada para +Z): metade esquerda com a janela, metade direita com a porta
	house.addQuad(glm::vec3(-halfX, 0, halfZ), uv(WINDOW, 0, 0), glm::vec3(0, 0, halfZ), uv(WINDOW, 1, 0),
				  glm::vec3(0, H, halfZ), uv(WINDOW, 1, 1), glm::vec3(-halfX, H, halfZ), uv(WINDOW, 0, 1));
	house.addQuad(glm::vec3(0, 0, halfZ), uv(DOOR, 0, 0), glm::vec3(halfX, 0, halfZ), uv(DOOR, 1, 0),
				  glm::vec3(halfX, H, halfZ), uv(DOOR, 1, 1), glm::vec3(0, H, halfZ), uv(DOOR, 0, 1));

	// Parede dos fundos (z = -halfZ, voltada para -Z): madeira lisa
	house.addQuad(glm::vec3(0, 0, -halfZ), uv(PLAIN, 0, 0), glm::vec3(-halfX, 0, -halfZ), uv(PLAIN, 1, 0),
				  glm::vec3(-halfX, H, -halfZ), uv(PLAIN, 1, 1), glm::vec3(0, H, -halfZ), uv(PLAIN, 0, 1));
	house.addQuad(glm::vec3(halfX, 0, -halfZ), uv(PLAIN, 0, 0), glm::vec3(0, 0, -halfZ), uv(PLAIN, 1, 0),
				  glm::vec3(0, H, -halfZ), uv(PLAIN, 1, 1), glm::vec3(halfX, H, -halfZ), uv(PLAIN, 0, 1));

	// Lateral esquerda (x = -halfX, voltada para -X): com janela
	house.addQuad(glm::vec3(-halfX, 0, -halfZ), uv(WINDOW, 0, 0), glm::vec3(-halfX, 0, halfZ), uv(WINDOW, 1, 0),
				  glm::vec3(-halfX, H, halfZ), uv(WINDOW, 1, 1), glm::vec3(-halfX, H, -halfZ), uv(WINDOW, 0, 1));

	// Lateral direita (x = +halfX, voltada para +X): madeira lisa
	house.addQuad(glm::vec3(halfX, 0, halfZ), uv(PLAIN, 0, 0), glm::vec3(halfX, 0, -halfZ), uv(PLAIN, 1, 0),
				  glm::vec3(halfX, H, -halfZ), uv(PLAIN, 1, 1), glm::vec3(halfX, H, halfZ), uv(PLAIN, 0, 1));

	// Empenas (triangulos entre a parede lateral e o telhado)
	house.addTriangle(glm::vec3(-halfX, H, -halfZ), uv(PLAIN, 0, 0.0f), glm::vec3(-halfX, H, halfZ), uv(PLAIN, 1, 0.0f),
					  glm::vec3(-halfX, ridgeY, 0), uv(PLAIN, 0.5f, 0.6f));
	house.addTriangle(glm::vec3(halfX, H, halfZ), uv(PLAIN, 0, 0.0f), glm::vec3(halfX, H, -halfZ), uv(PLAIN, 1, 0.0f),
					  glm::vec3(halfX, ridgeY, 0), uv(PLAIN, 0.5f, 0.6f));

	// Telhado: duas aguas com a textura de telhas
	house.addQuad(glm::vec3(-roofX, eaveY, eaveZ), uv(ROOF, 0, 0), glm::vec3(roofX, eaveY, eaveZ), uv(ROOF, 1, 0),
				  glm::vec3(roofX, ridgeY, 0), uv(ROOF, 1, 1), glm::vec3(-roofX, ridgeY, 0), uv(ROOF, 0, 1));
	house.addQuad(glm::vec3(roofX, eaveY, -eaveZ), uv(ROOF, 0, 0), glm::vec3(-roofX, eaveY, -eaveZ), uv(ROOF, 1, 0),
				  glm::vec3(-roofX, ridgeY, 0), uv(ROOF, 1, 1), glm::vec3(roofX, ridgeY, 0), uv(ROOF, 0, 1));
}

void Exer3::DrawCrate(glm::vec3 pos, float size, float rotY)
{
	glm::mat4 model = glm::mat4(1.0f);
	model = glm::translate(model, glm::vec3(pos.x, pos.y + size / 2.0f, pos.z));	// apoiada em y = pos.y
	model = glm::rotate(model, glm::radians(rotY), glm::vec3(0.0f, 1.0f, 0.0f));
	model = glm::scale(model, glm::vec3(size));
	pShader->SetMat4("model", model);
	cube.render();
}

void Exer3::DrawScene(float deltaTime)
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

	// Terreno (grama repetida 80x80 vezes sobre um plano de 200x200)
	glActiveTexture(GL_TEXTURE0);
	pTextures->ApplyTexture(1);
	pShader->SetFloat("fTileS", 80.0f);
	pShader->SetFloat("fTileT", 80.0f);
	pShader->SetMat4("model", glm::scale(glm::mat4(1.0f), glm::vec3(200.0f, 1.0f, 200.0f)));
	plane.render();
	pShader->SetFloat("fTileS", 1.0f);
	pShader->SetFloat("fTileT", 1.0f);

	// Casa
	glActiveTexture(GL_TEXTURE0);
	pTextures->ApplyTexture(0);
	pShader->SetMat4("model", model);
	house.render();

	// Caixas
	glActiveTexture(GL_TEXTURE0);
	pTextures->ApplyTexture(2);
	DrawCrate(glm::vec3(12.0f, 0.0f, 1.5f), 3.0f, 8.0f);	// grande, atras
	DrawCrate(glm::vec3(9.0f, 0.0f, 4.0f), 1.8f, -10.0f);	// pequena, na frente
	DrawCrate(glm::vec3(9.0f, 1.8f, 4.0f), 1.4f, 20.0f);	// media, em cima da pequena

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

	pText->RenderText("Exercicio 3 - Cena com texturas   [1-4: troca de exercicio]", 5.0f, 700.0f, 0.4f);

	pShader->SetVec3("textColor", 1.0f, 1.0f, 1.0f);
	pText->RenderText(std::format("CamPosition\tx: {0:.2f} \t y: {1:.2f} \t z: {2:.2f}", pCamera->Position.x, pCamera->Position.y, pCamera->Position.z), 5.0f, 100.0f, 0.3f);
	pText->RenderText(std::format("CamFoward\tx: {0:.2f} \t y: {1:.2f} \t z: {2:.2f}", pCamera->Front.x, pCamera->Front.y, pCamera->Front.z), 5.0f, 80.0f, 0.3f);

	pText->RenderText(std::format("FPS: {0:.0f}\tDeltatime: {1:.2f}ms\tTimer: {2:.2f}s", pTimer->GetFPS(), pTimer->GetDeltaTime(), pTimer->GetTime() / 1000), 5.0f, 10.0f, 0.3f);
	glEnable(GL_DEPTH_TEST);
}


void Exer3::ProcessSceneInput(GLFWwindow* window, float deltaTime)
{
	InputManager& input = InputManager::GetInstance();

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
