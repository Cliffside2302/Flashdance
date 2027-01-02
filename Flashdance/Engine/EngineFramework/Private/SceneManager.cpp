#include "SceneManager.h"

void SceneManager::Initialize()
{}

ObjectHandle SceneManager::CreateObject()
{
    return pool.Add();
}

void SceneManager::EndFrame()
{
    pool.EndFrame();
}

SceneObject* SceneManager::LookupHandle(ObjectHandle handle)
{
    return pool.LookupHandle(handle);
}

void SceneManager::DestroyObject(ObjectHandle handle)
{
    pool.DestroyHandle(handle);
}
