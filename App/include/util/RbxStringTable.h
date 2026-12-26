#pragma once

#define STRING_BY_ID(id) (getStringById(id))

#ifdef _WIN32
__declspec(noinline) const char* getStringById(int id);
#elif __APPLE__ || __ANDROID__ || __linux__
__attribute__((noinline))  const char* getStringById(int id);
#else
#error Unsupported Platform.
#endif

enum StringIDs {
	EnableToCreateNewThread = 0, //Unable to create new thread
	HasGamePassLuaWarning = 1, //Game passes can only be queried by a Script running on a ANORRL game server
};