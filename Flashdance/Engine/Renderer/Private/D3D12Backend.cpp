#include "D3D12Backend.h"

void D3D12Backend::Initialize(IWindow& window)
{
	this->deviceManager.Initialize();

	ID3D12Device8* pDevice = deviceManager.GetDevice();
	
	CreateRootSignatures();
	CreateDescriptorHeaps();
	CreateCommandAllocators();
	CreateCommandQueues();
	CreateCommandLists();
	CreatePSOs();
	CreateFences();
	CreateSwapChain(window);

	meshManager = std::make_unique<D3D12MeshManager>();
	resourceManager = std::make_unique<D3D12ResourceManager>();

	//Assign D3D12 Device to subsystems
	meshManager->AssignDevice(deviceManager.GetDevice());
	resourceManager->AssignDevice(deviceManager.GetDevice());

	meshManager->Initialize();
	resourceManager->Initialize();

}

void D3D12Backend::Render(const RenderData& renderData)
{
	



}

void D3D12Backend::Shutdown()
{
}

//Maybe leave swapChain owned by renderer
void D3D12Backend::CreateSwapChain(IWindow& window)
{
	ID3D12Device8* device = deviceManager.GetDevice();

	HWND windowHandle = static_cast<HWND>(window.GetNativeWindowHandle().value);

	IDXGIFactory7* factory;
	HRESULT hr = CreateDXGIFactory2(DXGI_CREATE_FACTORY_DEBUG, IID_PPV_ARGS(&factory));
	IDXGISwapChain1* tmp = nullptr;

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
	hr = factory->CreateSwapChainForHwnd(cmdQueue, windowHandle, &desc, nullptr, nullptr, &tmp);

	//Turn swapChain1 into a swapChain4
	hr = tmp->QueryInterface(IID_PPV_ARGS(&swapChain));


	D3D12_CPU_DESCRIPTOR_HANDLE rtvHandle = renderTargetDescHeap->GetCPUDescriptorHandleForHeapStart();
	for ( UINT i = 0; i < 3; ++i )
	{
		hr = swapChain->GetBuffer(i, IID_PPV_ARGS(&swapChainRTV[i]));
		device->CreateRenderTargetView(swapChainRTV[i].Get(), nullptr, rtvHandle);
		rtvHandle.ptr += device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);
	}
}

IMesh& D3D12Backend::Mesh()
{
	return *meshManager;
}

IResource& D3D12Backend::Resources()
{
	return *resourceManager;
}

void D3D12Backend::WaitForGPU()
{
	//Increase fenceValue and Signal fence after completion with new value
	++fenceValue;
	cmdQueue->Signal(graphicsFence, fenceValue);

	if ( graphicsFence->GetCompletedValue() < fenceValue )
	{
		graphicsFence->SetEventOnCompletion(fenceValue, D3D12Backend::fenceEvent);
		WaitForSingleObject(fenceEvent, 5000); //Wait max 1 second for frame to be completed
	}
}

void D3D12Backend::CreatePSOs()
{
	ID3D12Device8* device = deviceManager.GetDevice();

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

void D3D12Backend::CreateFences()
{
	ID3D12Device8* device = deviceManager.GetDevice();

	device->CreateFence(fenceValue, D3D12_FENCE_FLAGS::D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&graphicsFence));
	HANDLE fenceEvent = CreateEvent(nullptr, FALSE, FALSE, nullptr);
	D3D12Backend::fenceEvent = CreateEventW(nullptr,
											FALSE,
											FALSE,
											nullptr); //Create a dummy Event Handle to wait on
}

void D3D12Backend::CreateRootSignatures()
{
	ID3D12Device8* device = deviceManager.GetDevice();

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

void D3D12Backend::CompileShaders()
{
	SOLUTION_DIR;
	std::wstring shaderPath = SOLUTION_DIR;

	std::wstring vsPath = shaderPath + L"\Flashdance\\Engine\\Shaders\\VertexShader.hlsl";
	std::wstring psPath = shaderPath + L"\Flashdance\\Engine\\Shaders\\PixelShader.hlsl";

	hr = D3DCompileFromFile(vsPath.c_str(), nullptr, nullptr, "main", "vs_5_1", 0, 0, &vertexShaderBlobs, nullptr);
	hr = D3DCompileFromFile(psPath.c_str(), nullptr, nullptr, "main", "ps_5_1", 0, 0, &pixelShaderBlobs, nullptr);
}

void D3D12Backend::CreateDescriptorHeaps()
{
	ID3D12Device8* device = deviceManager.GetDevice();

	D3D12_DESCRIPTOR_HEAP_DESC desc;
	desc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV;
	desc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_NONE;
	desc.NumDescriptors = 3;
	desc.NodeMask = NULL;

	hr = device->CreateDescriptorHeap(&desc, IID_PPV_ARGS(&renderTargetDescHeap));
}

void D3D12Backend::CreateCommandLists()
{
	ID3D12Device8* device = deviceManager.GetDevice();

	device->CreateCommandList1(NULL, D3D12_COMMAND_LIST_TYPE_DIRECT, D3D12_COMMAND_LIST_FLAG_NONE, IID_PPV_ARGS(&graphicsList));
}

void D3D12Backend::CreateCommandQueues()
{
	ID3D12Device8* device = deviceManager.GetDevice();

	D3D12_COMMAND_QUEUE_DESC qDesc = { };
	qDesc.Flags = D3D12_COMMAND_QUEUE_FLAG_NONE;
	qDesc.NodeMask = NULL;
	qDesc.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
	qDesc.Priority = 0;

	hr = device->CreateCommandQueue(&qDesc, IID_PPV_ARGS(&cmdQueue));

}

void D3D12Backend::CreateCommandAllocators()
{
	ID3D12Device8* device = deviceManager.GetDevice();
	device->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(&commandAllocator));
}

void D3D12Backend::ResetCommandLists()
{
	commandAllocator->Reset();
	graphicsList->Reset(commandAllocator, nullptr);
}
