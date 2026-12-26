#pragma once



//Methods exposed to the Engine so it can call them
class IMesh
{
public:
	virtual MeshHandle CreateMesh() = 0;
	virtual void DestroyMesh(MeshHandle handle) = 0; //Flags resource to be destroyed - TODO: Use fences here
};