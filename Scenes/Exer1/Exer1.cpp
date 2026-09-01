#include "Exer1.h"
#include <random>

Exer1::Exer1()
{
	// Cria a camera
	pCamera = NULL;
	pCamera = new CCamera(glm::vec3(2.0f, 2.6f, 12.0f));
	pCamera->MovementSpeed = 100.0f;
	pCamera->Pitch = -8.0f;
	pCamera->ProcessMouseMovement(0.0f, 0.0f);	// recalcula Front/Right/Up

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

	// Esta cena nao usa texturas
	pTextures = NULL;

	// Cria as primitivas basicas (unitarias; o tamanho final vem da escala)
	sphere.generateSphere(1.0f);
	sphere.setupBuffers();

	cylinder.generateCylinder(1.0f, 1.0f);
	cylinder.setupBuffers();

	cone.generateCone(1.0f, 1.0f);
	cone.setupBuffers();

	plane.generatePlane(1.0f, 1.0f);
	plane.setupBuffers();

	flake.generateSphere(1.0f, 8, 6);
	flake.setupBuffers();

	// Animacao
	fSwingTime = 0.0f;
	fSwingAngle = 0.0f;

	// Flocos de neve (posicoes aleatorias, sempre as mesmas)
	std::mt19937 rng(2024);
	std::uniform_real_distribution<float> rx(-25.0f, 25.0f), ry(0.0f, 14.0f), rz(-25.0f, 12.0f), rs(0.6f, 1.6f);
	for (int i = 0; i < 250; i++)
		snow.push_back({ rx(rng), ry(rng), rz(rng), rs(rng) });
}

