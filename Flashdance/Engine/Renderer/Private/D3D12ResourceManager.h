#pragma once

#include "D3D12ResourceWrapper.h"
#include <EngineFramework\\Private\\EngineHandles.h>

// Handles resource management on the GPU side like loading, unloading, deleting and streaming
// What is on the GPU? How much space available? Should it get deleted or is it still in use?
class D3D12ResourceManager
{
	public:
	void Initialize();
	ResourceHandle CreateResource();
	void EndFrame(); //Cleans up and releases flagged resources
	void DestroyResource(ResourceHandle handle); //Flags resource to be destroyed - TODO: Use fences here
	D3D12ResourceWrapper* Lookup(ResourceHandle handle); //Returns pointer to resource

	private:
	std::unique_ptr<ID3D12Heap1> heap;

	std::vector<ResourceHandle> handles = { }; //Virtual Handles to all GPU resources
	std::vector<std::uint32_t> freeSlots = { };
	std::vector<D3D12ResourceWrapper> resources; //All resources like buffers, textures, etc
};

