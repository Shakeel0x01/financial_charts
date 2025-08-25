#include "TextRenderer.h"

const std::string TextRenderer::VERTEX_SHADER = R"(
#version 330 core
layout(location = 0) in vec4 vertex;
out vec2 TexCoords;

uniform mat4 projection;

void main()
{
    gl_Position = projection * vec4(vertex.xy, 0.0, 1.0);
    TexCoords = vertex.zw;
}
)";

const std::string TextRenderer::FRAGMENT_SHADER = R"(
#version 330 core
in vec2 TexCoords;
out vec4 color;

uniform sampler2D text;
uniform vec4 textColor;

void main()
{
    vec4 sampled = vec4(1.0, 1.0, 1.0, texture(text, TexCoords).r);
    color = textColor * sampled;
}
)";

std::unique_ptr<Shader> TextRenderer::shaderProgram = nullptr;

CharacterInfo::CharacterInfo(const float* texCoords, const int* size, const int* bearing, unsigned int advance)
	: advance(advance)
{
	std::copy(texCoords, texCoords + 4, this->texCoords);
	std::copy(size, size + 2, this->size);
	std::copy(bearing, bearing + 2, this->bearing);
}

CharacterInfo::CharacterInfo()
    : advance(0)
{
    std::fill(std::begin(texCoords), std::end(texCoords), 0.0f);
    std::fill(std::begin(size), std::end(size), 0);
    std::fill(std::begin(bearing), std::end(bearing), 0);
}

TextRenderer::TextRenderer(std::string& fontPath, int fontSize)
	: fontPath(fontPath), fontSize(fontSize), textureAtlas(0), atlasWidth(0), atlasHeight(0), nChars(0)
{
    initializeOpenGLFunctions();
	if (!shaderProgram)
		shaderProgram = std::make_unique<Shader>(VERTEX_SHADER, FRAGMENT_SHADER);
}

TextRenderer::~TextRenderer()
{

}

void TextRenderer::loadFont()
{
	// We use only one channel (GL_RED) so,
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

	// Intialize freetype
	FT_Library ft;
	if (FT_Init_FreeType(&ft))
	{
		std::cout << "ERROR::FREETYPE: Could not init FreeType Library" << std::endl;
	}

	FT_Face face;
	if (FT_New_Face(ft, fontPath.c_str(), 0, &face))
	{
		std::cout << "ERROR::FREETYPE: Failed to load font" << std::endl;
	}

	FT_Set_Pixel_Sizes(face, 0, fontSize);

    // Calculate total width and maximum height for the texture atlas
    int totWidth = 0, maxHeight = 0;
    for (unsigned char c = 32; c < 128; ++c) {
        if (FT_Load_Char(face, c, FT_LOAD_RENDER)) {
            std::cerr << "ERROR::FREETYPE: Failed to load Glyph" << std::endl;
            continue;
        }
        totWidth += face->glyph->bitmap.width;
        maxHeight = std::max(maxHeight, (int)face->glyph->bitmap.rows);
    }

    atlasWidth = totWidth;
    atlasHeight = maxHeight;

    // Configure texture
    glGenTextures(1, &textureAtlas);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, textureAtlas);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, atlasWidth, atlasHeight, 0, GL_RED, GL_UNSIGNED_BYTE, nullptr);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int xOffset = 0;
    for (unsigned char c = 32; c < 128; ++c) {
        if (FT_Load_Char(face, c, FT_LOAD_RENDER)) {
            continue;
        }
        glTexSubImage2D(GL_TEXTURE_2D, 0, xOffset, 0, face->glyph->bitmap.width,
            face->glyph->bitmap.rows, GL_RED, GL_UNSIGNED_BYTE, face->glyph->bitmap.buffer);

        float texCoords[4] = {
            static_cast<float>(xOffset) / atlasWidth,                             0.0f,
            static_cast<float>(xOffset + face->glyph->bitmap.width) / atlasWidth, static_cast<float>(face->glyph->bitmap.rows) / atlasHeight
        };
        int size[2] = { face->glyph->bitmap.width , face->glyph->bitmap.rows };
        int bearing[2] = { face->glyph->bitmap_left, face->glyph->bitmap_top };
        unsigned int advance = face->glyph->advance.x;

        CharacterInfo ch(texCoords, size, bearing, advance);
        characters.insert(std::make_pair(c, ch));

        xOffset += face->glyph->bitmap.width;
    }

    FT_Done_Face(face);
    FT_Done_FreeType(ft);
}

void TextRenderer::updateBuffer(const std::string& text, int x, int y)
{
    nChars = text.size();
    std::vector<float> vertices;
    for (char c : text) {
        auto& charInfo = characters[c];
        auto buffer = getRenderingBuffer(x, y, charInfo);
        vertices.insert(vertices.end(), buffer.begin(), buffer.end());
        x += charInfo.advance >> 6;
    }
    vbo.updateBuffer(&vertices[0], vertices.size() * sizeof(float));
}

void TextRenderer::renderText(const unsigned int wWidth, const unsigned int wHeight, const std::array<float, 4> color)
{
    shaderProgram->Bind();
    glm::mat4 projection = glm::ortho(0.0f, static_cast<float>(wWidth), 0.0f, static_cast<float>(wHeight));
    shaderProgram->setUniformMatrix4fv("projection", projection);
    shaderProgram->setUniform4f("textColor", color[0], color[1], color[2], color[3]);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, textureAtlas);

    vao.Bind();
    VertexBufferLayout layout;
    layout.push<float>(4);
    vao.addBuffer(vbo, layout);
    glDrawArrays(GL_TRIANGLES, 0, nChars * 6);
}

int TextRenderer::textSize(const std::string& str)
{
    size_t size = 0;
    for (const auto& ch : str)
        size += characters[ch].advance >> 6;
    return size;
}

std::vector<float> TextRenderer::getRenderingBuffer(float xpos, float ypos, const CharacterInfo& ch) 
{
    float w  = ch.size[0];
    float h  = ch.size[1];
    float bx = ch.bearing[0];
    float by = ch.bearing[1];

    // Invert Y - Axis as texture is inverted
    float texLeft   = ch.texCoords[0];
    float texBottom = ch.texCoords[3]; // Inverted
    float texRight  = ch.texCoords[2];
    float texTop    = ch.texCoords[1]; // Inverted

    xpos += bx;
    ypos -= h - by;

    std::vector<float> buffer = {
        xpos,     ypos,     texLeft , texBottom, // Bottom left
        xpos + w, ypos,     texRight, texBottom, // Bottom right
        xpos + w, ypos + h, texRight, texTop,    // Top right
        
        xpos + w, ypos + h, texRight, texTop,    // Top right
        xpos,     ypos + h, texLeft , texTop ,   // Top left
        xpos,     ypos,     texLeft , texBottom  // Bottom left
    };

    return buffer;
}