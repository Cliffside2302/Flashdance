#include <EngineFramework\\Private\\Camera.h>


const DirectX::XMMATRIX& Camera::GetProjectionMatrix() const {
	return this->projectionMatrix;
}

const DirectX::XMMATRIX& Camera::GetViewMatrix() const {
	return this->viewMatrix;
}

const DirectX::XMMATRIX Camera::GetViewProjMatrix() const
{
	//DirectXMath uses row-major matrices, row vectors, and pre-multiplication
	//so view * projection is the correct order for transforming a row vector from world/view space toward clip space
	return viewMatrix * projectionMatrix;
}

const DirectX::XMVECTOR& Camera::GetViewVector() const
{
	return this->localZ;
}


void Camera::AdjustCamRotationNoRoll(float x, float y)
{
	DirectX::XMVECTOR qX = DirectX::XMQuaternionRotationAxis(this->localX, x);
	DirectX::XMVECTOR qY = DirectX::XMQuaternionRotationAxis(GLOBAL_Y, y);

	DirectX::XMMATRIX rotX = DirectX::XMMatrixRotationQuaternion(qX);
	DirectX::XMMATRIX rotY = DirectX::XMMatrixRotationQuaternion(qY);

	DirectX::XMVECTOR newQuatRot = DirectX::XMQuaternionRotationMatrix(rotX * rotY);

	this->quatRot = DirectX::XMQuaternionMultiply(this->quatRot, newQuatRot);

	this->UpdateLocalTransforms();
	this->UpdateMatrices();

}


CameraOrthographic::CameraOrthographic()
{
	this->pos = { 0, 0, 0 };
}


void CameraOrthographic::SetProjectionValues(float ViewLeft, float ViewX, float ViewBottom, float ViewTop, float NearZ, float FarZ)
{

	this->projectionMatrix = DirectX::XMMatrixOrthographicOffCenterLH(ViewLeft, ViewX, ViewBottom, ViewTop, NearZ, FarZ);

	this->UpdateMatrices();
}

void CameraOrthographic::UpdateMatrices()
{

	//same effect is achieved when you change the projection values ( project dirrerent area of the viewport)
	//this->projectionMatrix = DirectX::XMMatrixOrthographicOffCenterLH( -540+pos.x, 540+pos.x, -360+pos.y, 360+pos.y,  0.1f, 100.0f );

	//Use View Matrix for simplicity
	this->viewMatrix = DirectX::XMMatrixTranslation(-pos.x, -pos.y, -pos.z);
}


CameraPerspective::CameraPerspective()
{
	this->SetPosition(0.0f, 0.0f, 0.0f);
};

void CameraPerspective::SetProjectionValues(float fovDegrees, float AspectRatio, float NearZ, float FarZ)
{
	float fovRadians = (fovDegrees / 180.0f) * DirectX::XM_PI;
	this->projectionMatrix = DirectX::XMMatrixPerspectiveFovLH(fovRadians, AspectRatio, NearZ, FarZ);

	this->UpdateMatrices();
}



void CameraPerspective::UpdateMatrices()
{
	using namespace DirectX;

	//Camera Looks into Z direction
	DirectX::XMVECTOR viewVector = this->localZ;
	DirectX::XMVECTOR focusPos = this->posVec + viewVector;
	//Allows Roll
	DirectX::XMVECTOR YVector = this->localY;

	this->viewMatrix = DirectX::XMMatrixLookAtLH(this->posVec, focusPos, YVector);

	this->UpdateLocalTransforms();
}
