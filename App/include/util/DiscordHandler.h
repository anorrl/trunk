#pragma once

#include <string>

#if !defined(RBX_RCC_SECURITY)
#include "discord_rpc.h"
#endif

namespace RBX {
	class DiscordHandler {
		static bool initialized;
		static std::string state;
		static std::string details;
	public:
		static void SetDetails(std::string details);
		static void SetState(std::string state);
		static void Initialise(const char* applicationID);
		static void UpdateActivity();
		static void Shutdown();
	};
}