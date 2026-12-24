#pragma once

#include <chrono>

class Timer {
public:
	bool Start( );
	bool Stop( );
	void Restart( );
	float GetSecondsElapsed() const;
	double GetMillisecondsElapsed( ) const;
	double GetNanosecondsElapsed( ) const;
	double RestartAndGetMilliseconds( );
	double RestartAndGetNanoseconds( );
	float RestartAndGetSeconds( );
	operator bool const( );

private:
	std::chrono::time_point<std::chrono::high_resolution_clock> start;
	std::chrono::time_point<std::chrono::high_resolution_clock> stop;
	bool isRunning = false;
};
