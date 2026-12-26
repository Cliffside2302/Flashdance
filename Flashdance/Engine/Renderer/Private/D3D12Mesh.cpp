#include "D3D12Mesh.h"

void D3D12Mesh::CreateBuffers(ID3D12Device* device, ID3D12Heap* heap)
{
	D3D12_RESOURCE_DESC defaultBufferDesc = CD3DX12_RESOURCE_DESC::Buffer(1024);
	D3D12_HEAP_DESC heapDesc = CD3DX12_HEAP_DESC();

	//TODO: Implement this
	//hr = device->CreateCommittedResource();
	//hr = device->CreatePlacedResource(defaultHeap, 0, &defaultBufferDesc, D3D12_RESOURCE_STATE_COMMON, nullptr, IID_PPV_ARGS(&defaultBuffer));

	//void D3D12Renderer::CreateTriangleBuffers()
	//{
	//	VertexPos triangle[] = {
	//	{ 0.0f,  100.0f, 50.0f },
	//	{ 100.0f, -100.0f, 50.0f },
	//	{ -100.0f, -100.0f, 50.0f },
	//	};



	//	CopyDataToBuffer(triangle, sizeof(triangle));

	//}

	//void D3D12Renderer::CreateFloor()
	//{
	//	VertexPos floor[] = {
	//	{ 100.0f,  0.0f, 100.0f },
	//	{ 100.0f, 0.0f, -100.0f },
	//	{ -100.0f, 0.0f, 100.0f },

	//	{ -100.0f, 0.0f, 100.0f },
	//	{ 100.0f, 0.0f, -100.0f },
	//	{ -100.0f, 0.0f, -100.0f },
	//	};


	//	CopyDataToBuffer(floor, sizeof(floor));
	//}
}

D3D12_VERTEX_BUFFER_VIEW D3D12Mesh::GetVBView()
{
	D3D12_VERTEX_BUFFER_VIEW view; //TODO: make this process cleaner and less hard coded
	view.BufferLocation = vertexBuffer->GetGPUVirtualAddress();
	view.SizeInBytes = 72;
	view.StrideInBytes = 12;

	return view;
}
