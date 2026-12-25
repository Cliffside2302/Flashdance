#pragma once

#include <vector>
#include <Core\\Private\\EngineHandles.h>
#include "D3D12Mesh.h"



//Find out wich D3D12 memebers are worth storing (Device maybe)
class D3D12MeshManager
{
	public:
	void Initialize(ID3D12Device8* pDevice);
	MeshHandle CreateMesh();
	D3D12Mesh* LookupMesh(MeshHandle handle); //Returns pointer to resource
	void DestroyMesh(MeshHandle handle); //Flags resource to be destroyed - TODO: Use fences here
	void EndFrame(); //Cleans up and releases flagged resources

	private:
	HRESULT hr = S_OK;
	ID3D12Heap* meshHeap = nullptr;
	ID3D12Heap* uploadHeap = nullptr;

	std::vector<MeshHandle> handles = { }; //Handles to the meshes
	std::vector<std::uint32_t> freeSlots = { };
	std::vector<D3D12Mesh> meshes; //Mesh wrappers that contain buffers directly

	private:
	void CreateHeaps(ID3D12Device8* pDevice); //Creates Upload heap and Default Heap for Meshes
};

