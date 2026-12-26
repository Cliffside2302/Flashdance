#include "D3D12Backend.h"

void D3D12Backend::Initialize(IWindow& window)
{
	this->deviceManager.Initialize();

	ID3D12Device8* pDevice = deviceManager.GetDevice();

	meshManager = std::make_unique<D3D12MeshManager>();
	resourceManager = std::make_unique<D3D12ResourceManager>();
	renderer = std::make_unique<D3D12Renderer>();

	ID3D12Device10* device = deviceManager.GetDevice();
	meshManager->Initialize(device);
	resourceManager->Initialize(device);
	renderer->Initialize(device, window, meshManager.get());
}

void D3D12Backend::Render(const RenderData& renderData)
{
	this->renderer->Render(renderData);
}


void D3D12Backend::Shutdown()
{

}


IMesh& D3D12Backend::Mesh()
{
	return *meshManager;
}

IResource& D3D12Backend::Resources()
{
	return *resourceManager;
}
