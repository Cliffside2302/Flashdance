#include "SceneManager.h"

void SceneManager::Initialize()
{}

ObjectHandle SceneManager::CreateObject()
{
    SceneObject o = { };
    std::uint32_t nextGen = 0;
    std::uint32_t nextFree = 0;
    ObjectHandle handle = { };
    if ( freeSlots.empty() )
    {
        objectCollection.push_back(o);
        nextFree = objectCollection.size() - 1;
        nextGen = 1;
        handle = { .index = nextFree,  .generation = nextGen };
        handles.push_back(handle);
    }
    else
    {
        nextFree = freeSlots.back(); //keeps number of freed up slots in vector of SceneObjects
        freeSlots.pop_back();
        objectCollection.at(nextFree) = o;
        nextGen = handles.at(nextFree).generation;
        handle = { .index = nextFree,  .generation = nextGen };
    }


    return handle;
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
    //Out of bounds
    if ( handle.index > handles.size() - 1 ) return nullptr;

    //test for valid hadnle and if it is still the same
    if ( handles.at(handle.index).generation == handle.generation )
    {
        return &objectCollection.at(handle.index);
    }
    return nullptr;
}

void SceneManager::DestroyObject(ObjectHandle handle)
{
    SceneObject* p = LookupHandle(handle);
    if ( p ) p->requestDestroy = true;
}
