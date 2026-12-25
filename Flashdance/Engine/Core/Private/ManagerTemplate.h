#pragma once

#include <vector>
#include "EngineHandles.h"

template<typename Type>
class ManagerTemplate
{
	public:
	Type* LookupHandle(Handle<Type> handle);
	void DestroyObject(Handle<Type> handle);
	Handle<Type> CreateObject();

	private:
	std::vector<Handle<Type>> handles = { }; //Stores the handles to the objects
	std::vector<std::uint32_t> freeSlots = { }; //Stores free slots if objects are deletet
	std::vector<Type> collection = { }; //Every object is stored here
};

template<typename Type>
inline Type* ManagerTemplate<Type>::LookupHandle(Handle<Type> handle)
{
    //Check handle is valid and not out of bounds
    if ( handle.index >= handles.size() ) return nullptr;
    if ( handle.generation != handles.at(handle.index).generation ) return nullptr; //Handle is stale

    return &resources.at(handle.index);
}

template<typename Type>
inline void ManagerTemplate<Type>::DestroyObject(Handle<Type> handle)
{
    Type* pObject = LookupHandle(handle);
    if ( pObject ) pObject->DestroyObject();

    //TODO: give error
}

template<typename Type>
inline Handle<Type> ManagerTemplate<Type>::CreateObject()
{
    std::uint32_t ind = 0;
    std::uint32_t gen = 0;

    if ( freeSlots.empty() )
    {
        collection.push_back(D3D12ResourceWrapper());
        ind = resources.size() - 1;
        gen = 1;
        handles.push_back(Handle<Type>(ind, gen));
    }
    else //Free slots available
    {
        ind = freeSlots.back();
        freeSlots.pop_back();
        gen = handles.at(ind).generation;

        collection.at(ind) = Type();
    }

    return Handle<Type>(ind, gen);
}

