#pragma once



//Methods exposed to the Engine so it can call them
class IResource
{
	public:
	virtual ResourceHandle CreateResource() = 0;
	virtual void DestroyResource(ResourceHandle handle) = 0; //Flags resource to be destroyed - TODO: Use fences here
};