Exer1::~Exer1()
{
	sphere.cleanup();
	cylinder.cleanup();
	cone.cleanup();
	plane.cleanup();
	flake.cleanup();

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

void Exer1::DrawScene(float deltaTime)
{
	// Update timer (must be called at start of frame)
	pTimer->Update();

	// Fundo preto, como na imagem de referencia
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glm::mat4 projection = glm::perspective(glm::radians(pCamera->Zoom), ASPECT_RATIO, Z_NEAR, Z_FAR);
	glm::mat4 view = pCamera->GetViewMatrix();

	// Animacao do boneco: oscila continuamente entre -45 e +45 graus (variacao de 45 graus para cada lado).
	// O angulo e uma senoide do tempo: movimento suave, sem saltos, independente do FPS.
	fSwingTime += deltaTime;
	fSwingAngle = 45.0f * sinf(fSwingTime * 2.0f * 3.14159265f / 3.0f);	// periodo de 3 segundos

	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//                               DESENHA OS OBJETOS DA CENA (INICIO)
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	pShader->Use("Primitives");
	pShader->SetMat4("projection", projection);
	pShader->SetMat4("view", view);
	pShader->SetBool("isLighted", true);
	pShader->SetVec3("lightPos", glm::vec3(10.0f, 25.0f, 20.0f));
	pShader->SetVec3("viewPos", pCamera->Position);
	pShader->SetVec3("lightColor", glm::vec3(1.0f, 1.0f, 1.0f));
	pShader->SetFloat("ambientStrenght", 0.45f);
	pShader->SetBool("isTextured", false);

	// Terreno de neve
	DrawPart(plane, glm::scale(glm::mat4(1.0f), glm::vec3(60.0f, 1.0f, 60.0f)), glm::vec4(1.0f, 0.97f, 1.0f, 1.0f));

	// Arvores: DrawTree(posX, posY, posZ, escalaX, escalaY, escalaZ)
	DrawTree(-4.0f, 0.0f,  3.0f, 1.2f, 1.2f, 1.2f);	// grande, na frente
	DrawTree(-9.0f, 0.0f, -2.0f, 1.0f, 1.4f, 1.0f);	// alta e fina
	DrawTree(-2.0f, 0.0f, -6.0f, 1.0f, 1.0f, 1.0f);
	DrawTree( 5.0f, 0.0f, -7.0f, 1.5f, 1.5f, 1.5f);
	DrawTree( 9.5f, 0.0f, -1.0f, 1.0f, 1.2f, 1.0f);
	DrawTree(-6.5f, 0.0f, -9.0f, 0.7f, 0.7f, 0.7f);	// pequenas
	DrawTree( 1.0f, 0.0f, -2.5f, 0.45f, 0.45f, 0.45f);
	DrawTree(12.0f, 0.0f, -8.0f, 0.8f, 1.0f, 0.8f);
	DrawTree(-12.0f, 0.0f, -7.0f, 1.3f, 1.0f, 1.3f);

	// Boneco de neve
	DrawSnowman(glm::vec3(3.2f, 0.0f, 3.0f), fSwingAngle);

	// Neve caindo (pontos brancos, sem iluminacao)
	pShader->SetBool("isLighted", false);
	for (auto& f : snow)
	{
		f.y -= f.speed * deltaTime;
		if (f.y < 0.0f)
			f.y += 14.0f;

		DrawPart(flake, glm::scale(glm::translate(glm::mat4(1.0f), glm::vec3(f.x, f.y, f.z)), glm::vec3(0.04f)),
				 glm::vec4(1.0f, 1.0f, 1.0f, 1.0f));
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

	pText->RenderText("Exercicio 1 - Arvores e boneco de neve   [1-4: troca de exercicio]", 5.0f, 700.0f, 0.4f);
	pText->RenderText(std::format("Rot (boneco): {0:.2f} graus", fSwingAngle), 5.0f, 120.0f, 0.3f);

	pShader->SetVec3("textColor", 1.0f, 1.0f, 1.0f);
	pText->RenderText(std::format("CamPosition\tx: {0:.2f} \t y: {1:.2f} \t z: {2:.2f}", pCamera->Position.x, pCamera->Position.y, pCamera->Position.z), 5.0f, 100.0f, 0.3f);
	pText->RenderText(std::format("CamFoward\tx: {0:.2f} \t y: {1:.2f} \t z: {2:.2f}", pCamera->Front.x, pCamera->Front.y, pCamera->Front.z), 5.0f, 80.0f, 0.3f);

	pText->RenderText(std::format("FPS: {0:.0f}\tDeltatime: {1:.2f}ms\tTimer: {2:.2f}s", pTimer->GetFPS(), pTimer->GetDeltaTime(), pTimer->GetTime() / 1000), 5.0f, 10.0f, 0.3f);
	glEnable(GL_DEPTH_TEST);
}


void Exer1::ProcessSceneInput(GLFWwindow* window, float deltaTime)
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

void Exer1::DrawPart(CPrimitives& prim, const glm::mat4& model, const glm::vec4& color)
{
	pShader->SetMat4("model", model);
	pShader->SetBool("isTextured", false);
	pShader->SetVec4("Color", color);
	prim.render();
}

// Funcao reutilizavel que desenha uma arvore.
// Parametros: posicao (x,y,z) e escala (x,y,z).
void Exer1::DrawTree(float posX, float posY, float posZ, float scaleX, float scaleY, float scaleZ)
{
	glm::mat4 model = glm::mat4(1.0f);
	model = glm::translate(model, glm::vec3(posX, posY, posZ));
	model = glm::scale(model, glm::vec3(scaleX, scaleY, scaleZ));

	// Tronco (cilindro laranja): de y = 0 ate y = 1.5
	DrawPart(cylinder,
		glm::scale(glm::translate(model, glm::vec3(0.0f, 0.75f, 0.0f)), glm::vec3(0.3f, 1.5f, 0.3f)),
		glm::vec4(0.9f, 0.45f, 0.05f, 1.0f));

	// Copa inferior (cone maior): de y = 1.2 ate y = 3.8
	DrawPart(cone,
		glm::scale(glm::translate(model, glm::vec3(0.0f, 2.5f, 0.0f)), glm::vec3(1.8f, 2.6f, 1.8f)),
		glm::vec4(0.0f, 0.6f, 0.0f, 1.0f));

	// Copa superior (cone menor): de y = 2.8 ate y = 5.0
	DrawPart(cone,
		glm::scale(glm::translate(model, glm::vec3(0.0f, 3.9f, 0.0f)), glm::vec3(1.3f, 2.2f, 1.3f)),
		glm::vec4(0.0f, 0.75f, 0.0f, 1.0f));
}

void Exer1::DrawSnowman(glm::vec3 pos, float fAngle)
{
	// O boneco inclina em torno do eixo Z, com o pivo na base (esquerda <-> direita para quem olha de frente)
	glm::mat4 model = glm::mat4(1.0f);
	model = glm::translate(model, pos);
	model = glm::rotate(model, glm::radians(fAngle), glm::vec3(0.0f, 0.0f, 1.0f));

	glm::vec4 white(0.9f, 0.97f, 1.0f, 1.0f);

	// Corpo e cabeca
	DrawPart(sphere, glm::scale(glm::translate(model, glm::vec3(0.0f, 0.9f, 0.0f)), glm::vec3(0.9f)), white);
	DrawPart(sphere, glm::scale(glm::translate(model, glm::vec3(0.0f, 2.1f, 0.0f)), glm::vec3(0.55f)), white);

	// Chapeu azul (aba + copa)
	glm::vec4 blue(0.1f, 0.1f, 1.0f, 1.0f);
	DrawPart(cylinder, glm::scale(glm::translate(model, glm::vec3(0.0f, 2.6f, 0.0f)), glm::vec3(0.62f, 0.06f, 0.62f)), blue);
	DrawPart(cylinder, glm::scale(glm::translate(model, glm::vec3(0.0f, 2.9f, 0.0f)), glm::vec3(0.38f, 0.55f, 0.38f)), blue);

	// Olhos
	glm::vec4 black(0.0f, 0.0f, 0.0f, 1.0f);
	DrawPart(sphere, glm::scale(glm::translate(model, glm::vec3(-0.2f, 2.25f, 0.5f)), glm::vec3(0.07f)), black);
	DrawPart(sphere, glm::scale(glm::translate(model, glm::vec3( 0.2f, 2.25f, 0.5f)), glm::vec3(0.07f)), black);

	// Nariz (cone laranja apontando para +Z)
	glm::mat4 nose = glm::translate(model, glm::vec3(0.0f, 2.1f, 0.65f));
	nose = glm::rotate(nose, glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
	DrawPart(cone, glm::scale(nose, glm::vec3(0.08f, 0.4f, 0.08f)), glm::vec4(1.0f, 0.5f, 0.0f, 1.0f));

	// Botoes vermelhos
	glm::vec4 red(1.0f, 0.0f, 0.0f, 1.0f);
	DrawPart(sphere, glm::scale(glm::translate(model, glm::vec3(0.0f, 1.25f, 0.86f)), glm::vec3(0.07f)), red);
	DrawPart(sphere, glm::scale(glm::translate(model, glm::vec3(0.0f, 0.95f, 0.9f)), glm::vec3(0.07f)), red);
}
