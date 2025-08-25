#include "ShaderPrograms.h"

ShaderPrograms::ShaderPrograms()
	: compiled(false)
{
}

ShaderPrograms::~ShaderPrograms()
{
}

void ShaderPrograms::compileAll()
{
	baseShaderProgram = std::make_unique<Shader>(BASE_VERTEX_SHADER, BASE_FRAGMENT_SHADER);
	candleBodyShaderProgram = std::make_unique<Shader>(CANDLE_BODY_VERTEX_SHADER, CANDLE_BODY_FRAGMENT_SHADER);
	candleWickShaderProgram = std::make_unique<Shader>(CANDLE_WICK_VERTEX_SHADER, CANDLE_WICK_FRAGMENT_SHADER);
	circleShaderProgram = std::make_unique<Shader>(CIRCLE_VERTEX_SHADER_SOURCE, CIRCLE_FRAGMENT_SHADER_SOURCE);
	compiled = true;
}

bool ShaderPrograms::notCompiled()
{
	return !compiled;
}
