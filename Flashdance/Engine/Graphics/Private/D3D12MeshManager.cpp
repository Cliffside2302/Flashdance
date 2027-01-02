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

    MeshHandle handle = pool.Add(D3D12Mesh());
    D3D12Mesh* ptr = pool.LookupHandle(handle);

    Microsoft::WRL::ComPtr<ID3D12Resource2> resource = nullptr;
    D3D12_HEAP_PROPERTIES heapProps = CD3DX12_HEAP_PROPERTIES(D3D12_HEAP_TYPE_UPLOAD);
    D3D12_RESOURCE_DESC resourceDesc = CD3DX12_RESOURCE_DESC::Buffer(buffersize);
    hr = pDevice->CreateCommittedResource(&heapProps,
                                     D3D12_HEAP_FLAG_ALLOW_ALL_BUFFERS_AND_TEXTURES,
                                     &resourceDesc, D3D12_RESOURCE_STATE_GENERIC_READ,
                                     nullptr, IID_PPV_ARGS(&resource));

    void* pData = nullptr;
    ptr->vertexBuffer = resource;
    ptr->vertexBuffer->Map(0, 0, &pData);
    memcpy(pData, data, buffersize);
    ptr->vertexBuffer->Unmap(0, 0);

    ptr->vertexCount = count;
    ptr->vertexStride = stride;

    return handle;
}

D3D12Mesh* D3D12MeshManager::LookupMesh(MeshHandle handle)
{
    return pool.LookupHandle(handle);
}

void D3D12MeshManager::DestroyMesh(MeshHandle handle)
{
    pool.DestroyHandle(handle);
}

MeshHandle D3D12MeshManager::Create()
{
    return pool.Add();
}

void D3D12MeshManager::EndFrame()
{
    pool.EndFrame();
}

