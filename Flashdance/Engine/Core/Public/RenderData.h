#pragma once

#include <vector>
#include <DirectXMath.h>
#include <Core\\Public\\EngineHandles.h>

//TODO: make the RenderData contain lists of objects
struct RenderData
{
	DirectX::XMMATRIX viewProjMatrix;
	std::vector<MeshHandle>* mesh;
};
