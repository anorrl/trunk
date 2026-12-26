#include "util/RbxStringTable.h"

static const char *stringsTable[] = 
	{
		"Unable to create new thread", //EnableToCreateNewThread
		"Game passes can only be queried by a Script running on a ANORRL game server", //HasGamePassLuaWarning
	};

const char* getStringById(int id)
{
	volatile int realId = id+1;
	realId -= 1;
	return stringsTable[realId];
}
