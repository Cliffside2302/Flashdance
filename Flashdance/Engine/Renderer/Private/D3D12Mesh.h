#pragma once

#include <Core\\Public\\EngineHandles.h>
#include "D3D12ResourceWrapper.h"


// Contains 2 optional Handles: For Index and Vertex Buffer
class D3D12Mesh
{
	public:
	void CreateBuffers(ID3D12Device* device, ID3D12Heap* heap);
	D3D12_VERTEX_BUFFER_VIEW GetVBView();

	bool requestDestroy = false;
	private:
	HRESULT hr = S_OK;
	D3D12_VERTEX_BUFFER_VIEW vbView;
	D3D12_INDEX_BUFFER_VIEW ibView;
	ID3D12Resource* vertexBuffer;
	ID3D12Resource* indexBuffer;
};

