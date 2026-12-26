#pragma once

#include <PlatformWin32\\Public\\IWindow.h>
#include <Core\\Public\\EngineHandles.h>
#include <Renderer\\Public\\IMesh.h>
#include <Renderer\\Public\\IResource.h>

#include <d3d12.h>
#include <d3dx12.h>
#include <dxgi1_6.h>
#include <d3dcompiler.h>
#include <DirectXMath.h>


struct RenderData;


// This exposes the DirectX12 Backend Module's API to the Public; only these functions are visible
// The rest is Private implementation of the D3D12 classes.
class IRenderer
{
	public:
	virtual ~IRenderer() = default;

	virtual void Initialize(IWindow& window) = 0;

	virtual void Render(const RenderData& data) = 0;

	virtual void Shutdown() = 0;

	//Hand out interfaces to subsystems. TODO: Make them RETURN interfaces aswell
	virtual IMesh& Mesh() = 0;
	virtual IResource& Resources() = 0;
};