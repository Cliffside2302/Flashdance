#include "D3D12ResourceManager.h"

ResourceHandle D3D12ResourceManager::CreateResource()
{
    std::uint32_t ind = 0;
    std::uint32_t gen = 0;

    if ( freeSlots.empty() )
    {
        resources.push_back(D3D12ResourceWrapper());
        ind = resources.size() - 1;
        gen = 1;
        handles.push_back(ResourceHandle(ind, gen));
    }
    else //Free slots available
    {
        ind = freeSlots.back();
        freeSlots.pop_back();
        gen = handles.at(ind).generation;

        resources.at(ind) = D3D12ResourceWrapper();
    }

    return ResourceHandle{ .index = ind, .generation = gen };
}

void D3D12ResourceManager::EndFrame()
{
    

}

void D3D12ResourceManager::DestroyResource(ResourceHandle handle)
{
    Lookup(handle)->Destroy();
}

D3D12ResourceWrapper* D3D12ResourceManager::Lookup(ResourceHandle handle)
{
    //Check handle is valid -1 accounts for index = 1 size = 1 out of bounds
    if ( handle.index > handles.size() - 1 ) return nullptr;
    if ( handle.generation != handles.at(handle.index).generation ) return nullptr; //Handle is stale

    return &resources.at(handle.index);
}
