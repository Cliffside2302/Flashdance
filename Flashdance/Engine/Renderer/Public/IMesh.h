#pragma once


class IMesh
{
public:
	virtual void Initialize() = 0;
	virtual MeshHandle CreateMesh() = 0;
	virtual void DestroyMesh(MeshHandle handle) = 0; //Flags resource to be destroyed - TODO: Use fences here
	virtual void EndFrame() = 0; //Cleans up and releases flagged resources
};