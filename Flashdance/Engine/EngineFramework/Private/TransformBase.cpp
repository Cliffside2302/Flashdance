#include <EngineFramework\\Private\\TransformBase.h>

const DirectX::XMVECTOR TransformationBase::GLOBAL_X = DirectX::XMVectorSet(1.0f, 0.0f, 0.0f, 0.0f);
const DirectX::XMVECTOR TransformationBase::GLOBAL_Y = DirectX::XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f);
const DirectX::XMVECTOR TransformationBase::GLOBAL_Z = DirectX::XMVectorSet(0.0f, 0.0f, 1.0f, 0.0f);


void TransformationBase::SetPosition(const DirectX::XMFLOAT3& position)
{
    this->pos = position;
    this->posVec = DirectX::XMLoadFloat3(&this->pos);

    this->UpdateMatrices();
}

void TransformationBase::SetPosition(const DirectX::XMVECTOR& pos)
{
    this->posVec = pos;
    DirectX::XMStoreFloat3(&this->pos, this->posVec);

    this->UpdateMatrices();
}

void TransformationBase::SetPosition(float x, float y, float z)
{
    this->pos = DirectX::XMFLOAT3(x, y, z);
    this->posVec = DirectX::XMLoadFloat3(&this->pos);

    this->UpdateMatrices();
}

void TransformationBase::AdjustPosition(float x, float y, float z)
{
    this->pos.x += x;
    this->pos.y += y;
    this->pos.z += z;
    this->posVec = DirectX::XMLoadFloat3(&this->pos);

    this->UpdateMatrices();
}

void TransformationBase::AdjustPosition(const DirectX::XMFLOAT3 position)
{
    this->pos.x += position.x;
    this->pos.y += position.y;
    this->pos.z += position.z;
    this->posVec = DirectX::XMLoadFloat3(&this->pos);

    this->UpdateMatrices();
}

void TransformationBase::AdjustPosition(const DirectX::XMVECTOR& in)
{
    using namespace DirectX;

    posVec += in;
    DirectX::XMStoreFloat3(&this->pos, this->posVec);

    this->UpdateMatrices();
}

void TransformationBase::AdjustPositionLocal(float x, float y, float z)
{
    using namespace DirectX;
    this->UpdateLocalTransforms();

    this->posVec += x * this->localX + y * this->localY + z * this->localZ;
    DirectX::XMStoreFloat3(&this->pos, this->posVec);

    this->UpdateMatrices();
}

void TransformationBase::AdjustPositionLocal(const DirectX::XMFLOAT3 dpos)
{
    this->AdjustPositionLocal(dpos.x, dpos.y, dpos.z);
}

void TransformationBase::AdjustPositionLocal(const DirectX::XMVECTOR & dpos)
{
    DirectX::XMFLOAT3 d;
    DirectX::XMStoreFloat3(&d, dpos);
    AdjustPositionLocal(d.x, d.y, d.z);
}

void TransformationBase::SetRotation(const DirectX::XMVECTOR& rotQuaternion)
{
    this->quatRot = rotQuaternion;

    this->UpdateMatrices();
}

void TransformationBase::SetRotation(float xPitch, float yYaw, float zRoll)
{
    DirectX::XMMATRIX rotMatrix = DirectX::XMMatrixRotationRollPitchYaw(xPitch, yYaw, zRoll);
    DirectX::XMVECTOR newQuatRot = DirectX::XMQuaternionRotationMatrix(rotMatrix);

    this->quatRot = newQuatRot;

    this->UpdateMatrices();
}

void TransformationBase::AdjustRotation(float xPitch, float yYaw, float zRoll)
{
    DirectX::XMMATRIX rotMatrix = DirectX::XMMatrixRotationRollPitchYaw(xPitch, yYaw, zRoll);
    DirectX::XMVECTOR newQuatRot = DirectX::XMQuaternionRotationMatrix(rotMatrix);

    DirectX::XMQuaternionNormalize(newQuatRot);

    this->quatRot = DirectX::XMQuaternionMultiply(this->quatRot, newQuatRot);

    this->UpdateMatrices();
}

void TransformationBase::AdjustRotationLocal(float xPitch, float yYaw, float zRoll)
{
    this->UpdateLocalTransforms();

    DirectX::XMMATRIX rotX = DirectX::XMMatrixRotationAxis(this->localX, xPitch);
    DirectX::XMMATRIX rotY = DirectX::XMMatrixRotationAxis(this->localY, yYaw);
    DirectX::XMMATRIX rotZ = DirectX::XMMatrixRotationAxis(this->localZ, zRoll);


    DirectX::XMVECTOR newQuatRot = DirectX::XMQuaternionRotationMatrix(rotX * rotY * rotZ);

    DirectX::XMQuaternionNormalize(newQuatRot); //NOTE: VERY IMPORTANT TO NORMALIZE QUATS BEFORE ROTATING

    this->quatRot = DirectX::XMQuaternionMultiply(this->quatRot, newQuatRot);

    this->UpdateMatrices();
}

void TransformationBase::SetScale(float x, float y, float z)
{
    this->scale = DirectX::XMFLOAT3(x, y, z);
    this->scaleVec = DirectX::XMLoadFloat3(&this->scale);

    this->UpdateMatrices();
}

void TransformationBase::AdjustScale(float x, float y, float z)
{
    this->scale.x += x;
    this->scale.y += y;
    this->scale.z += z;
    this->scaleVec = DirectX::XMLoadFloat3(&this->scale);

    this->UpdateMatrices();
}

void TransformationBase::AdjustScaleLocal(float x, float y, float z)
{


}

const DirectX::XMFLOAT3& TransformationBase::GetPosition() const
{
    return this->pos;
}

const DirectX::XMVECTOR& TransformationBase::GetPositionVec() const
{
    return this->posVec;
}

const DirectX::XMVECTOR& TransformationBase::GetRotation() const
{
    return this->quatRot;
}

const DirectX::XMMATRIX TransformationBase::GetRotationMatrix() const
{
    const DirectX::XMMATRIX result = DirectX::XMMatrixRotationQuaternion(this->quatRot);
    return result;
}

void TransformationBase::UpdateLocalTransforms()
{
    DirectX::XMMATRIX rotMatrix = DirectX::XMMatrixRotationQuaternion(this->quatRot);

    this->localX = DirectX::XMVector3TransformNormal(this->GLOBAL_X, rotMatrix);
    this->localY = DirectX::XMVector3TransformNormal(this->GLOBAL_Y, rotMatrix);
    this->localZ = DirectX::XMVector3TransformNormal(this->GLOBAL_Z, rotMatrix);

}

const DirectX::XMVECTOR TransformationBase::GetRotationQuat() const
{
    return this->quatRot;
}

const DirectX::XMVECTOR TransformationBase::GetScaleVec() const
{
    return this->scaleVec;
}
