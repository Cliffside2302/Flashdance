#include <Core\\Private\\Logger.h>

std::wstring Logger::outputFolder;
std::wstring Logger::currentFile;
std::wofstream Logger::ofStream;


int Logger::StartLogging()
{
	LPWSTR location = nullptr;
	//Get User's full Path to the Documents folder assigned by Windows
	SHGetKnownFolderPath(FOLDERID_Documents, KF_FLAG_DEFAULT, NULL, &location);

	std::wstring str(location);
	CoTaskMemFree(location);
	location = nullptr;

	Logger::outputFolder = str + L"\\DX12Logs";
	Logger::currentFile = outputFolder + L"\\" + Logger::CreateFileName();

	BOOL folderCreated = FALSE;
	BOOL fileOverwritten = FALSE;


	//If the Default save Folder does not exist and the save path did not get overwritten, create the default one
	if ( !std::filesystem::exists(Logger::outputFolder) )
	{
		std::filesystem::create_directories(Logger::outputFolder);
		folderCreated = TRUE;
	}

	//If a file with the same Name already exists, overwrite it
	if ( std::filesystem::exists(Logger::currentFile) )
	{
		std::filesystem::remove(Logger::currentFile);
		fileOverwritten = TRUE;
	}

	ofStream.open(Logger::currentFile, std::ios::app);

	if ( !ofStream.is_open() )
	{
		OutputDebugStringW(L"Error: Could not open Logger File\n");
	}

	Logger::Log(L"Started Logging.", TYPE_DEBUG, SYSTEM_LOGGER);

	if ( folderCreated )
	{
		Logger::Log(L"Created default path for logger output in Documents.", TYPE_DEBUG, SYSTEM_LOGGER);
	}

	if ( fileOverwritten )
	{
		Logger::Log(L"A log file from the same time already existed. It was overwritten.", TYPE_DEBUG, SYSTEM_LOGGER);
	}

	ofStream.close();

	return 1;
}

int Logger::StopLogging()
{
	if ( ofStream.is_open() )
	{
		ofStream.close();
	}

	Logger::Log(L"Stopped Logging.", TYPE_DEBUG, SYSTEM_LOGGER);

	return 1;
}


void Logger::SetOutputFolder(LPCWSTR loc)
{
	Logger::outputFolder = loc;

	if ( !std::filesystem::exists(Logger::outputFolder) )
	{
		std::filesystem::create_directory(Logger::outputFolder);
	}

	Logger::Logger::Log((std::wstring(L"Logger files now saving under \"") + loc + L"\".").c_str(), TYPE_DEBUG, SYSTEM_LOGGER);

}




int Logger::Log(const wchar_t* message, MsgType type, MsgSource loc)
{
	//open mode: append after each write
	if ( !ofStream.is_open() )
	{
		ofStream.open(Logger::currentFile, std::ios::app);
	}

	std::wstring where;
	std::wstring what;

	switch ( loc )
	{
	case SYSTEM_DEFAULT:
		where = L"DEBUG";
		break;
	case SYSTEM_LOGGER:
		where = L"LOGGER";
		break;
	case SYSTEM_RENDERER:
		where = L"RENDERER";
		break;
	default:
		where = L"DEBUG";
		break;
	}

	switch ( type )
	{
	case TYPE_ERROR:
		what = L"[ERROR]";
		break;
	case TYPE_WARNING:
		what = L"[WARNING]";
		break;
	case TYPE_DEBUG:
		what = L"[INFO]";
		break;
	default:
		what = L"[INFO]";
		break;
	}



	//Define widths for alignment in .log File
	int timestampWidth = 8;
	//this should be the max(letters of DEBUG_LOCATION)
	int logLocationWidth = 8;
	//this is the max(letters of DEBUG_TYPE) (+1 for )
	int logTypeWidth = 9;

	//Alignt text to the left
	ofStream << std::left;
	//Set a whitespace Fill value
	ofStream << std::setw(timestampWidth);
	//Print something and Then fill up the rest to the value set in std::setw with whitespaces
	ofStream << Logger::GetLogTime().c_str();
	ofStream << L" - ";
	ofStream << std::setw(logLocationWidth);
	ofStream << where;
	ofStream << L": ";
	ofStream << std::setw(logTypeWidth);
	ofStream << what;
	ofStream << ' ' << message;
	ofStream << '\n';

	ofStream.flush();

	return 1;
}

int Logger::LogDebug(const wchar_t* message, MsgSource loc)
{
	return Logger::Log(message, TYPE_DEBUG, loc);
}

int Logger::LogError(const wchar_t* message, MsgSource loc)
{
	return Logger::Log(message, TYPE_ERROR, loc);
}

int Logger::LogWarning(const wchar_t* message, MsgSource loc)
{
	return Logger::Log(message, TYPE_WARNING, loc);
}

std::wstring Logger::CreateFileName()
{
	std::wstring out;

	//Get Time to save log
	std::chrono::time_point current = std::chrono::system_clock::now();
	std::time_t time = std::chrono::system_clock::to_time_t(current);

	std::tm local_time;
	localtime_s(&local_time, &time);

	UINT year = local_time.tm_year + 1900;
	UINT month = local_time.tm_mon + 1;
	UINT day = local_time.tm_mday;
	UINT hours = local_time.tm_hour;
	UINT minutes = local_time.tm_min;

	std::wstring strYear = std::to_wstring(year);
	std::wstring strMonth;
	std::wstring strDay;
	std::wstring strHours;
	std::wstring strMinutes;

	if ( month < 10 )
	{
		strMonth = L"0" + std::to_wstring(month);
	}
	else
	{
		strMonth = std::to_wstring(month);
	}

	if ( day < 10 )
	{
		strDay = L"0" + std::to_wstring(day);
	}
	else
	{
		strDay = std::to_wstring(day);
	}

	if ( hours < 10 )
	{
		strHours = L"0" + std::to_wstring(hours);
	}
	else
	{
		strHours = std::to_wstring(hours);
	}

	if ( minutes < 10 )
	{
		strMinutes = L"0" + std::to_wstring(minutes);
	}
	else
	{
		strMinutes = std::to_wstring(minutes);
	}

	std::wstring fileName;
	fileName = L'[' + strDay + L'-' + strMonth + L'-' + strYear + L" - " + strHours + L'.' + strMinutes + L"].log";

	return fileName;
}

std::wstring Logger::GetLogTime()
{
	//Get Time to save log
	std::chrono::time_point current = std::chrono::system_clock::now();
	std::time_t time = std::chrono::system_clock::to_time_t(current);

	std::tm local_time;
	localtime_s(&local_time, &time);

	UINT hours = local_time.tm_hour;
	UINT minutes = local_time.tm_min;
	UINT seconds = local_time.tm_sec;

	std::wstring strHours = std::to_wstring(hours);
	std::wstring strMinutes = std::to_wstring(minutes);
	std::wstring strSeconds = std::to_wstring(seconds);

	if ( hours < 10 )
	{
		strHours = L"0" + std::to_wstring(hours);
	}
	if ( minutes < 10 )
	{
		strMinutes = L"0" + std::to_wstring(minutes);
	}
	if ( seconds < 10 )
	{
		strSeconds = L"0" + std::to_wstring(seconds);
	}



	std::wstring text = strHours + L':' + strMinutes + L':' + strSeconds;

	return text;
}

