#pragma once

#include "Shader.h"

const std::string BASE_VERTEX_SHADER = R"(
#version 330 core
layout(location = 0) in vec2 pos;
uniform mat4 projection;

void main()
{
    gl_Position = projection * vec4(pos, 0.0, 1.0);
}
)";

const std::string BASE_FRAGMENT_SHADER = R"(
#version 330 core

uniform vec4 clr;
out vec4 FragColor;

void main()
{
	FragColor = clr;
}
)";

const std::string CANDLE_BODY_VERTEX_SHADER = R"(
#version 330 core
layout(location = 0) in vec2 aPos;         
layout(location = 2) in float xOffset;     
layout(location = 3) in float yBottom;     
layout(location = 4) in float yTop;        
layout(location = 5) in float candleWidth; 
layout(location = 6) in vec3 aColor;      

out vec3 vColor;

uniform mat4 projection;

void main()
{
    vec2 pos = aPos;
    pos.x = xOffset + pos.x * candleWidth; 

	float _yTop = yTop;
	if (yTop == yBottom)
	{
		_yTop = _yTop + 1;	
	}
    pos.y = yBottom + pos.y * (_yTop - yBottom); 
    gl_Position = projection * vec4(pos, 0.0, 1.0);
    vColor = aColor;
}
)";

const std::string CANDLE_BODY_FRAGMENT_SHADER = R"(
#version 330 core

in vec3 vColor;
out vec4 fragColor;

void main()
{
	fragColor = vec4(vColor, 1.0f);	
}
)";

const std::string CANDLE_WICK_VERTEX_SHADER = R"(
#version 330 core

layout(location = 0) in vec2 aPos;         
layout(location = 2) in float xOffset;     
layout(location = 3) in float yBottom;     
layout(location = 4) in float yTop;        
layout(location = 5) in float candleWidth; 
layout(location = 6) in vec3 aColor;      

out vec3 vColor;

uniform mat4 projection;

void main()
{
    vec2 pos = aPos;
    pos.x = xOffset + candleWidth / 2; // Center of candle
    pos.y = yBottom + pos.y * (yTop - yBottom); 
	gl_Position = projection * vec4(pos, 0.0, 1.0);
    vColor = aColor;
}
)";

const std::string CANDLE_WICK_FRAGMENT_SHADER = R"(
#version 330 core

in vec3 vColor;
out vec4 fragColor;

void main()
{
	fragColor = vec4(vColor, 1.0f);	
}
)";

const std::string CIRCLE_VERTEX_SHADER_SOURCE = R"(
#version 330 core

layout(location = 0) in vec2 position;
out vec2 fragPos;

uniform mat4 projection;

void main() 
{
    gl_Position = projection * vec4(position, 0.0, 1.0);
    fragPos = position;
}
)";

const std::string CIRCLE_FRAGMENT_SHADER_SOURCE = R"(
#version 330 core

uniform vec2 center; // Center in screen space (pixels)
uniform float radius; // Radius in screen space (pixels)
uniform vec4 color;
uniform vec2 screenSize; // Screen dimensions (width, height)

in vec2 fragPos; // Fragment position in screen space (pixels)
out vec4 FragColor;

void main() 
{
    // Calculate distance from fragment to center in screen space
    float dist = length(fragPos - center);

    // Antialiasing: Smooth the edge over a small transition
    float edgeWidth = 1.0; // Width of the antialiasing transition (in pixels)
    float alpha = smoothstep(radius, radius - edgeWidth, dist);

    // Discard fragments far outside the circle
    if (alpha <= 0.0) discard;

    // Apply color with antialiasing
    FragColor = vec4(color.rgb, color.a * alpha);
}
)";

class ShaderPrograms
{
public:
	ShaderPrograms();
	~ShaderPrograms();

	void compileAll();
	bool notCompiled();

	std::unique_ptr<Shader> baseShaderProgram, candleBodyShaderProgram, candleWickShaderProgram, circleShaderProgram;

private:
	bool compiled;
};
