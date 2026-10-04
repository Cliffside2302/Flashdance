#pragma once


#include <d3d12.h>
#include <dxgi1_6.h>


class Renderer
{
	public:
	void Initialize(HWND hWnd);
	void Update();

	private:
	HRESULT hr = S_OK;
	IDXGISwapChain4* swapChain;
	ID3D12Device8* device = nullptr;
	ID3D12CommandQueue* cmdQueue = nullptr;
	ID3D12GraphicsCommandList10* graphicsList = nullptr;
	ID3D12CommandAllocator* commandAllocator = nullptr;
	ID3D12RootSignature* rootSignature = nullptr;


	void WaitForGPU();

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
