#include <Graphics\\Private\\D3D12Renderer.h>


#include <vector>
#include <Core\\Public\\Vertex.h>
#include <Window\\Private\\Win32Window.h>


void D3D12Renderer::Initialize(ID3D12Device10* pDevice, IWindow& window, D3D12MeshManager* meshManager)
{
	this->device = pDevice;
	this->meshManager = meshManager;

	CreateRootSignatures();
	CreateDescriptorHeaps();
	CreateCommandAllocators();
	CreateCommandQueues();
	CreateCommandLists();
	CreatePSOs();
	CreateFences();

	CreateSwapChain(window);
	graphicsTimer.Start();
}

void D3D12Renderer::BeginFrame()
{
	ResetCommandLists();
	currentFrame = swapChain->GetCurrentBackBufferIndex();

	D3D12_CPU_DESCRIPTOR_HANDLE rtvHandle = renderTargetDescHeap->GetCPUDescriptorHandleForHeapStart();
	rtvHandle.ptr += (SIZE_T)currentFrame * device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);

	D3D12_RESOURCE_BARRIER barrier = CD3DX12_RESOURCE_BARRIER::Transition(swapChainRTV[currentFrame].Get(), D3D12_RESOURCE_STATE_COMMON, D3D12_RESOURCE_STATE_RENDER_TARGET);


	graphicsList->ResourceBarrier(1, &barrier);
	graphicsList->SetGraphicsRootSignature(rootSignature);
	graphicsList->SetPipelineState(pipelineState);
	graphicsList->ClearRenderTargetView(rtvHandle, worldBackground, 0, nullptr);


	graphicsList->RSSetViewports(1, &viewport);
	graphicsList->RSSetScissorRects(1, &scissorRect);
	graphicsList->OMSetRenderTargets(1, &rtvHandle, false, nullptr);
}

void D3D12Renderer::Render(const RenderData& data)
{
	this->BeginFrame();

	//TODO: Lookup Meshes and extract their VB and IB
	for ( MeshHandle h : *data.mesh )
	{
		D3D12Mesh* pMesh = meshManager->LookupMesh(h);
		if ( pMesh == nullptr ) //nothing to draw
		{
			this->EndFrame();
			return;
		}
		std::uint32_t buffersize = pMesh->vertexCount * pMesh->vertexStride;

		D3D12_VERTEX_BUFFER_VIEW view = { .BufferLocation = pMesh->vertexBuffer->GetGPUVirtualAddress(), .SizeInBytes = buffersize, .StrideInBytes = pMesh->vertexStride };

		graphicsList->SetGraphicsRoot32BitConstants(0, 16, &data.viewProjMatrix, 0);

		graphicsList->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		graphicsList->IASetVertexBuffers(0, 1, &view);
		graphicsList->DrawInstanced(pMesh->vertexCount, 1, 0, 0); //TODO: same here
	}





	this->EndFrame();
}

void D3D12Renderer::EndFrame()
{
	D3D12_RESOURCE_BARRIER barrier = CD3DX12_RESOURCE_BARRIER::Transition(swapChainRTV[currentFrame].Get(), D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PRESENT);
	graphicsList->ResourceBarrier(1, &barrier);
	graphicsList->Close();
	ID3D12CommandList* lists[] = { graphicsList };
	cmdQueue->ExecuteCommandLists(1, lists);
	WaitForGPU();

	hr = swapChain->Present(0, 0);
}

void D3D12Renderer::Shutdown()
{
	WaitForGPU();
	//Release everything
}

void D3D12Renderer::WaitForGPU()
{
	//Increase fenceValue and Signal fence after completion with new value
	++fenceValue;
	cmdQueue->Signal(graphicsFence, fenceValue);

	if ( graphicsFence->GetCompletedValue() < fenceValue )
	{
		graphicsFence->SetEventOnCompletion(fenceValue, D3D12Renderer::fenceEvent);
		WaitForSingleObject(fenceEvent, 5000); //Wait max 1 second for frame to be completed
	}
}

