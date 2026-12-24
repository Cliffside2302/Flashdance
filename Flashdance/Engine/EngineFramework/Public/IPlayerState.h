#pragma once


#include <Input\\Public\\InputEvent.h>



class IPlayerState
{
    public:
    virtual ~IPlayerState() = default;

    virtual void OnEnter() = 0;
    virtual void OnExit() = 0;
    virtual void OnUpdate(float deltaTime) = 0;

    // Returns true if this state consumed the action.
    virtual bool OnGameAction(const Action& action) = 0;
};