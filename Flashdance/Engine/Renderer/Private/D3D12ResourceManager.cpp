#include "D3D12ResourceManager.h"

void D3D12ResourceManager::Initialize()
{
    CreateHeaps();


    //TODO: Create Command lists for MeshManager to handle copies and streaming and/or readback
}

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
    D3D12ResourceWrapper* pResource = Lookup(handle);
    if ( pResource ) pResource->Destroy();

    //TODO: give error
}

void D3D12ResourceManager::AssignDevice(ID3D12Device8* in)
{
    this->pDevice = in;
}

D3D12ResourceWrapper* D3D12ResourceManager::Lookup(ResourceHandle handle)
{
    //Check handle is valid and not out of bounds
    if ( handle.index >= handles.size() ) return nullptr;
    if ( handle.generation != handles.at(handle.index).generation ) return nullptr; //Handle is stale

    return &resources.at(handle.index);
}

void D3D12ResourceManager::CreateHeaps()
{
    if ( uploadHeap ) uploadHeap->Release();

    CreateUploadHeap(1'000'000);

    D3D12_HEAP_DESC defaultHeapDesc = CD3DX12_HEAP_DESC(512'000, D3D12_HEAP_TYPE_DEFAULT);
    hr = pDevice->CreateHeap(&defaultHeapDesc, IID_PPV_ARGS(&resourceHeap));
}

void D3D12ResourceManager::CreateUploadHeap(SIZE_T sizeInBytes)
{
    D3D12_HEAP_DESC uploadHeapDesc = CD3DX12_HEAP_DESC(sizeInBytes, D3D12_HEAP_TYPE_UPLOAD);

    hr = pDevice->CreateHeap(&uploadHeapDesc, IID_PPV_ARGS(&uploadHeap));
}

void D3D12ResourceManager::CopyDataToBuffer(void* src, SIZE_T size)
{
        D3D12_HEAP_DESC desc = uploadHeap->GetDesc();

        //Resize upload heap if too small
        //In future, shrink upload heap resource to free up memory
        //Maybe only create it on the fly
        if ( desc.SizeInBytes < size )
        {
            CreateUploadHeap(size);
        }

        ID3D12Resource2* uploadBuffer = nullptr;

        D3D12_RESOURCE_DESC uploadBufferDesc = CD3DX12_RESOURCE_DESC::Buffer(size);
        hr = pDevice->CreatePlacedResource(uploadHeap, 0, &uploadBufferDesc, D3D12_RESOURCE_STATE_COMMON, nullptr, IID_PPV_ARGS(&uploadBuffer));

        //Copy data to upload buffer
        void* pDest = nullptr;
        uploadBuffer->Map(0, 0, &pDest);
        memcpy(pDest, src, size);
        uploadBuffer->Unmap(0, 0);


        //Copy from upload to default buffer
        //TODO: Create separate command list for Resource manager to handle copies
        //ResetCommandLists();
        //graphicsList->CopyBufferRegion(defaultBuffer, 0, uploadBuffer, 0, 72); //TODO: fix destination offset to access resources more efficiently

        //graphicsList->Close();
        //ID3D12CommandList* lists[] = { graphicsList };
        //cmdQueue->ExecuteCommandLists(1, lists);
        //WaitForGPU();

}
