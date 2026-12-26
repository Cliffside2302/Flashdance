#pragma once

#include <Renderer\\Public\\IGraphicsBackend.h>

#include <PlatformWin32\\Public\\IWindow.h>
#include <Renderer\\Private\\RenderData.h>
#include <wrl\\client.h>

#include "D3D12DeviceManager.h"
#include "D3D12MeshManager.h"
#include "D3D12ResourceManager.h"
#include "D3D12Renderer.h"



class D3D12Backend : public IGraphicsBackend
{
	public:
	void Initialize(IWindow& window) override;
	void Render(const RenderData& renderData) override; //One line of forwardning is fine here -> TODO later solve with interfaces aswell
	virtual void Shutdown() override;

	virtual IMesh& Mesh() override;
	virtual IResource& Resources() override;

	private:
	HRESULT hr = S_OK;
	std::unique_ptr<D3D12MeshManager> meshManager = { };
	std::unique_ptr<D3D12ResourceManager> resourceManager = { };
	std::unique_ptr<D3D12Renderer> renderer = { };
	D3D12DeviceManager deviceManager = { }; //Needs no interface; exlusive to DirectX Renderer
};
