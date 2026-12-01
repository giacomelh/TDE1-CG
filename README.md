# TDE1-CG — Cenas 3D com OpenGL 4.6 (Lista de Exercícios 1)

Conjunto de quatro cenas interativas em 3D desenvolvidas em **C++20** e **OpenGL 4.6** para o Trabalho Discente Efetivo (TDE 1) da disciplina de Computação Gráfica — Ciência da Computação (URI).

## Objetivo

Aplicar fundamentos de renderização 3D em tempo real sobre a arquitetura do motor `BaseAppOGL`, cobrindo primitivas geométricas, transformações hierárquicas, animações contínuas, iluminação de Phong, mapeamento de texturas (incluindo *texture atlas*) e carregamento dinâmico de malhas a partir de arquivo.

## Tecnologias utilizadas

- **Linguagens:** C++20, C, GLSL
- **Gráficos e janelas:** OpenGL 4.6, GLFW, GLEW, GLM
- **Recursos e UI:** Assimp, FreeType, Dear ImGui, `stb_image`
- **Build:** Visual Studio / MSBuild (Windows x64)

## Visão geral da implementação

Os quatro exercícios foram implementados como **cenas do BaseAppOGL** (o projeto desenvolvido em aula),
seguindo o procedimento do PDF "Criando uma nova cena na Aplicação Base": uma pasta por cena em
`Scenes/`, registrada no `CSceneManager` e selecionada pelas teclas numéricas.

O `BaseAppOGL.rar` original **não foi alterado**: este projeto é uma cópia de trabalho.

## Pré-requisitos

* Windows 10/11 x64 com placa de vídeo que suporte **OpenGL 4.6**.
* **Visual Studio 2026** (ou Build Tools) com a carga de trabalho "Desenvolvimento para desktop com C++" (toolset **v145**, C++20, MSBuild).
* O **OpenGL_SDK** usado nas aulas (`Aplicação Base OpenGL\OpenGL_SDK.rar`). Ele traz GLFW, GLEW, GLM, FreeType e Assimp já compilados.
  O ImGui e o `stb_image` já estão dentro da pasta `Engine` deste projeto.

## Como configurar as dependências (variável `OpenGL_SDK`)

1. Extraia `OpenGL_SDK.rar` em uma pasta qualquer, por exemplo `C:\OpenGL_SDK`. Ela deve conter as subpastas
   `glfw`, `glew`, `glm`, `freetype` e `assimp` (cada uma com `include` e/ou `lib`).
2. Crie a variável de ambiente **`OpenGL_SDK`** apontando para essa pasta, **sem barra no final**. No PowerShell:

   ```powershell
   setx OpenGL_SDK "C:\OpenGL_SDK"
   ```

3. **Feche e reabra o Visual Studio** (ele só lê variáveis de ambiente ao iniciar).

O projeto não tem nenhum caminho absoluto: includes e libs são `$(OpenGL_SDK)\...`, o que também vale na compilação por linha de comando.
Se a variável estiver errada, o erro costuma ser "não é possível abrir o arquivo glfw3.lib" ou "GL/glew.h não encontrado".

## Como abrir e compilar

* **Visual Studio:** abra `BaseAppOGL.sln`, escolha **Debug | x64** (ou Release | x64) e use F5 (ou Ctrl+Shift+B para só compilar).
* **Linha de comando** (Prompt do Desenvolvedor ou PowerShell):

  ```powershell
  msbuild BaseAppOGL.sln /p:Configuration=Debug /p:Platform=x64
  ```

