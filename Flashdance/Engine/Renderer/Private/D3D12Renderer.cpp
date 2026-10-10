#include <Renderer\\Public\\Renderer.h>

#include <vector>
#include "Renderer.h"

void D3D12Renderer::Initialize(HWND hwnd)
{
	this->hwnd = hwnd;

	//Create Graphics Pipeline
	CreateDescriptorHeaps();
	CreateRootSignatures();
	CompileShaders();
	CreatePSOs();
	CreateFences();
	CreateCommandQueues();
	CreateCommandLists();
	CreateCommandAllocators();

	//Create actual resources
	CreateDepthStencils();

}

void D3D12Renderer::Update()
{
	FLOAT clearColor[4] = { 0.3f, 0.3f, 0.5f, 1.0f };

	D3D12_CPU_DESCRIPTOR_HANDLE rtvHandle;
	rtvHandle.ptr = GetCPUDescriptorHandleForHeapStart().ptr +
		(SIZE_T)currentFrame * device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);

	graphicsList->SetGraphicsRootSignature(this->rootSignature.Get());
	graphicsList->OMSetRenderTargets(1, &rtvHandle, TRUE, &dsvHandle);
	graphicsList->ClearRenderTargetView(rtvHandle, clearColor, 0, nullptr);
	graphicsList->RSSetViewports(1, &viewport);
	graphicsList->RSSetScissorRects(1, &scissorRect);
	graphicsList->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
	swapChain->Present(0, DXGI_PRESENT_TEST);
}

void D3D12Renderer::EnableDebugLayer()
{
    if (SUCCEEDED(D3D12GetDebugInterface(IID_PPV_ARGS(&debugController))))
    {
        debugController->EnableDebugLayer();
    }
	else {
		//Handle Error
	}
}

void D3D12Renderer::Shutdown()
{
	WaitForGPU();
	CloseHandle(fenceEvent);

//	//TODO: release all resources
//
//	debugger->DisableDebugLayer();
//	memoryManager->Stop();
//	graphicsTimer->Stop();
//	return;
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


void D3D12Renderer::CreateDevice()
{
	IDXGIFactory7* factory;
	HRESULT hr = CreateDXGIFactory2(DXGI_CREATE_FACTORY_DEBUG, IID_PPV_ARGS(&factory));
	UINT adapterIndex = 0;
	std::vector<IDXGIAdapter4*> adapters;

	IDXGIAdapter4* current;
	while ( SUCCEEDED(factory->EnumAdapterByGpuPreference(adapterIndex, DXGI_GPU_PREFERENCE_HIGH_PERFORMANCE, IID_PPV_ARGS(&current))))
	{
		adapters.push_back(current);
		++adapterIndex;
	}

	D3D12CreateDevice(adapters.at(0), D3D_FEATURE_LEVEL_1_0_CORE, IID_PPV_ARGS(&device));

	IDXGISwapChain1* tmp;
	DXGI_SWAP_CHAIN_DESC1 desc = { };
	desc.BufferCount = 3;
	desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	desc.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING;
	desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	desc.Height = 1020;
	desc.Width = 1080;
	desc.SampleDesc = { 1, 0 };
	desc.Scaling = DXGI_SCALING_NONE;
	desc.Stereo = FALSE;
	desc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;

	//Turn swapChain1 into a swapChain4
	hr = tmp->QueryInterface(IID_PPV_ARGS(&swapChain));


	D3D12_CPU_DESCRIPTOR_HANDLE rtvHandle = heap->GetCPUDescriptorHandleForHeapStart();
	for ( UINT i = 0; i < 3; ++i )
	{
		swapChain->GetBuffer();
		device->CreateRenderTargetView(rtvs[i].Get(), nullptr, rtvHandle);
		rtvHandle.ptr += device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);
	}
}



