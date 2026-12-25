#pragma once


#include <d3d12.h>
#include <d3dx12.h>
#include <dxgi1_6.h>
#include <d3dcompiler.h>
#include <DirectXMath.h>

#include <Renderer\\Public\\IRenderer.h>
#include <Renderer\\Private\\RenderData.h>

#include <Core\\Public\\Timer.h>



// Handles all the draw calls and resource binding
// Queries Resource Manager for resources it needs and asks
// What do i Draw? To what window? How? How often? With what resources bound?
// Not a single resource should reside in D3D12Renderer
class D3D12Renderer : public IRenderer
{
	public:
	virtual void Initialize(IWindow* window) override;
	virtual void Shutdown() override;

	virtual void BeginFrame() override; //Frame prep - bind resources and query manager for handles
	virtual void EndFrame() override; //Cleanup and present 
	virtual void Render(const RenderData& data) override; //Execute draw Calls

	private: //constants
	HWND window; //associated HWND
	HRESULT hr = S_OK;
	FLOAT clearColor[4] = { 1.0f, 0.5, 1.0f, 1.0f };
	UINT currentFrame;
	D3D12_VIEWPORT viewport{ .TopLeftX = 0, .TopLeftY = 0, .Width = 1920, .Height = 1080, .MinDepth = 0.01f, .MaxDepth = 1.0f };
	D3D12_RECT scissorRect{ .left = 0, .top = 0, .right = 1920, .bottom = 1080 };

	private:
	Timer graphicsTimer;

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

	private: //triangle resources
	ID3D12Heap* uploadHeap;
	ID3D12Heap* defaultHeap;
	ID3D12Resource2* defaultBuffer;




	private:
	void EnableDebugLayer();

	void WaitForGPU();
	void ResetCommandLists();

	//Create Graphics Pipeline
	void CreateDevice(); //Initialize DX12 Device adapter
	void CreateCommandAllocators();
	void CreateCommandLists();
	void CreateCommandQueues();
	void CreateHeaps();
	void CreateUploadHeap(SIZE_T sizeInBytes);
	void CreateBuffers();
	void CreateSwapChain();
	void CreateDescriptorHeaps();
	void CreatePSOs();
	void CreateRootSignatures();
	void CreateFences();
	void CompileShaders();

	//Scene
	void CreateTriangleBuffers();
	void CreateFloor();

	//Utility
	void CopyDataToBuffer(void* pData, SIZE_T size);

};


