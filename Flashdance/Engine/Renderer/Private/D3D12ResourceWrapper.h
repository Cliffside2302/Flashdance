#pragma once

#include <d3d12.h>
#include <d3dx12.h>
#include <dxgi1_6.h>
#include <DirectXMath.h>
#include <vector>


// One Resource. Buffer, texture, render target.
// Can get flagged by owner to be destroyed/released after next frame
class D3D12ResourceWrapper
{
	public:
	void Create();
	void Destroy(); //Flags resource for release

	private:
	D3D12ResourceWrapper* pResource = nullptr;
	bool shouldDestroy = false;
};

