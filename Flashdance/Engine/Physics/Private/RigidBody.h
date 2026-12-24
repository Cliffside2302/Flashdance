#pragma once


#include <EngineFramework\\Private\\TransformBase.h>

class RigidBody : public TransformationBase
{
	public:
	const DirectX::XMVECTOR& GetVelocityVec() const;
	DirectX::XMFLOAT3 GetVelocity() const;

	void SetVelocity(float x, float y, float z);
	void SetVelocity(const DirectX::XMVECTOR vec);
	void AdjustVelocity(float x, float y, float z);
	void AdjustVelocity(const DirectX::XMVECTOR vec);
	void AdjustVelocityLocal(float x, float y, float z); //Probably not really used
	void AdjustVelocityLocal(const DirectX::XMVECTOR vec);

	void SetActive();
	void SetPassive();
	bool IsActive() const;

	private:
	float mass = 1.0f;
	bool useGravity = true;
	float speed = 0.0f;
	DirectX::XMVECTOR velocity = DirectX::XMVectorSet(0.0f, 0.0f, 0.0f, 0.0f);

	void UpdateMatrices();
	 
	//DirectX::XMVECTOR gravityCenter;
	//Mesh collisionBox;
};