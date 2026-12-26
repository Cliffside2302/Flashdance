#pragma once

#include <vector>
#include <Core\\Public\\EngineHandles.h>
#include "D3D12Mesh.h"

#include <Renderer\\Public\\IMesh.h>



//Find out wich D3D12 memebers are worth storing (Device maybe)
class D3D12MeshManager : public IMesh
{
	public:
	virtual void Initialize() override;
	virtual MeshHandle CreateMesh() override;
	virtual void DestroyMesh(MeshHandle handle) override; //Flags resource to be destroyed - TODO: Use fences here
	virtual void EndFrame() override; //Cleans up and releases flagged resources

	D3D12Mesh* LookupMesh(MeshHandle handle); //Returns pointer to resource
	void AssignDevice(ID3D12Device8* pDevice);

	private:
	ID3D12Device8* pDevice = nullptr;
	HRESULT hr = S_OK;
	ID3D12Heap* meshHeap = nullptr;
	ID3D12Heap* uploadHeap = nullptr;

	std::vector<MeshHandle> handles = { }; //Handles to the meshes
	std::vector<std::uint32_t> freeSlots = { };
	std::vector<D3D12Mesh> meshes; //Mesh wrappers that contain buffers directly

	private:
	void CreateHeaps(ID3D12Device8* pDevice); //Creates Upload heap and Default Heap for Meshes
};

