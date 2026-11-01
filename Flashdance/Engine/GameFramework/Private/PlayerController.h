#pragma once

#include <Input\\Private\\InputManager.h>
#include <GameFramework\\Private\\Camera.h>


class PlayerController
{
	public:
	void Initialize();
	void Update(const InputState& input, float dt);


	CameraPerspective camera = CameraPerspective();
	private:
};