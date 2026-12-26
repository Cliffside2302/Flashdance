#pragma once

#include <chrono>

class Timer {
public:
	bool Start( );
	bool Stop( );
	void Restart( );
	float GetSecondsElapsed() const;
	float GetMillisecondsElapsed( ) const;
	float GetNanosecondsElapsed( ) const;
	float RestartAndGetMilliseconds( );
	float RestartAndGetNanoseconds( );
	float RestartAndGetSeconds( );
	operator bool const( );

private:
	std::chrono::time_point<std::chrono::high_resolution_clock> start;
	std::chrono::time_point<std::chrono::high_resolution_clock> stop;
	bool isRunning = false;
};
