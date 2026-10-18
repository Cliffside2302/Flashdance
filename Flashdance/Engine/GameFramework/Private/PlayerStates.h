#pragma once


#include <GameFramework\\Public\\IPlayerState.h>


class PlayerState : public IPlayerState
{
    public:
    virtual void OnEnter();
    virtual void OnExit();
    virtual void OnUpdate(float deltaTime);

    // Returns true if this state consumed the action.
    virtual bool OnGameAction(const Action& action);
};


class GroundedState : public PlayerState
{
    public:
    virtual void OnEnter() override;
    virtual void OnExit() override;
    virtual void OnUpdate(float deltaTime) override;

    // Returns true if this state consumed the action.
    virtual bool OnGameAction(const Action& action) override;
};

