#pragma once


//For Input MANAGER - no pressed key translation, only FORWARD, JUMP, etc
enum ActionEventType : unsigned int
{
	INVALID = UINT32_MAX,

	JUMP = 0,
	FORWARD = 1,
	BACKWRD = 2,
	LEFT = 3,
	RIGHT = 4,
	
	LOOK_X = 6,
	LOOK_Y = 7,

	INTERACT = 8,
	CROUCH = 9,
	SPRINT = 10,

	NUM_ACTIONS,

};


//For Input ADAPTER - only input translation, no FORWARD, etc
struct ActionEvent
{
	ActionEvent() = default;
	ActionEvent(ActionEventType type) : type(type) { };

	ActionEventType type = { };
	bool consumed = false;
	unsigned int framesSurvived = 0;
	unsigned int maxFramesInQueue = 2;

};