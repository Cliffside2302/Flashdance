#include "SceneManager.h"

void SceneManager::Initialize()
{}

ObjectHandle SceneManager::CreateObject()
{
    std::uint32_t gen = 0;
    std::uint32_t ind = 0;

    if ( freeSlots.empty() )
    {
        objectCollection.push_back(SceneObject()); //Add new
        ind = objectCollection.size() - 1; //Index for it
        gen = 1; //Brand new slot, so gen = 1
        handles.push_back(ObjectHandle(ind, gen)); //add Handle to handle collection
    }
    else
    {
        ind = freeSlots.back(); //keeps number of freed up slots in vector of SceneObjects
        freeSlots.pop_back(); //take free slot out
        objectCollection.at(ind) = SceneObject(); //Create new object in free Slot
        gen = handles.at(ind).generation; // keep generation of handle of free slot, since it was increased by cleanup
    }

    return ObjectHandle(ind, gen);
}

void SceneManager::EndFrame()
{
    //Clean up flagged objects that need to be destroyed
    for ( unsigned int i = 0 ; i < objectCollection.size() ; ++i )
    {
        SceneObject& o = objectCollection.at(i);
        if ( o.requestDestroy )
        {
            o = SceneObject{ }; //Release old member and set destroy to false (Default)
            handles.at(i).generation += 1;
            freeSlots.push_back(i);
        }
    }

}

SceneObject* SceneManager::LookupHandle(ObjectHandle handle)
{
    if ( handle.index > handles.size() - 1 ) return nullptr; //Out of bounds vector
    if ( handles.at(handle.index).generation != handle.generation ) return nullptr; //Handle is stale

    return &objectCollection.at(handle.index);
}

void SceneManager::DestroyObject(ObjectHandle handle)
{
    SceneObject* p = LookupHandle(handle);
    if ( p ) p->requestDestroy = true;
}
