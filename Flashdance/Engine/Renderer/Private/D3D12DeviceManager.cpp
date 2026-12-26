#include "D3D12DeviceManager.h"

void D3D12DeviceManager::Initialize()
{
	EnableDebugLayer();
	CreateDevice();
}

void D3D12DeviceManager::CreateDevice()
{
	IDXGIFactory7* factory;
	HRESULT hr = CreateDXGIFactory2(DXGI_CREATE_FACTORY_DEBUG, IID_PPV_ARGS(&factory));
	UINT adapterIndex = 0;
	std::vector<IDXGIAdapter4*> adapters;

	IDXGIAdapter4* current;
	while ( SUCCEEDED(factory->EnumAdapterByGpuPreference(adapterIndex, DXGI_GPU_PREFERENCE_HIGH_PERFORMANCE, IID_PPV_ARGS(&current))) )
	{
		adapters.push_back(current);
		++adapterIndex;
	}

	hr = D3D12CreateDevice(adapters.at(0), D3D_FEATURE_LEVEL_11_0, IID_PPV_ARGS(&device));
}

void D3D12DeviceManager::EnableDebugLayer()
{
	hr = D3D12GetDebugInterface(IID_PPV_ARGS(&debug));
	debug->EnableDebugLayer();
}




ID3D12Device8* D3D12DeviceManager::GetDevice()
{
	return this->device;
}


