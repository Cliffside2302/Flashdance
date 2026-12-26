#include "D3D12Backend.h"

void D3D12Backend::Initialize(IWindow& window)
{
	this->deviceManager.Initialize();

	ID3D12Device10* pDevice = deviceManager.GetDevice();

	meshManager = std::make_unique<D3D12MeshManager>();
	resourceManager = std::make_unique<D3D12ResourceManager>();
	renderer = std::make_unique<D3D12Renderer>();

	meshManager->Initialize(pDevice);
	resourceManager->Initialize(pDevice);
	renderer->Initialize(pDevice, window, meshManager.get());
}

void D3D12Backend::Render(const RenderData& renderData)
{
	this->renderer->Render(renderData);
}


void D3D12Backend::Shutdown()
{
	//Destroy every Mesh Object and every resource
	//Wait for every piece of GPU work to be finished and then release subsystems
	this->renderer->Shutdown();
}


IMesh& D3D12Backend::Mesh()
{
	return *meshManager;
}

IResource& D3D12Backend::Resources()
{
	return *resourceManager;
}
