#include "D3D12DeviceManager.h"

void D3D12DeviceManager::Initialize()
{
	EnableDebugLayer();
	CreateDevice();
}

void D3D12DeviceManager::CreateDevice()
{
	Microsoft::WRL::ComPtr<IDXGIFactory7> factory = nullptr;
	HRESULT hr = CreateDXGIFactory2(DXGI_CREATE_FACTORY_DEBUG, IID_PPV_ARGS(&factory));
	UINT adapterIndex = 0;
	std::vector<Microsoft::WRL::ComPtr < IDXGIAdapter4>> adapters;

	Microsoft::WRL::ComPtr<IDXGIAdapter4> current = nullptr;
	while ( SUCCEEDED(factory->EnumAdapterByGpuPreference(adapterIndex, DXGI_GPU_PREFERENCE_HIGH_PERFORMANCE, IID_PPV_ARGS(&current))) )
	{
		adapters.push_back(current);
		++adapterIndex;
	}

	Microsoft::WRL::ComPtr<ID3D12Device8> tmp = nullptr;
	hr = D3D12CreateDevice(adapters.at(0).Get(), D3D_FEATURE_LEVEL_11_0, IID_PPV_ARGS(&tmp));

	//Query D3D12Device16 Interface
	hr = tmp->QueryInterface(IID_PPV_ARGS(&this->device));

}

void D3D12DeviceManager::EnableDebugLayer()
{
	hr = D3D12GetDebugInterface(IID_PPV_ARGS(&debug));
	debug->EnableDebugLayer();
}

ID3D12Device10* D3D12DeviceManager::GetDevice()
{
	return this->device.Get();
}


