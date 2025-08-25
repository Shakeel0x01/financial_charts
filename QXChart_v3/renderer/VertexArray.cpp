#include "VertexArray.h"

VertexArray::VertexArray()
{
	initializeOpenGLFunctions();
	glGenVertexArrays(1, &varrID);
}

VertexArray::~VertexArray()
{
	glDeleteVertexArrays(1, &varrID);
}

void VertexArray::Bind()
{
	glBindVertexArray(varrID);
}

void VertexArray::unBind()
{
	glBindVertexArray(0);
}

void VertexArray::addBuffer(VertexBuffer& vb, const VertexBufferLayout& layout, unsigned int baseIndex) 
{
    vb.Bind();
    const auto& elements = layout.getElements();
    unsigned int offset = 0;
    for (size_t i = 0; i < elements.size(); ++i) {
        const auto& element = elements[i];
        glVertexAttribPointer(baseIndex + i, element.count, element.type,
            element.normlized, layout.getStride(), (const void*)(intptr_t)offset);
        glEnableVertexAttribArray(baseIndex + i);
        offset += element.count * VertexBufferElement::getSizeOfType(element.type);
    }
}

void VertexArray::addInstanceBuffer(VertexBuffer& vb, const VertexBufferLayout& layout, unsigned int baseIndex) 
{
    vb.Bind();
    const auto& elements = layout.getElements();
    unsigned int offset = 0;
    for (size_t i = 0; i < elements.size(); ++i) {
        const auto& element = elements[i];
        glVertexAttribPointer(baseIndex + i, element.count, element.type,
            element.normlized, layout.getStride(), (const void*)(intptr_t)offset);
        glEnableVertexAttribArray(baseIndex + i);
        glVertexAttribDivisor(baseIndex + i, 1); // Set divisor for instancing
        offset += element.count * VertexBufferElement::getSizeOfType(element.type);
    }
}