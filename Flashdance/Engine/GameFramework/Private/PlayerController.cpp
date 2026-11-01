#include "PlayerController.h"

void PlayerController::Initialize()
{
	camera.SetPosition(0.0f, 0.0f, -100.0f);
	camera.SetProjectionValues(103, 1920.0f / 1080.0f, 0.1f, 1000.0f);

	this->camera.SetRotation(0.0f, 0.0f, 0.0f);
}



void PlayerController::Update(const InputState& input, float dt)
{

	this->camera.AdjustPosition(input.moveX, input.moveY, input.moveZ);
	this->camera.UpdateMatrices();

}
