#include <Core\\Private\\Timer.h>

bool Timer::Start( ) {
	if ( !isRunning ) {
		this->isRunning = true;
		this->start = std::chrono::high_resolution_clock::now( );
		return true;
	}

	return false;
}

bool Timer::Stop( ) {
	if ( isRunning ) {
		this->isRunning = false;
		this->stop = std::chrono::high_resolution_clock::now( );
		return true;
	}

	return false;
}

void Timer::Restart( ) {
	this->start = std::chrono::high_resolution_clock::now( );
}



float Timer::GetMillisecondsElapsed( ) const {
	std::chrono::duration<float, std::milli> duration = { };

	if ( isRunning ) {
		duration = ( std::chrono::high_resolution_clock::now( ) - start );
	}
	else {
		 duration = ( stop - start );
	}

	return duration.count( );
}

float Timer::RestartAndGetMilliseconds( ) {
	std::chrono::duration<float, std::milli> duration = { };

	if ( isRunning ) {
		duration = ( std::chrono::high_resolution_clock::now( ) - start );
		this->Restart( );
	}
	else {
		duration = ( stop - start );
		this->Restart( );
	}

	return duration.count( );
}

Timer::operator bool const( ) {
	return this->isRunning;
}

float Timer::GetNanosecondsElapsed() const
{
	std::chrono::duration<float, std::nano> duration;

	if ( isRunning ) {
		duration = std::chrono::high_resolution_clock::now() - start;
	}
	else {
		duration = stop - start;
	}
	return duration.count();
}

float Timer::RestartAndGetNanoseconds() {
	std::chrono::duration<float, std::nano> duration = { };

	if ( isRunning ) {
		duration = (std::chrono::high_resolution_clock::now() - start);
		this->Restart();
	}
	else {
		duration = (stop - start);
		this->Restart();
	}

	return duration.count();
}

float Timer::GetSecondsElapsed() const
{
	std::chrono::duration<float> duration = { };

	if ( isRunning )
	{
		duration = (std::chrono::high_resolution_clock::now() - start);
	}
	else
	{
		duration = (stop - start);
	}

	return duration.count();
}


float Timer::RestartAndGetSeconds()
{
	std::chrono::duration<float> duration = { };

	if ( isRunning )
	{
		duration = (std::chrono::high_resolution_clock::now() - start);
		this->Restart();
	}
	else
	{
		duration = (stop - start);
		this->Restart();
	}

	return duration.count();
}
