#pragma once

#include <Renderer\\Private\\Vertex.h>

//Methods exposed to the Engine so it can call them
class IMesh
{
public:
	virtual MeshHandle CreateMesh(void* data, unsigned int count, unsigned int stride) = 0;
	virtual void DestroyMesh(MeshHandle handle) = 0; //Flags resource to be destroyed - TODO: Use fences here
};