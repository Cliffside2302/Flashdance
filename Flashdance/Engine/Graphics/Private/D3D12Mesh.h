#pragma once

#include <Core\\Public\\EngineHandles.h>
#include "D3D12ResourceWrapper.h"
#include <wrl\\client.h>


// Contains 2 optional ptr: Index and Vertex Buffer
struct D3D12Mesh
{

	D3D12Mesh() = default;
	
	bool requestDestroy = false;

	Microsoft::WRL::ComPtr<ID3D12Resource> vertexBuffer;
	Microsoft::WRL::ComPtr<ID3D12Resource> indexBuffer;
	std::uint32_t vertexCount = 0;
	std::uint32_t indexCount = 0;
	std::uint32_t vertexStride = 0;
	std::uint32_t indexStride = 0;
};

