#pragma once

#include "D3D12ResourceWrapper.h"
#include <Core\\Public\\EngineHandles.h>


#include <Renderer\\Public\\IResource.h>

// Handles resource management on the GPU side like loading, unloading, deleting and streaming
// What is on the GPU? How much space available? Should it get deleted or is it still in use?
class D3D12ResourceManager : public IResource
{
	public:
	virtual void Initialize() override;
	virtual ResourceHandle CreateResource() override;
	virtual void EndFrame() override; //Cleans up and releases flagged resources
	virtual void DestroyResource(ResourceHandle handle) override; //Flags resource to be destroyed - TODO: Use fences here

	void AssignDevice(ID3D12Device8* in);
	D3D12ResourceWrapper* Lookup(ResourceHandle handle); //Returns pointer to resource
	void CopyDataToBuffer(void* src, SIZE_T size);

	private:
	ID3D12Device8* pDevice = nullptr;
	HRESULT hr = S_OK;
	ID3D12Heap* resourceHeap;
	ID3D12Heap* uploadHeap;

	std::vector<ResourceHandle> handles = { }; //Virtual Handles to all GPU resources
	std::vector<std::uint32_t> freeSlots = { };
	std::vector<D3D12ResourceWrapper> resources; //All resources like buffers, textures, etc

	private:
	void CreateHeaps();
	void CreateUploadHeap(SIZE_T sizeInBytes);
};