O executável sai em `bin\Debug\` (ou `bin\Release\`). Um evento pós-compilação copia `glew32d.dll`, `assimp-vc145-mtd.dll` e
`freetype.dll` do `OpenGL_SDK` para essa pasta.

**Sobre o Release:** o `OpenGL_SDK` das aulas só possui bibliotecas compiladas em Debug. Por isso a configuração Release usa as mesmas libs
e o mesmo runtime (`/MDd`), mas com otimização ligada. Ela compila e executa normalmente; uma compilação Release "pura" exigiria versões
Release das bibliotecas, que não fazem parte do SDK.

## Como executar cada exercício

Um único executável contém os quatro exercícios. Ele abre no Exercício 1 e as teclas **1, 2, 3 e 4** trocam de exercício a qualquer momento.
Também é possível abrir direto em um deles passando o número como argumento:

```powershell
bin\Debug\BaseAppOGL.exe 3
```

(no Visual Studio: Propriedades do projeto > Depuração > Argumentos de comando).
Pode-se executar de qualquer pasta: o programa procura sozinho a pasta que contém `Scenes` (a raiz do projeto).

## Onde ficam os recursos

| O quê | Onde |
|---|---|
| Código do motor (professor) | `Engine/` (`CCasaLoader` e as extensões de `CPrimitives`/`CSceneManager`/`main.cpp` são deste TDE) |
| Shaders comuns (grid, eixos, texto, Light, **Primitives**) | `Scenes/Common/` |
| Exercício 1 | `Scenes/Exer1/` |
| Exercício 2 | `Scenes/Exer2/` |
| Exercício 3 + texturas `CasaAtlas.jpg`, `grama.bmp`, `CRATE.BMP` | `Scenes/Exer3/` |
| Exercício 4 + `Casa.txt`, `CasaTex.jpg` | `Scenes/Exer4/` (o terreno do Ex. 4 reutiliza `Scenes/Exer3/grama.bmp`) |
| Fonte do texto na tela | `Fonts/arial.ttf` |
| Enunciado | `Enunciado - Lista de Exercicios 1.pdf` |

Todos esses arquivos são lidos por caminho relativo à raiz do projeto.
## Exercícios (teclas 1 a 4 trocam de exercício durante a execução)

| Tecla | Cena | Arquivos |
|---|---|---|
| 1 | Árvores e boneco de neve | `Scenes/Exer1/Exer1.h/.cpp` |
| 2 | Empilhamento de cubos | `Scenes/Exer2/Exer2.h/.cpp` |
| 3 | Casa, terreno e caixas com texturas | `Scenes/Exer3/` (+ `CasaAtlas.jpg`, `grama.bmp`, `CRATE.BMP`) |
| 4 | Loader de `Casa.txt` | `Scenes/Exer4/` (+ `Casa.txt`, `CasaTex.jpg`), `Engine/CCasaLoader.h/.cpp` |

* **Ex. 1** – usa apenas as primitivas do `CPrimitives` (esfera, cilindro, cone, plano). `DrawTree(posX, posY, posZ, escalaX, escalaY, escalaZ)`
  desenha uma árvore e é chamada várias vezes com posições e escalas diferentes. O boneco oscila continuamente entre
  **-45° e +45°** (senoide de período 3 s, pivô na base), sem saltos. Há neve caindo e a luz é o modelo de Phong do `Light.frag`.
* **Ex. 2** – 5 pilhas, no máximo 10 cubos cada, cubos de tamanho 1 e cor aleatória. A cada 1 s (tempo acumulado de `deltaTime`)
  nasce um cubo em uma pilha sorteada **entre as que ainda não estão cheias**; o cubo da posição *k* fica em `y = k + 0,5`, exatamente
  sobre o anterior. Com as 50 posições ocupadas, no tick seguinte a simulação reinicia. O texto na tela mostra os cubos de cada pilha
  e o log do console lista cada cubo gerado.
* **Ex. 3** – casa montada com `CPrimitives` (`addQuad`/`addTriangle`) usando os quadrantes do atlas `CasaAtlas.jpg`
  (porta, janela, parede lisa, telhado), terreno com `grama.bmp` repetida e três caixas com `CRATE.BMP`.
* **Ex. 4** – `CCasaLoader::Load` lê `Casa.txt` **em tempo de execução**. Formato: cada vértice ocupa duas linhas
  (`x, y, z,` e `u, v,`), três vértices formam um triângulo e uma linha em branco separa os triângulos (sem índices).
  O arquivo tem 204 vértices = 68 triângulos; todos são carregados (a contagem aparece na tela). A malha é um `CPrimitives`
  e a textura é `CasaTex.jpg`.

## O que foi reaproveitado / acrescentado em relação ao BaseAppOGL

* Mantidos sem alteração: `CCamera`, `CShader`, `CTextures`, `CText`, `CTimer`, `CGridAxis`, `CInputManager`, ImGui e os shaders de `Scenes/Common`.
* `CSceneManager`: includes, teclas 1-4 e `ChangeScene` das novas cenas (e um parâmetro para a cena inicial).
* `main.cpp`: argumento da cena inicial e busca da pasta `Scenes`.
* `CPrimitives`: métodos `clear`, `addVertex`, `addTriangle`, `addQuad` e `setTriangleNormals` para malhas personalizadas.
* `Scenes/Common/Primitives.vert/.frag`: baseado no shader `Primitives` da Scene1 (cor sólida ou textura). Acrescentei repetição de textura
  (`fTileS/fTileT`, como em `Scene0/Textured.vert`) e iluminação opcional com o mesmo Phong de `Light.frag` (`isLighted`, `lightPos`, `viewPos`, `lightColor`, `ambientStrenght`).
* As cenas de exemplo do professor (Scene0, 1, 5, 6, 7) e seus recursos pesados não foram incluídos neste projeto.

## Controles (os mesmos das aulas)

| Tecla | Ação |
|---|---|
| 1, 2, 3, 4 | Trocar de exercício |
| W / A / S / D | Mover a câmera |
| Q / E | Descer / subir |
| Mouse | Olhar ao redor (o cursor fica preso à janela) |
| Scroll | Zoom |
| Shift | Câmera mais rápida |
| G | Liga/desliga grid e eixos (Ex. 2 e 4) |
| CapsLock | Modo wireframe |
| V | Liga/desliga VSync |
| Esc | Sair |

## Testes realizados

Ambiente: Windows 11, MSBuild do VS 2026 Build Tools, toolset v145. Detalhes do que foi compilado, executado e conferido visualmente:

* **Compilado** (Debug e Release x64), a partir de uma cópia da pasta em outro diretório, sem erros.
* **Executado** (Debug e Release, a partir de `bin\Debug` e `bin\Release`): os quatro exercícios abrem e rodam.
* **Conferido visualmente** (capturas de tela): Ex. 1 (árvores e oscilação do boneco, de -45° a +45°), Ex. 3 e Ex. 4 (comparados com as imagens do PDF; câmera e proporções são aproximadas) e Ex. 2 (pilhas crescendo).
* **Ex. 2 pelo log do console** (execução de ~60 s): 50 cubos até completar, nunca mais de 10 por pilha, reinício automático.
* **Ex. 4:** 204 vértices / 68 triângulos lidos, igual à contagem independente do arquivo.
* **Troca de exercício pelas teclas 1-4:** testada com teclas simuladas; a cena mudou conforme esperado.