void D3D12Renderer::CreatePSOs()
{

	D3D12_INPUT_ELEMENT_DESC pInputElements[] = {
		{"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0},
		{"COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, D3D12_APPEND_ALIGNED_ELEMENT, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0},
	};

	// Create graphics pipeline state for main rendering pass
	{
		D3D12_GRAPHICS_PIPELINE_STATE_DESC desc = { };
		desc.NodeMask = 0;
		desc.Flags = D3D12_PIPELINE_STATE_FLAG_NONE;
		desc.pRootSignature = 
		desc.NumRenderTargets = 1;
		desc.RTVFormats[0] = DXGI_FORMAT_R8G8B8A8_UNORM;
		desc.VS.pShaderBytecode = vertexShaderBlobs[VS_EXPERIMENTAL]->GetBufferPointer();
		desc.VS.BytecodeLength = vertexShaderBlobs[VS_EXPERIMENTAL]->GetBufferSize();
		desc.PS.pShaderBytecode = pixelShaderBlobs[PS_EXPERIMENTAL]->GetBufferPointer();
		desc.PS.BytecodeLength = pixelShaderBlobs[PS_EXPERIMENTAL]->GetBufferSize();
		desc.BlendState = CD3DX12_BLEND_DESC(D3D12_DEFAULT);
		desc.SampleMask = UINT_MAX;
		desc.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
		desc.RasterizerState = CD3DX12_RASTERIZER_DESC2(D3D12_DEFAULT);
		desc.RasterizerState.FillMode = D3D12_FILL_MODE_SOLID;
		desc.RasterizerState.CullMode = D3D12_CULL_MODE_NONE;
		desc.DepthStencilState = CD3DX12_DEPTH_STENCIL_DESC2(D3D12_DEFAULT);
		desc.DepthStencilState.DepthEnable = TRUE;
		desc.DepthStencilState.DepthFunc = D3D12_COMPARISON_FUNC_ALWAYS;
		desc.DSVFormat = DXGI_FORMAT_D16_UNORM;
		desc.SampleDesc = { 1, 0 };
		desc.InputLayout.pInputElementDescs = pInputElements;
		desc.InputLayout.NumElements = _countof(pInputElements);

		device->CreateGraphicsPipelineState(&desc, IID_PPV_ARGS(&pipelineState[PIPELINE_STATE_RENDER]));
	}
}

//void Renderer::ResizeRenderTarget(UINT width, UINT height)
//{
//	// Flush all GPU commands and wait till work is finished
//	this->WaitForGPU();
//
//	// Release all references to SwapChain Backbuffer targets
//	for ( UINT i = 0; i < Engine::Engine::settings.graphics.bufferCount; ++i )
//	{
//		window->swapChain.rtvs[i].Reset();
//	}
//
//	// Resize Buffers
//	window->swapChain.ptr->ResizeBuffers(0, //preserve bufferCount
//										 width,
//										 height,
//										 DXGI_FORMAT_UNKNOWN, //preserve Format
//										 DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH);
//
//	//Recreate the RTV Resources
//	D3D12_CPU_DESCRIPTOR_HANDLE rtvHandle = this->window->swapChain.heap->GetCPUDescriptorHandleForHeapStart();
//	for ( UINT i = 0; i < Engine::Engine::settings.graphics.bufferCount; ++i )
//	{
//		window->swapChain.ptr->GetBuffer(i, IID_PPV_ARGS(&window->swapChain.rtvs[i]));
//		device->CreateRenderTargetView(window->swapChain.rtvs[i].Get(), nullptr, rtvHandle);
//		rtvHandle.ptr += device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);
//	}
//
//}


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

	//Constant buffer view
	rootParams[0].ParameterType = D3D12_ROOT_PARAMETER_TYPE_CBV;
	rootParams[0].Descriptor.Flags = D3D12_ROOT_DESCRIPTOR_FLAG_NONE;
	rootParams[0].Descriptor.ShaderRegister = 0; //ShaderRegister (b0)
	rootParams[0].Descriptor.RegisterSpace = 0;
	rootParams[0].ShaderVisibility = D3D12_SHADER_VISIBILITY_ALL;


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
	desc12.NumParameters = 1;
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

	device->CreateRootSignature(NULL, rootSignatureBlob->GetBufferPointer(), rootSignatureBlob->GetBufferSize(), IID_PPV_ARGS(&rootSignature));
}

void D3D12Renderer::CompileShaders()
{
	//D3DCompileFromFile(L"Shaders\\VertexShader.hlsl", nullptr, nullptr, "main", "vs_5_1", 0, 0, &vertexShaderBlobs[VS_EXPERIMENTAL], nullptr);
	//D3DCompileFromFile(L"Shaders\\PixelShader.hlsl", nullptr, nullptr, "main", "ps_5_1", 0, 0, &pixelShaderBlobs[PS_EXPERIMENTAL], nullptr);
}

void D3D12Renderer::CreateDescriptorHeaps()
{
	D3D12_DESCRIPTOR_HEAP_DESC desc;
	desc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV;
	desc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_NONE;
	desc.NumDescriptors = 3;
	desc.NodeMask = NULL;

	device->CreateDescriptorHeap(&desc, IID_PPV_ARGS(&swapChain));
}

void D3D12Renderer::CreateCommandLists()
{
	device->CreateCommandList1(NULL, D3D12_COMMAND_LIST_TYPE_DIRECT, D3D12_COMMAND_LIST_FLAG_NONE, IID_PPV_ARGS(&graphicsList));
}

void D3D12Renderer::ResetCommandLists()
{
	commandAllocator->Reset();
	graphicsList->Reset(commandAllocator, nullptr);
}

void D3D12Renderer::CreateCommandQueues()
{
	D3D12_COMMAND_QUEUE_DESC qDesc = { };
	qDesc.Flags = D3D12_COMMAND_QUEUE_FLAG_DISABLE_GPU_TIMEOUT;
	qDesc.NodeMask = NULL;
	qDesc.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
	qDesc.Priority = 0;

	hr = device->CreateCommandQueue(&qDesc, IID_PPV_ARGS(&cmdQueue));

}


void D3D12Renderer::CreateCommandAllocators()
{
	device->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(&commandAllocator));
}


//void Renderer::ReleaseSizeDependentResources()
//{
//	const INT& frameCount = 3;
//	WaitForGPU();
//
//	for ( int i = 0; i < frameCount; ++i )
//	{
//		window->swapChain.rtvs[i].Reset();
//	}
//}