void D3D12Renderer::CreatePSOs()
{
	CompileShaders();

	D3D12_INPUT_ELEMENT_DESC pInputElements[] = {
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
		//{"COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, D3D12_APPEND_ALIGNED_ELEMENT, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0},
	};

	// Create graphics pipeline state for main rendering pass
	D3D12_GRAPHICS_PIPELINE_STATE_DESC desc = { };
	desc.pRootSignature = rootSignature;
	desc.NodeMask = 0;
	desc.Flags = D3D12_PIPELINE_STATE_FLAG_NONE;
	desc.NumRenderTargets = 1;
	desc.RTVFormats[0] = DXGI_FORMAT_R8G8B8A8_UNORM;
	desc.VS.pShaderBytecode = vertexShaderBlobs->GetBufferPointer();
	desc.VS.BytecodeLength = vertexShaderBlobs->GetBufferSize();
	desc.PS.pShaderBytecode = pixelShaderBlobs->GetBufferPointer();
	desc.PS.BytecodeLength = pixelShaderBlobs->GetBufferSize();
	desc.BlendState = CD3DX12_BLEND_DESC(D3D12_DEFAULT);
	desc.SampleMask = UINT_MAX;
	desc.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
	desc.RasterizerState = CD3DX12_RASTERIZER_DESC(D3D12_DEFAULT);
	desc.RasterizerState.FillMode = D3D12_FILL_MODE_SOLID;
	desc.RasterizerState.CullMode = D3D12_CULL_MODE_NONE;
	desc.DepthStencilState = CD3DX12_DEPTH_STENCIL_DESC(D3D12_DEFAULT);
	desc.DepthStencilState.DepthEnable = FALSE;
	desc.DepthStencilState.DepthFunc = D3D12_COMPARISON_FUNC_ALWAYS;
	desc.DSVFormat = DXGI_FORMAT_UNKNOWN;
	desc.SampleDesc = { 1, 0 };
	desc.InputLayout.pInputElementDescs = pInputElements;
	desc.InputLayout.NumElements = _countof(pInputElements);

	hr = device->CreateGraphicsPipelineState(&desc, IID_PPV_ARGS(&pipelineState));
}

void D3D12Renderer::CreateFences()
{
	device->CreateFence(fenceValue, D3D12_FENCE_FLAGS::D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&graphicsFence));
	HANDLE fenceEvent = CreateEvent(nullptr, FALSE, FALSE, nullptr);
	D3D12Renderer::fenceEvent = CreateEventW(nullptr,
											FALSE,
											FALSE,
											nullptr); //Create a dummy Event Handle to wait on
}

void D3D12Renderer::CreateRootSignatures()
{
	//Initialize Root Parameters
	D3D12_ROOT_PARAMETER1 rootParams[1] = { };

	//Player WVP Matrix
	rootParams[0].ParameterType = D3D12_ROOT_PARAMETER_TYPE_32BIT_CONSTANTS;
	rootParams[0].ShaderVisibility = D3D12_SHADER_VISIBILITY_VERTEX;
	rootParams[0].Constants.Num32BitValues = 16;
	rootParams[0].Constants.RegisterSpace = 0;
	rootParams[0].Constants.ShaderRegister = 0;


	D3D12_STATIC_SAMPLER_DESC1 staticSampler;
	staticSampler.Flags = D3D12_SAMPLER_FLAG_NONE;
	staticSampler.Filter = D3D12_FILTER_ANISOTROPIC;
	staticSampler.AddressU = D3D12_TEXTURE_ADDRESS_MODE_BORDER;
	staticSampler.AddressV = D3D12_TEXTURE_ADDRESS_MODE_BORDER;
	staticSampler.AddressW = D3D12_TEXTURE_ADDRESS_MODE_BORDER;
	staticSampler.MipLODBias = 0.0f;
	staticSampler.MaxAnisotropy = 16;
	staticSampler.ComparisonFunc = D3D12_COMPARISON_FUNC_ALWAYS;
	staticSampler.BorderColor = D3D12_STATIC_BORDER_COLOR_OPAQUE_WHITE_UINT;
	staticSampler.MinLOD = 0;
	staticSampler.MaxLOD = D3D12_FLOAT32_MAX;
	staticSampler.ShaderRegister = 0;
	staticSampler.RegisterSpace = 0;
	staticSampler.ShaderVisibility = D3D12_SHADER_VISIBILITY_PIXEL;

	//Create Description for the root signature version 1.2
	D3D12_ROOT_SIGNATURE_DESC2 desc12 = { };
	desc12.pParameters = rootParams;
	desc12.NumParameters = _countof(rootParams);
	desc12.pStaticSamplers = &staticSampler;
	desc12.NumStaticSamplers = 1;
	desc12.Flags = D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT;

	//Holds any version of a root signature description, and is designed to be used with serialization/deserialization functions.
	D3D12_VERSIONED_ROOT_SIGNATURE_DESC versionedDesc = { };
	versionedDesc.Version = D3D_ROOT_SIGNATURE_VERSION_1_2;
	versionedDesc.Desc_1_2 = desc12;

	ID3DBlob* rootSignatureBlob;
	ID3DBlob* errorBlob;
	HRESULT hr = D3D12SerializeVersionedRootSignature(&versionedDesc, &rootSignatureBlob, &errorBlob);

	hr = device->CreateRootSignature(NULL, rootSignatureBlob->GetBufferPointer(), rootSignatureBlob->GetBufferSize(), IID_PPV_ARGS(&rootSignature));
}

