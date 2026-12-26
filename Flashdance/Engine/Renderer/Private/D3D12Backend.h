#pragma once

#include <Renderer\\Public\\IRenderer.h>

#include <PlatformWin32\\Public\\IWindow.h>
#include <Renderer\\Private\\RenderData.h>
#include <wrl\\client.h>

#include "D3D12DeviceManager.h"
#include "D3D12MeshManager.h"
#include "D3D12ResourceManager.h"



class D3D12Backend : public IRenderer
{
	public:
	void Initialize(IWindow& window) override;
	void Render(const RenderData& renderData) override;
	virtual void Shutdown() override;

	virtual IMesh& Mesh() override;
	virtual IResource& Resources() override;

	private:
	HRESULT hr = S_OK;

	std::unique_ptr<D3D12MeshManager> meshManager = { };
	std::unique_ptr<D3D12ResourceManager> resourceManager = { };
	D3D12DeviceManager deviceManager = { }; //Needs no interface; exlusive to DirectX Renderer

	Microsoft::WRL::ComPtr<IDXGISwapChain2> swapChain = nullptr;
	Microsoft::WRL::ComPtr<ID3D12Resource2> swapChainRTV[3] = { };

	ID3D12CommandQueue* cmdQueue = nullptr;
	ID3D12GraphicsCommandList6* graphicsList = nullptr;
	ID3D12CommandAllocator* commandAllocator = nullptr;
	ID3D12Fence1* graphicsFence;
	UINT64 fenceValue;
	HANDLE fenceEvent;

	ID3D12RootSignature* rootSignature = nullptr;
	ID3D12PipelineState* pipelineState = nullptr;

	ID3D12DescriptorHeap* renderTargetDescHeap = nullptr;
	ID3DBlob* pixelShaderBlobs = nullptr;
	ID3DBlob* vertexShaderBlobs = nullptr;
	ID3D12Resource2* depthStencilResource = nullptr;
	ID3D12Resource2* constantBufferResource = nullptr;
	private:
	void CompileShaders();
	void CreateSwapChain(IWindow& window);
	void CreateRootSignatures();
	void CreateDescriptorHeaps();
	void CreateCommandAllocators();
	void CreateCommandQueues();
	void CreateCommandLists();
	void CreatePSOs();
	void CreateFences();
	void ResetCommandLists();
	void WaitForGPU();
};
