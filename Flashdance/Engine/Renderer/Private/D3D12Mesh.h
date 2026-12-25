#pragma once

#include <EngineFramework\\Private\\EngineHandles.h>
#include "D3D12ResourceWrapper.h"


// Contains 2 optional Handles: For Index and Vertex Buffer
class D3D12Mesh
{
	public:
	void Create();

	bool requestDestroy = false;
	private:
	D3D12_VERTEX_BUFFER_VIEW vbView;
	D3D12_INDEX_BUFFER_VIEW ibView;
	ResourceHandle vertexBuffer;
	ResourceHandle indexBuffer;
};

