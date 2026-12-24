 #include "PlayerController.h"

void PlayerController::Initialize()
{
	camera.SetPosition(0.0f, 10.0f, 0.0f); //Middle of the floor
	camera.SetProjectionValues(103, 1920.0f / 1080.0f, 0.1f, 1000.0f);

	//Camera and physics calculation need to be on the same spot logically
	physicsComponent.SetPosition(0.0f, 10.0f, 0.0f);

	this->camera.SetRotation(0.0f, 0.0f, 0.0f);
}


void PlayerController::Update(const InputState& input, float dt)
{
	float lookSens = 0.1f;
	this->physicsComponent.AdjustPositionLocal(input.moveX * dt, input.moveY * dt, input.moveZ * dt);
	this->camera.AdjustCamRotationNoRoll(input.lookPitchDelta * lookSens *dt, input.lookYawDelta * lookSens *dt);

	this->camera.SetPosition(physicsComponent.GetPositionVec());
	this->physicsComponent.SetRotation(camera.GetRotation());
}

RigidBody* const PlayerController::GetPhysicsComponent()
{
	return &physicsComponent;
}
