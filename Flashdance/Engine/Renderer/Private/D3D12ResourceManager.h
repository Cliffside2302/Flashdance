#pragma once

#include "D3D12Resource.h"
#include <EngineFramework\\Private\\EngineHandles.h>

// Handles resource management on the GPU side like loading, unloading, deleting and streaming
// What is on the GPU? How much space available? Should it get deleted or is it still in use?
class D3D12ResourceManager
{
	MeshHandle CreateMesh();
	void EndFrame();
	void DestroyResource(MeshHandle);

	private:
	std::vector<MeshHandle> handles = { }; //Virtual Handles to all GPU resources
	std::vector<std::uint32_t> freeSlots = { };
	std::vector<D3D12Resource> resources; //All resources like buffers, textures, etc
};

