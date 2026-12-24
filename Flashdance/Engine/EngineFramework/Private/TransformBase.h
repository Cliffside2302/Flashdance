#pragma once

#include <DirectXMath.h>

////////////////////////////////////////////////////////////////
// TODO: Make this cleaner and use the right separations
////////////////////////////////////////////////////////////////

//Class for storing basic 3D Transformations of an Object
//Together with vertex information forms a static mesh
class TransformationBase
{
	public:

	void SetPosition(const DirectX::XMVECTOR& pos);
	void SetPosition(const DirectX::XMFLOAT3& position);
	void SetPosition(float x, float y, float z);
	void AdjustPosition(float x, float y, float z);
	void AdjustPosition(const DirectX::XMFLOAT3 position);
	void AdjustPosition(const DirectX::XMVECTOR& dPos);
	void AdjustPositionLocal(float dx, float dy, float dz);
	void AdjustPositionLocal(const DirectX::XMFLOAT3 dpos);
	void AdjustPositionLocal(const DirectX::XMVECTOR& dpos);

	void SetRotation(const DirectX::XMVECTOR& rotQuaternion);
	void SetRotation(float xPitch, float yYaw, float zRoll);
	void AdjustRotation(float xPitch, float yYaw, float zRoll);
	void AdjustRotationLocal(float xPitch, float yYaw, float zRoll);

	void SetScale(float x, float y, float z);
	void AdjustScale(float x, float y, float z);
	void AdjustScaleLocal(float x, float y, float z);
	const DirectX::XMFLOAT3& GetPosition() const;
	const DirectX::XMVECTOR& GetPositionVec() const;
	const DirectX::XMVECTOR& GetRotation() const;
	const DirectX::XMMATRIX GetRotationMatrix() const;
	const DirectX::XMVECTOR GetRotationQuat() const;
	const DirectX::XMVECTOR GetScaleVec() const;

	//Global Coordinate System Axes
	static const DirectX::XMVECTOR GLOBAL_X;
	static const DirectX::XMVECTOR GLOBAL_Y;
	static const DirectX::XMVECTOR GLOBAL_Z;

	protected:
	//Updates the object's Matrices
	virtual void UpdateMatrices() = 0; //Override this - different method for cameras / objects / etc.

	//Call inside updateMatrices
	void UpdateLocalTransforms();

	DirectX::XMFLOAT3 pos = { 0.0f, 0.0f, 0.0f };
	DirectX::XMVECTOR posVec = DirectX::XMVectorSet(0.0f, 0.0f, 0.0f, 0.0f);
	DirectX::XMVECTOR quatRot = DirectX::XMQuaternionIdentity();
	DirectX::XMFLOAT3 scale = { 1.0f, 1.0f, 1.0f };
	DirectX::XMVECTOR scaleVec = DirectX::XMVectorSet(1.0f, 1.0f, 1.0f, 0.0f);

	DirectX::XMVECTOR localX = DirectX::XMVectorSet(1.0f, 1.0f, 0.0f, 0.0f);
	DirectX::XMVECTOR localY = DirectX::XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f);
	DirectX::XMVECTOR localZ = DirectX::XMVectorSet(0.0f, 0.0f, 1.0f, 0.0f);


};
