#pragma once

#include <DirectXMath.h>
#include <Core\\Public\\EngineHandles.h>

//TODO: make the RenderData contain lists of objects
struct RenderData
{
	DirectX::XMMATRIX viewProjMatrix;
	MeshHandle mesh;
};
