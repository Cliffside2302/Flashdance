#pragma once

#include <DirectXMath.h>

struct VertexPos {
	VertexPos( float ix, float iy, float iz );
	VertexPos( DirectX::XMFLOAT3 ipos );

	DirectX::XMFLOAT3 pos;
};

struct VertexPosCol {
	VertexPosCol( float ix, float iy, float iz, float ir, float ig, float ib, float ia );
	VertexPosCol( float ix, float iy, float iz);
	VertexPosCol( DirectX::XMFLOAT3 ipos, DirectX::XMFLOAT4 icol );
	VertexPosCol( DirectX::XMFLOAT3 ipos );
	DirectX::XMFLOAT3 pos;
	DirectX::XMFLOAT4 col;
};

struct VertexPosUv {
	VertexPosUv( float ix, float iy, float iz, float u, float v );
	VertexPosUv( DirectX::XMFLOAT3 ipos, DirectX::XMFLOAT2 iuv);
	DirectX::XMFLOAT3 pos;
	DirectX::XMFLOAT2 uv;
};

struct Vertex3D {
	Vertex3D( );
	Vertex3D(DirectX::XMFLOAT3 pos, DirectX::XMFLOAT2 uv);
	Vertex3D(float x, float y, float z);

	DirectX::XMFLOAT3 pos = { 0, 0, 0 };
	DirectX::XMFLOAT2 uv = { 0, 0 };

	DirectX::XMFLOAT3 normal { 0, 0, 0 };
	DirectX::XMFLOAT3 tangent { 0, 0, 0};
	DirectX::XMFLOAT3 binormal { 0, 0, 0};
};

struct Vertex2D {
	Vertex2D( );
	Vertex2D(float x, float y, float z, float u, float v);
	DirectX::XMFLOAT3 pos;
	DirectX::XMFLOAT2 uv;
};


