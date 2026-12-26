#pragma once

#include <vector>
#include <Core\\Public\\EngineHandles.h>
#include "D3D12Mesh.h"

#include <Renderer\\Public\\IMesh.h>

#include <wrl\\client.h>



//Find out wich D3D12 memebers are worth storing (Device maybe)
class D3D12MeshManager : public IMesh
{
	//Callable by Engine
	public:
	virtual MeshHandle CreateMesh(void* data, unsigned int count, unsigned int stride) override;
	virtual void DestroyMesh(MeshHandle handle) override; //Flags resource to be destroyed - TODO: Use fences here

	//D3D12 Implementation
	public:
	void Initialize(ID3D12Device8* pDevice);
	void EndFrame(); //Cleans up and releases flagged resources

	D3D12Mesh* LookupMesh(MeshHandle handle); //Returns pointer to resource

	private:
	ID3D12Device8* pDevice = nullptr;
	HRESULT hr = S_OK;

	std::vector<MeshHandle> handles = { }; //Handles to the meshes
	std::vector<std::uint32_t> freeSlots = { };
	std::vector<D3D12Mesh> meshes; //Mesh wrappers that contain buffers directly
};

