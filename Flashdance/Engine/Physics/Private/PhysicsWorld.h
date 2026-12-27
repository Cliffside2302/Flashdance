#pragma once

#include <vector>

#include <Physics\\Private\\RigidBody.h>
#include <Core\\Private\\Timer.h>


//Responsible for updating the physics objects each iteration.
//Keeps a non-owning reference to each object it needs to update
class PhysicsWorld
{
	public:
	void Initialize();
	void Update(float timestep);
	void AddRigidBody(RigidBody* newObject);
	void Shutdown();

	void SetTickrate(float value);
	float GetTickrate() const;
	void SetSpeedModifier(float value);


	private:
	Timer physicsTimer = { };
	float gravity = -9.81f;
	float speedmodifier = 1.0f; //Modifier for the physics time itself
	float tickrate = 20.0f; //How many times per second the Physics update
	void ApplyGravity(RigidBody* newObject, float timestep);
	static float accumulatedUpdateTime;

	std::vector<RigidBody*> objectCollection;
};

