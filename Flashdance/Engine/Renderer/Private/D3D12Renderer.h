#pragma once


#include <d3d12.h>
#include <d3dx12.h>
#include <dxgi1_6.h>
#include <d3dcompiler.h>

#include <Renderer\\Public\\IRenderer.h>

class D3D12Renderer : public IRenderer
{
	public:
	virtual void Initialize(IWindow* window) override;
	virtual void Shutdown() override;

	virtual void BeginFrame() override; //Frame prep
	virtual void EndFrame() override; //Cleanup and present
	virtual void Render() override; //Draw Calls

	private: //constants
	HRESULT hr = S_OK;
	FLOAT clearColor[4] = { 1.0f, 0.5, 1.0f, 1.0f };
	HWND window;
	UINT currentFrame;
	D3D12_VIEWPORT viewport;
	D3D12_RECT scissorRect;

	private: //d3d components
	ID3D12Debug6* debug = nullptr;
	ID3D12Device8* device = nullptr;
	IDXGISwapChain4* swapChain = nullptr;
	ID3D12RootSignature* rootSignature = nullptr;
	ID3D12PipelineState* pipelineState = nullptr;

	private: //d3d sync
	ID3D12CommandQueue* cmdQueue = nullptr;
	ID3D12GraphicsCommandList6* graphicsList = nullptr;
	ID3D12CommandAllocator* commandAllocator = nullptr;
	ID3D12Fence1* graphicsFence;
	UINT64 fenceValue;
	HANDLE fenceEvent;

	private: //d3d resources
	ID3D12DescriptorHeap* renderTargetDescHeap = nullptr;
	ID3DBlob* pixelShaderBlobs = nullptr;
	ID3DBlob* vertexShaderBlobs = nullptr;
	ID3D12Resource2* depthStencilResource = nullptr;
	ID3D12Resource2* constantBufferResource = nullptr;
	ID3D12Resource2* swapChainRTV[3] = { };

	private:
	void EnableDebugLayer();

	void WaitForGPU();
	void ResetCommandLists();

	//Create Graphics Pipeline
	void CreateDevice(); //Initialize DX12 Device adapter
	void CreateCommandAllocators();
	void CreateCommandLists();
	void CreateCommandQueues();
	void CreateSwapChain();
	void CreateDescriptorHeaps();
	void CreatePSOs();
	void CreateRootSignatures();
	void CreateFences();
	void CompileShaders();

};
