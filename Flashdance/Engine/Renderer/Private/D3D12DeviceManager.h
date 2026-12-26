#pragma once

#include <d3d12.h>
#include <d3dx12.h>
#include <dxgi1_6.h>
#include <d3dcompiler.h>
#include <DirectXMath.h>


#include <PlatformWin32\\Public\\IWindow.h>

//The Entry point of all things DirectX12. Creates the device and manages SwapChain
//Only needs the window handle and passes the device to other callers inside Engine
//(ResourceManager, MeshManager, PipelineStateManager, etc)
class D3D12DeviceManager
{
	public:
	void Initialize();
	ID3D12Device8* GetDevice();


	private:
	HRESULT hr = S_OK;

	ID3D12Debug6* debug = nullptr;
	ID3D12Device8* device = nullptr;

	private:
	void EnableDebugLayer();
	void CreateDevice();


};

