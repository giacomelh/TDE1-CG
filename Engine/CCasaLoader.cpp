#include "CCasaLoader.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>
#include <locale>
#include <algorithm>

// Le todos os numeros de uma linha, aceitando virgulas e espacos como separador
static bool ParseNumbers(const std::string& line, std::vector<float>& out)
{
	std::string text = line;
	std::replace(text.begin(), text.end(), ',', ' ');
	std::replace(text.begin(), text.end(), '\r', ' ');

	std::istringstream iss(text);
	iss.imbue(std::locale::classic());	// ponto como separador decimal, independente do Windows

	out.clear();
	float value;
	while (iss >> value)
		out.push_back(value);

	// A linha so e valida se foi consumida por completo (sem lixo no final)
	return iss.eof();
}

bool CCasaLoader::Load(const std::string& filename, CPrimitives& mesh)
{
	mesh.clear();

	std::ifstream file(filename);
	if (!file.is_open())
	{
		std::cout << "CCasaLoader: nao foi possivel abrir '" << filename << "'" << std::endl;
		return false;
	}

	std::string line;
	int lineNumber = 0;
	bool hasPosition = false;
	glm::vec3 pendingPos(0.0f);
	std::vector<float> numbers;

	while (std::getline(file, line))
	{
		lineNumber++;

		// Linha em branco: separador de triangulos
		if (line.find_first_not_of(" \t\r\n,") == std::string::npos)
			continue;

		if (!ParseNumbers(line, numbers))
		{
			std::cout << "CCasaLoader: linha " << lineNumber << " invalida: '" << line << "'" << std::endl;
			mesh.clear();
			return false;
		}

		if (numbers.size() == 3 && !hasPosition)
		{
			// Linha de posicao
			pendingPos = glm::vec3(numbers[0], numbers[1], numbers[2]);
			hasPosition = true;
		}
		else if (numbers.size() == 2 && hasPosition)
		{
			// Linha de textura: completa o vertice (a normal e calculada depois)
			mesh.addVertex(pendingPos, glm::vec2(numbers[0], numbers[1]), glm::vec3(0.0f, 1.0f, 0.0f));
			hasPosition = false;
		}
		else
		{
			std::cout << "CCasaLoader: linha " << lineNumber << " fora do formato esperado (" << numbers.size()
					  << " numeros)" << std::endl;
			mesh.clear();
			return false;
		}
	}

	size_t numVertices = mesh.getVertices().size();
	if (hasPosition || numVertices == 0 || numVertices % 3 != 0)
	{
		std::cout << "CCasaLoader: arquivo incompleto (" << numVertices << " vertices lidos)" << std::endl;
		mesh.clear();
		return false;
	}

	// Normal plana de cada triangulo
	mesh.setTriangleNormals();

	std::cout << "CCasaLoader: '" << filename << "' lido: " << numVertices << " vertices, "
			  << numVertices / 3 << " triangulos" << std::endl;
	return true;
}
