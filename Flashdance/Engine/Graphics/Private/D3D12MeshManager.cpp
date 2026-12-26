#include "D3D12MeshManager.h"

void D3D12MeshManager::Initialize(ID3D12Device8* pDevice)
{
    this->pDevice = pDevice;
}


MeshHandle D3D12MeshManager::CreateMesh(void* data, unsigned int count, unsigned int stride)
{
    std::uint32_t ind = 0;
    std::uint32_t gen = 0;
    std::uint32_t buffersize = count * stride;

    D3D12Mesh mesh = D3D12Mesh();
    Microsoft::WRL::ComPtr<ID3D12Resource2> resource = nullptr;
    D3D12_HEAP_PROPERTIES heapProps = CD3DX12_HEAP_PROPERTIES(D3D12_HEAP_TYPE_UPLOAD);
    D3D12_RESOURCE_DESC resourceDesc = CD3DX12_RESOURCE_DESC::Buffer(buffersize);
    hr = pDevice->CreateCommittedResource(&heapProps,
                                     D3D12_HEAP_FLAG_ALLOW_ALL_BUFFERS_AND_TEXTURES,
                                     &resourceDesc, D3D12_RESOURCE_STATE_GENERIC_READ,
                                     nullptr, IID_PPV_ARGS(&resource));


    void* pData = nullptr;
    mesh.vertexBuffer = resource;
    mesh.vertexBuffer->Map(0, 0, &pData);
    memcpy(pData, data, buffersize);
    mesh.vertexBuffer->Unmap(0, 0);

    mesh.vertexCount = count;
    mesh.vertexStride = stride;

    if ( freeSlots.empty() )
    {
        meshes.push_back(mesh);
        ind = meshes.size() - 1;
        gen = 1;
        handles.push_back(MeshHandle(ind, gen));
    }
    else //Free slots available
    {
        ind = freeSlots.back();
        freeSlots.pop_back();
        gen = handles.at(ind).generation;

        meshes.at(ind) = mesh;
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

