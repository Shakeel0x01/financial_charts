#pragma once

#include <QtOpenGL/QOpenGLFunctions_3_3_Core>

class VertexBuffer : public QOpenGLFunctions_3_3_Core
{
private:
	unsigned int bufID;
	unsigned int lastMaxSize;

public:
	VertexBuffer();
	~VertexBuffer();

	void Bind();
	void unBind();

	void updateBuffer(const void* data, unsigned int size);
};