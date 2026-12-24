#pragma once

#include "TransformBase.h"


class Camera : public TransformationBase
{
	public:

	void AdjustCamRotationNoRoll(float x, float y);

	const DirectX::XMMATRIX& GetProjectionMatrix() const;
	const DirectX::XMMATRIX& GetViewMatrix() const;
	const DirectX::XMMATRIX GetViewProjMatrix() const;
	const DirectX::XMVECTOR& GetViewVector() const;

	virtual void UpdateMatrices() = 0;

	protected:
	DirectX::XMMATRIX projectionMatrix = DirectX::XMMatrixIdentity();
	DirectX::XMMATRIX viewMatrix = DirectX::XMMatrixIdentity();
};



class CameraPerspective : public Camera
{
	public:
	CameraPerspective();
	void SetProjectionValues(float FovAngleY, float AspectRatio, float NearZ, float FarZ);

	virtual void UpdateMatrices();

	private:

};



class CameraOrthographic : public Camera
{
	public:
	CameraOrthographic();

	void SetProjectionValues(float ViewLeft, float ViewRight, float ViewBottom, float ViewTop, float NearZ, float FarZ);
	virtual void UpdateMatrices();

	public:


};