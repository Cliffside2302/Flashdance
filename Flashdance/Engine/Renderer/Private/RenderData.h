#pragma once



#include <DirectXMath.h>

struct RenderData
{
	DirectX::XMMATRIX wvpMatrix;
	D3D12_VERTEX_BUFFER_VIEW vbView;
};
