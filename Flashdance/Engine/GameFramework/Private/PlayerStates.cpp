#include "PlayerStates.h"

bool PlayerState::OnGameAction(const Action& action)
{
	// Top Layer has nothing to handle except maybe pause menu 
    return false;
}

bool GroundedState::OnGameAction(const Action& action)
{
	switch ( action )
	{
	case FORWARD:
		return true; //Handled;
	case BACKWRD:
		return true; //Handled;
	case LEFT:
		return true; //Handled;
	case RIGHT:
		return true; //Handled;
	case JUMP:
		return true; //Handled;

	default:
		break;
	}
    return false;
}
