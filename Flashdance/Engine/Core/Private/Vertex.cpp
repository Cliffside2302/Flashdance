#include <Core\\Public\\Vertex.h>



Vertex3D::Vertex3D( ) :
	pos(0, 0, 0), uv(0, 0), normal(0, 0, 0), tangent(0, 0, 0), binormal(0, 0, 0) { };

Vertex3D::Vertex3D(DirectX::XMFLOAT3 pos, DirectX::XMFLOAT2 uv) :
	pos(pos), uv(uv), normal(0, 0, 0), tangent(0, 0, 0), binormal(0, 0, 0) { };

Vertex3D::Vertex3D(float x, float y, float z) :
	pos(x, y, z), uv(0, 0), normal(0, 0, 0), tangent(0, 0, 0), binormal(0, 0, 0) { };

Vertex2D::Vertex2D( ) :
	pos(0.0, 0.0, 0.0), uv(0.0, 0.0) { };

Vertex2D::Vertex2D(float x, float y, float z, float u, float v) :
	pos(x, y, z), uv(u, v) { };

VertexPosCol::VertexPosCol( float ix, float iy, float iz, float ir, float ig, float ib, float ia ) :
	pos( ix, iy, iz ), col( ir, ig, ib, ia )
{ }

VertexPosCol::VertexPosCol( float ix, float iy, float iz ) :
	pos(ix, iy, iz), col(1.0f, 1.0f, 1.0f, 1.0f)
{ }

VertexPosCol::VertexPosCol( DirectX::XMFLOAT3 ipos, DirectX::XMFLOAT4 icol ) :
	pos( ipos ), col( icol )
{ }

VertexPosCol::VertexPosCol( DirectX::XMFLOAT3 ipos ) :
	pos(ipos), col(1.0f, 1.0f, 1.0f, 1.0f)
{ }



VertexPos::VertexPos( float ix, float iy, float iz ) :
	pos( ix, iy, iz )
{ }

VertexPos::VertexPos( DirectX::XMFLOAT3 ipos ) :
	pos(ipos)
{ }

VertexPosUv::VertexPosUv( float ix, float iy, float iz, float u, float v ) :
	pos(ix, iy, iz), uv(u, v)
{ }

VertexPosUv::VertexPosUv( DirectX::XMFLOAT3 ipos, DirectX::XMFLOAT2 iuv ) :
	pos(ipos), uv(iuv)
{ }
