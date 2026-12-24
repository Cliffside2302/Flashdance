#include "RigidBody.h"

const DirectX::XMVECTOR& RigidBody::GetVelocityVec() const
{
	return this->velocity;
}

DirectX::XMFLOAT3 RigidBody::GetVelocity() const
{
	DirectX::XMFLOAT3 result;
	DirectX::XMStoreFloat3(&result, velocity);
	return result;
}

void RigidBody::SetVelocity(float x, float y, float z)
{
	DirectX::XMFLOAT3 t = { x , y, z };
	this->velocity = DirectX::XMLoadFloat3( &t);
	this->UpdateMatrices();
}

void RigidBody::SetVelocity(const DirectX::XMVECTOR vec)
{
	this->velocity = vec;
	this->UpdateMatrices();
}

void RigidBody::AdjustVelocity(float x, float y, float z)
{
	using namespace DirectX;
	DirectX::XMFLOAT3 t = { x , y, z };
	DirectX::XMVECTOR inc  = DirectX::XMLoadFloat3(&t);
	this->velocity += inc;

	this->UpdateMatrices();
}

void RigidBody::AdjustVelocity(const DirectX::XMVECTOR vec)
{
	using namespace DirectX;
	this->velocity += vec;

	this->UpdateMatrices();
}

void RigidBody::AdjustVelocityLocal(float x, float y, float z)
{
	using namespace DirectX;

	this->velocity += x * localX + y * localY + z * localZ;
	this->UpdateMatrices();
}

void RigidBody::AdjustVelocityLocal(const DirectX::XMVECTOR vec)
{
	using namespace DirectX;
	DirectX::XMFLOAT3 t;
	XMStoreFloat3(&t, vec);

	this->velocity += t.x * localX + t.y * localY + t.z * localZ;
}

void RigidBody::SetActive()
{
	useGravity = true;
}

void RigidBody::SetPassive()
{
	useGravity = false;
}

bool RigidBody::IsActive() const
{
	return useGravity;
}

void RigidBody::UpdateMatrices()
{
	//No matrix stuff needed

	//Update Physic Parameters:
	DirectX::XMFLOAT3 t;
	DirectX::XMStoreFloat3(&t, DirectX::XMVector3Length(velocity));
	speed = t.x;

	UpdateLocalTransforms();
}


