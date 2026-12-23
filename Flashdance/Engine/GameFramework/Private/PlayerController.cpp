#include "PlayerController.h"

void PlayerController::Initialize()
{
	camera.SetPosition(0.0f, 2.0f, 0.0f); //Middle of the floor
	camera.SetProjectionValues(103, 1920.0f / 1080.0f, 0.1f, 100.0f);

	this->camera.SetRotation(0.0f, 0.0f, 0.0f);
}


void PlayerController::Update(const InputState& input, float dt)
{
	this->camera.AdjustPosition(input.moveX * dt, input.moveY * dt, input.moveZ * dt);
	this->camera.AdjustCamRotationNoRoll(input.lookPitchDelta * 0.001f, input.lookYawDelta * 0.001f);
	this->camera.UpdateMatrices();
}
