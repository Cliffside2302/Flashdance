#include "PhysicsWorld.h"

float PhysicsWorld::accumulatedUpdateTime;

void PhysicsWorld::Initialize()
{
	physicsTimer.Start();
	accumulatedUpdateTime = 0.0f;
}

void PhysicsWorld::Update(float dt)
{
	//timestep for physics is the time between physics update instances
	float physicTarget = 1 / tickrate;
	float physicsTime = physicsTimer.GetSecondsElapsed();
	if ( physicsTime < physicTarget )
	{
		accumulatedUpdateTime += dt;
		return;
	}

	for ( RigidBody* obj : objectCollection )
	{
		if ( obj->IsActive() )
		{
			ApplyGravity(obj, accumulatedUpdateTime);
		}
	}
	physicsTimer.Restart();
	accumulatedUpdateTime = 0.0f;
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

