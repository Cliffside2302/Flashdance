#pragma once

#include <PlatformWin32\\Public\\IWindow.h>

#include <d3d12.h>
#include <d3dx12.h>
#include <dxgi1_6.h>
#include <d3dcompiler.h>
#include <DirectXMath.h>


struct RenderData;


// This exposes the Renderer Module's API to the Public; only these functions are visible
// The rest is Private implementation.
class IRenderer {
public:

virtual void Initialize(ID3D12Device8* device, IWindow* pWindow) = 0;
virtual void Shutdown() = 0;


virtual void BeginFrame() = 0;
virtual void Render(const RenderData& data) = 0;
virtual void EndFrame () = 0;



};