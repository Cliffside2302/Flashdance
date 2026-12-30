#pragma once
#include <vector>

#include <Core\\Public\\EngineHandles.h>

template <typename T>

class IManager
{
	using TypeHandle = Handle<T>;

	//Callable by Engine
	public:
	virtual TypeHandle Create() = 0;
	T* LookupHandle(TypeHandle handle) = 0; //Returns pointer to Object of Handle
	virtual void Destroy(TypeHandle handle) = 0;
	void EndFrame() = 0; //Cleans up and releases flagged resources


	private:
	std::vector<TypeHandle> handles = { }; //Handles to objects
	std::vector<std::uint32_t> freeSlots = { };
	std::vector<T> slots;
};

