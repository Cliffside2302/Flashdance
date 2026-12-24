#include "SceneManager.h"

void SceneManager::Initialize()
{}

ObjectHandle SceneManager::CreateObject()
{
    SceneObject o = { };
    objectCollection.push_back(o);

    unsigned int nextFree = freeSlots.back(); //keeps number of freed up slots in vector of SceneObjects
    freeSlots.pop_back();

    unsigned int nextGen = slots.at(nextFree).generation + 1;

    ObjectHandle handle{ .index = nextFree,  .generation = nextGen };

    return handle;
}

void SceneManager::EndFrame()
{
    

}

SceneObject* SceneManager::LookupHandle(ObjectHandle handle)
{
    SceneObject* p;
    //test for valid hadnle and if it is still the same
    if ( slots.at(handle.index).generation == handle.generation )
    {
        p = &objectCollection.at(handle.index);
    }

    return p;
}

void SceneManager::DestroyObject(ObjectHandle handle)
{
    SceneObject& o = objectCollection.at(handle.index);

    if(!o.requestDestroy) return;

    //Flag all Mesh to destroy, Buffer destroy etc. and let their systems handle that

    freeSlots.push_back(handle.index);
    
}
