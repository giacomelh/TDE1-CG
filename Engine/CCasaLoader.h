#pragma once
#include <string>
#include "CPrimitives.h"

// Loader do formato texto "Casa.txt".
//
// Formato do arquivo (descoberto ao examinar Casa.txt):
//   - Cada VERTICE ocupa 2 linhas consecutivas:
//         x, y, z,        <- posicao (3 numeros separados por virgula)
//         u, v,           <- coordenada de textura (2 numeros)
//   - Cada TRIANGULO e formado por 3 vertices (6 linhas) e e separado do
//     proximo por uma linha em branco.
//   - Nao ha indices: os vertices sao repetidos a cada triangulo.
//   - Os triangulos estao em sentido anti-horario e v cresce para cima
//     (origem da textura no canto inferior esquerdo, como no OpenGL).
class CCasaLoader
{
public:
	// Le o arquivo e preenche a malha 'mesh' (um CPrimitives, que depois e
	// preparada com mesh.setupBuffers() e desenhada com mesh.render()).
	// Retorna false se o arquivo nao puder ser aberto ou estiver mal formatado
	// (a mensagem de erro e escrita em std::cout).
	bool Load(const std::string& filename, CPrimitives& mesh);
};
