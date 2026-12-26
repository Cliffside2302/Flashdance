#pragma once

class IResource
{
	public:
	virtual void Initialize() = 0;
	virtual ResourceHandle CreateResource() = 0;
	virtual void EndFrame() = 0; //Cleans up and releases flagged resources
	virtual void DestroyResource(ResourceHandle handle) = 0; //Flags resource to be destroyed - TODO: Use fences here
};
