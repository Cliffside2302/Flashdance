#pragma once



//Enables some class to listen to/mimic a Window's behaviour
//The class then implements its functions
class IWindowListener
{
	public:
	virtual void OnResize(unsigned int newX, unsigned int newY) = 0;
	virtual void OnCreate() = 0;
	virtual void OnMinimized() = 0;
};