#pragma once


#include <d3d12.h>
#include <dxgi1_6.h>
#include <IRenderer.h>


class D3D12Renderer : public IRenderer
{
	public:

	virtual void Initialize() override;
	virtual void Shutdown() override;
	virtual void BeginFrame() override;
	virtual void Render() override;
	virtual void EndFrame () override;

	void Initialize(HWND hWnd);
	void Update();

	private:
	void EnableDebugLayer();

	// I.E. this function would NEVER leave this module cause neither GameCode, Cameras, Player Conrtoller
	// OR Platform code should ever have to wait for GPU work to be finished
	void WaitForGPU(); // Finish GPU Work so that memory used by GPU does not get overridden mid-work

	//Create Graphics Pipeline
	void CreateDevice(); //Initialize DX12 Device adapter
	void CreateCommandAllocators();
	void CreateCommandLists();
	void CreateCommandQueues();
	void CreateDescriptorHeaps();
	void CreatePSOs();
	void CreateRootSignatures();
	void CreateFences();
	void CompileShaders();

	//Create Resources
	void CreateDepthStencils();

	void ResetCommandLists();
	void ReleaseSizeDependentResoursces();

	private:
	HWND hwnd;
	UINT currentFrame;
	HRESULT hr = S_OK;

	ID3D12Debug debugController;
	
	IDXGISwapChain4* swapChain;
	ID3D12Device8* device = nullptr;
	ID3D12CommandQueue* cmdQueue = nullptr;
	ID3D12GraphicsCommandList10* graphicsList = nullptr;
	ID3D12CommandAllocator* commandAllocator = nullptr;
	ID3D12RootSignature* rootSignature = nullptr;

	D3D12_VIEWPORT viewport;
	D3D12_RECT scissorRect;

	ID3D12Fence1* graphicsFence;
	UINT64 fenceValue;
	HANDLE fenceEvent;

	ID3DBlob*		pixelShaderBlobs;
	ID3DBlob*		vertexShaderBlobs;

	ID3D12Resource2* depthStencilResource;
	ID3D12Resource2* constantBufferResource;
};
