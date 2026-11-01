#pragma once


#include <d3d12.h>


struct MeshData
{

	D3D12_GPU_VIRTUAL_ADDRESS pVertexBuffer;
	D3D12_GPU_VIRTUAL_ADDRESS pIndexBuffer;
	SIZE_T indexOffset;
	SIZE_T vertexOffset;
	
	SIZE_T numVertices;
	SIZE_T stride;

};