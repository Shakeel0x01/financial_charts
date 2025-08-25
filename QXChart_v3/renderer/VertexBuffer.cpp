#include "VertexBuffer.h"

VertexBuffer::VertexBuffer()
	: lastMaxSize(0)
{
    initializeOpenGLFunctions();
	glGenBuffers(1, &bufID);
}

VertexBuffer::~VertexBuffer()
{
	glDeleteBuffers(1, &bufID);
}

void VertexBuffer::Bind()
{
	glBindBuffer(GL_ARRAY_BUFFER, bufID);
}

void VertexBuffer::unBind()
{
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void VertexBuffer::updateBuffer(const void* data, unsigned int size)
{
    glBindBuffer(GL_ARRAY_BUFFER, bufID);

    if (size > lastMaxSize)
    {
        // Reallocate the buffer with new size
        glBufferData(GL_ARRAY_BUFFER, size, data, GL_DYNAMIC_DRAW);
        lastMaxSize = size;  // Update lastMaxSize after reallocation
    }
    else
    {
        // If the size is smaller or equal, update the existing buffer
        glBufferSubData(GL_ARRAY_BUFFER, 0, size, data);
    }
}