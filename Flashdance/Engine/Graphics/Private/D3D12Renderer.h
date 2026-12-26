#pragma once


#include <d3d12.h>
#include <d3dx12.h>
#include <dxgi1_6.h>
#include <d3dcompiler.h>
#include <DirectXMath.h>
#include <wrl\\client.h>

#include <Core\\Public\\RenderData.h>
#include <Window\\Public\\IWindow.h>
#include <Core\\Private\\Timer.h>
#include <Graphics\\Private\\D3D12MeshManager.h>

static const FLOAT worldBackground[4] = { 0.2f, 0.2f, 0.4f, 0.4f };

// Handles all the draw calls and resource binding
// Queries Resource Manager for resources it needs and asks
// What do i Draw? To what window? How? How often? With what resources bound?
// Not a single resource or heap or fence should reside in D3D12Renderer
class D3D12Renderer
{
	public:
	//possible Interface implementing function so that the engine can syncronise with other subsystems
	//virtual void WaitForGPU()
public:
	void Initialize(ID3D12Device10* pDevice, IWindow& window, D3D12MeshManager* meshManager); //Needs a reference to the meshmanager for Looking up Vertex Buffers
	void Shutdown();
	void Render(const RenderData& data); //Execute draw Calls

private:
	void BeginFrame(); //Frame prep - bind resources and query manager for handles
	void EndFrame(); //Cleanup and present 
private: //constants
	HWND window; //associated HWND
	HRESULT hr = S_OK;
	ID3D12Device8* device = nullptr;
	D3D12MeshManager* meshManager = nullptr;
	Microsoft::WRL::ComPtr<IDXGISwapChain4> swapChain = nullptr;
	Microsoft::WRL::ComPtr<ID3D12Resource2> swapChainRTV[3] = { };

	UINT currentFrame;
	D3D12_VIEWPORT viewport{ .TopLeftX = 0, .TopLeftY = 0, .Width = 1920, .Height = 1080, .MinDepth = 0.01f, .MaxDepth = 1.0f };
	D3D12_RECT scissorRect{ .left = 0, .top = 0, .right = 1920, .bottom = 1080 };

	private:
	Timer graphicsTimer;

	private: //d3d components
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

	private: //triangle resources
	ID3D12Heap* uploadHeap;
	ID3D12Heap* defaultHeap;
	ID3D12Resource2* defaultBuffer;

	private:
	void WaitForGPU();
	void ResetCommandLists();
	void CreateSwapChain(IWindow& window);

	//Create Graphics Pipeline
	void CreateCommandAllocators();
	void CreateCommandLists();
	void CreateCommandQueues();

	void CreateDescriptorHeaps();
	void CreatePSOs();
	void CreateRootSignatures();
	void CreateFences();
	void CompileShaders();
};


