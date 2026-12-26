#pragma once

#include <DirectXMath.h>
#include <Core\\Public\\EngineHandles.h>

struct RenderData
{
	DirectX::XMMATRIX viewProjMatrix;
	MeshHandle mesh;
};