void D3D12Renderer::CompileShaders()
{
	SOLUTION_DIR;
	std::wstring shaderPath = SOLUTION_DIR;


	std::wstring vsPath = shaderPath + L"\\Flashdance\\Engine\\Shaders\\VertexShader.hlsl";
	std::wstring psPath = shaderPath + L"\\Flashdance\\Engine\\Shaders\\PixelShader.hlsl";

	hr = D3DCompileFromFile(vsPath.c_str(), nullptr, nullptr, "main", "vs_5_1", 0, 0, &vertexShaderBlobs, nullptr);
	hr = D3DCompileFromFile(psPath.c_str(), nullptr, nullptr, "main", "ps_5_1", 0, 0, &pixelShaderBlobs, nullptr);
}

void D3D12Renderer::CreateDescriptorHeaps()
{
	D3D12_DESCRIPTOR_HEAP_DESC desc;
	desc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV;
	desc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_NONE;
	desc.NumDescriptors = 3;
	desc.NodeMask = NULL;

	hr = device->CreateDescriptorHeap(&desc, IID_PPV_ARGS(&renderTargetDescHeap));
}

void D3D12Renderer::CreateCommandLists()
{
	device->CreateCommandList1(NULL, D3D12_COMMAND_LIST_TYPE_DIRECT, D3D12_COMMAND_LIST_FLAG_NONE, IID_PPV_ARGS(&graphicsList));
}

void D3D12Renderer::CreateCommandQueues()
{
	D3D12_COMMAND_QUEUE_DESC qDesc = { };
	qDesc.Flags = D3D12_COMMAND_QUEUE_FLAG_NONE;
	qDesc.NodeMask = NULL;
	qDesc.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
	qDesc.Priority = 0;

	hr = device->CreateCommandQueue(&qDesc, IID_PPV_ARGS(&cmdQueue));

}

void D3D12Renderer::CreateCommandAllocators()
{
	device->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(&commandAllocator));
}

void D3D12Renderer::ResetCommandLists()
{
	commandAllocator->Reset();
	graphicsList->Reset(commandAllocator, nullptr);
}

void D3D12Renderer::CreateSwapChain(IWindow& window)
{
	IDXGIFactory7* factory;
	HRESULT hr = CreateDXGIFactory2(DXGI_CREATE_FACTORY_DEBUG, IID_PPV_ARGS(&factory));
	IDXGISwapChain1* tmp = nullptr;

	HWND handle = static_cast<HWND>(window.GetNativeWindowHandle().value);

	DXGI_SWAP_CHAIN_DESC1 desc = { };
	desc.BufferCount = 3;
	desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	desc.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING;
	desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	desc.Height = 1080;
	desc.Width = 1920;
	desc.SampleDesc = { 1, 0 };
	desc.Scaling = DXGI_SCALING_NONE;
	desc.Stereo = FALSE;
	desc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;

	//Create Swapchain
	hr = factory->CreateSwapChainForHwnd(cmdQueue, handle, &desc, nullptr, nullptr, &tmp);

	//Turn swapChain1 into a swapChain4
	hr = tmp->QueryInterface(IID_PPV_ARGS(this->swapChain.GetAddressOf()));


	D3D12_CPU_DESCRIPTOR_HANDLE rtvHandle = renderTargetDescHeap->GetCPUDescriptorHandleForHeapStart();
	for ( UINT i = 0; i < 3; ++i )
	{
		hr = swapChain->GetBuffer(i, IID_PPV_ARGS(this->swapChainRTV[i].GetAddressOf()));
		device->CreateRenderTargetView(this->swapChainRTV[i].Get(), nullptr, rtvHandle);
		rtvHandle.ptr += device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);
	}
}
