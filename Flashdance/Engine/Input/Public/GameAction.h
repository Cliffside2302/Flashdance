#pragma once


enum Action : char
{
	INVALID = 0,

	FORWARD = 1,
	BACKWRD = 2,
	LEFT = 3,
	RIGHT = 4,

	JUMP = 5,
	
	LOOK_X = 6,
	LOOK_Y = 7,


	NUM_ACTIONS,

};