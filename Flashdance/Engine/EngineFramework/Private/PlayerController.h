#pragma once

#include <Input\\Private\\InputManager.h>
#include <EngineFramework\\Private\\Camera.h>
#include <Physics\\Private\\RigidBody.h>


class PlayerController
{
	public:
	void Initialize();
	void Update(const InputState& input, float dt);
	RigidBody * const GetPhysicsComponent(); //Cannot be const, since returning a ptr to non-const object cannot promise that it won't change the object

	CameraPerspective camera = CameraPerspective();

	RigidBody physicsComponent; //TDOD: make private smh
};