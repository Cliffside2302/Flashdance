#pragma once

#include <vector>
#include <d3d12.h>
#include <d3dx12.h>
#include <dxgi1_6.h>
#include <DirectXMath.h>

class D3D12Resource
{
	public:
	void Create();
	void Destroy();

	private:
	bool shouldDestroy;
	ID3D12Resource3* pResource = { };
};

