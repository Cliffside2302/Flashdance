#pragma once

#include <ShlObj_core.h>

#include <chrono>
#include <filesystem>
#include <fstream>
#include <string>

enum MsgSource : unsigned char
{
	SYSTEM_DEFAULT,
	SYSTEM_DEBUG = SYSTEM_DEFAULT,
	SYSTEM_LOGGER,
	SYSTEM_RENDERER,
	SYSTEM_PHYSICS,
	SYSTEM_CORE,
};

enum MsgType : unsigned char
{
	TYPE_ERROR = 0,
	TYPE_WARNING = 1,
	TYPE_DEBUG = 2,
};

// Singleton
class Logger
{
	public:
	static Logger& GetInstance() { static Logger z; return z; }

	static int StartLogging();
	static int StopLogging();

	static int LogError(const wchar_t* message, MsgSource loc); //Error that stop the app from running
	static int LogDebug(const wchar_t* message, MsgSource loc); //Information for the programmer
	static int LogWarning(const wchar_t* message, MsgSource loc); //Probably unintended behaviour

	static void SetOutputFolder(LPCWSTR loc);

	private:
	Logger() = default;
	Logger(const Logger&) = delete;

	static int Log(const wchar_t* message, MsgType type, MsgSource loc);

	static std::wofstream ofStream;

	// Read and/or Save the current working folder
	static std::wstring outputFolder;
	// Save the current Filename that you are logging to
	static std::wstring currentFile;

	static std::wstring CreateFileName();
	static std::wstring GetLogTime();
};
