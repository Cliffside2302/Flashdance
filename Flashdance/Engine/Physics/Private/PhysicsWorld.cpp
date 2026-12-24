#include "PhysicsWorld.h"

void PhysicsWorld::Initialize()
{

}

void PhysicsWorld::Update(float dt)
{
	for ( RigidBody* obj : objectCollection )
	{
		if ( obj->IsActive() )
		{
			ApplyGravity(obj, dt);
		}

	}
}

void PhysicsWorld::AddRigidBody(RigidBody* newObject)
{
	objectCollection.push_back(newObject);
}

void PhysicsWorld::Shutdown()
{

}

void PhysicsWorld::SetTickrate(float value)
{
	tickrate = value;
}

float PhysicsWorld::GetTickrate() const
{
	return tickrate;
}

void PhysicsWorld::SetSpeedModifier(float value)
{
	speedmodifier = value;
}

void PhysicsWorld::ApplyGravity(RigidBody* obj, float dt)
{
	obj->AdjustVelocity(0, gravity * speedmodifier * dt, 0.0f); //Real fall - integrate acceleration (grav)
	obj->AdjustPosition(DirectX::XMVectorScale(obj->GetVelocityVec(), dt * speedmodifier)); //Integrate the velocity


	if ( DirectX::XMVectorGetY(obj->GetPositionVec()) < 2.0f )
	{ // eye height
		obj->SetPosition(DirectX::XMVectorSetY(obj->GetPositionVec(), 2.0f));
		obj->SetVelocity(0.0f, 0.0f, 0.0f);
	}
}

