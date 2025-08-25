#pragma once

#include <QtOpenGL/QOpenGLFunctions_3_3_Core>
#include "VertexBufferLayout.h"
#include "VertexBuffer.h"

class VertexArray : public QOpenGLFunctions_3_3_Core
{
private:
	unsigned int varrID;

public:
	VertexArray();
	~VertexArray();

	void Bind();
	void unBind();

	void addBuffer(VertexBuffer& vb, const VertexBufferLayout& layout, unsigned int baseIndex = 0);
	void addInstanceBuffer(VertexBuffer& vb, const VertexBufferLayout& layout, unsigned int baseIndex);
};