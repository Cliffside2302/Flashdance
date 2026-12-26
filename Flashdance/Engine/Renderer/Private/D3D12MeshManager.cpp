#include "D3D12MeshManager.h"

void D3D12MeshManager::Initialize()
{
    CreateHeaps(this->pDevice);

    //TODO: Create Command lists for MeshManager to handle copies and streaming and/or readback
}

MeshHandle D3D12MeshManager::CreateMesh()
{
    std::uint32_t ind = 0;
    std::uint32_t gen = 0;

    if ( freeSlots.empty() )
    {
        meshes.push_back(D3D12Mesh());
        ind = meshes.size() - 1;
        gen = 1;
        handles.push_back(MeshHandle(ind, gen));
    }
    else //Free slots available
    {
        ind = freeSlots.back();
        freeSlots.pop_back();
        gen = handles.at(ind).generation;

        meshes.at(ind) = D3D12Mesh();
    }

    return MeshHandle{ .index = ind, .generation = gen };
}

D3D12Mesh* D3D12MeshManager::LookupMesh(MeshHandle handle)
{
    //Check handle is valid and not out of bounds
    if ( handle.index >= handles.size() ) return nullptr;
    if ( handle.generation != handles.at(handle.index).generation ) return nullptr; //Handle is stale

    return &meshes.at(handle.index);
}

void D3D12MeshManager::AssignDevice(ID3D12Device8* pDevice)
{
    this->pDevice = pDevice;
}

void D3D12MeshManager::DestroyMesh(MeshHandle handle)
{
    D3D12Mesh* p = LookupMesh(handle);
    if ( p ) p->requestDestroy = true;
}

void D3D12MeshManager::EndFrame()
{
    //Clean up flagged objects that need to be destroyed
    for ( unsigned int i = 0; i < meshes.size(); ++i )
    {
        D3D12Mesh& o = meshes.at(i);
        if ( o.requestDestroy )
        {
            o = D3D12Mesh{ }; //Release old member and set destroy to false (Default)
            handles.at(i).generation += 1;
            freeSlots.push_back(i);
        }
    }
}

void D3D12MeshManager::CreateHeaps(ID3D12Device8* pDevice)
{
    if ( meshHeap ) uploadHeap->Release();

    //Required method inputs:
    SIZE_T sizeInBytes = 0;


    D3D12_HEAP_DESC uploadHeapDesc = CD3DX12_HEAP_DESC(sizeInBytes, D3D12_HEAP_TYPE_UPLOAD);
    hr = pDevice->CreateHeap(&uploadHeapDesc, IID_PPV_ARGS(&uploadHeap));

    D3D12_HEAP_DESC defaultHeapDesc = CD3DX12_HEAP_DESC(512'000, D3D12_HEAP_TYPE_DEFAULT);
    hr = pDevice->CreateHeap(&defaultHeapDesc, IID_PPV_ARGS(&meshHeap));
}
