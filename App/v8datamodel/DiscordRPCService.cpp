#include "stdafx.h"

#include "v8datamodel/DiscordRPCService.h"
#include "private.h"

#ifndef RBX_RCC_SECURITY
#include "util/DiscordHandler.h"
#endif

DYNAMIC_FASTSTRINGVARIABLE(DiscordRPCStudioID, "")
DYNAMIC_FASTSTRINGVARIABLE(DiscordRPCClientID, "")

namespace RBX
{
	const char* const sDiscordRPCService = "DiscordRPCService";

	static Reflection::BoundFuncDesc<DiscordRPCService, void(std::string)> func_setState(&DiscordRPCService::setState, "SetState", "state", Security::None);
	static Reflection::BoundFuncDesc<DiscordRPCService, std::string()> func_getState(&DiscordRPCService::getState, "GetState", Security::None);

	static Reflection::BoundFuncDesc<DiscordRPCService, void(std::string)> func_setDetails(&DiscordRPCService::setDetails, "SetDetails", "details", Security::None);
	static Reflection::BoundFuncDesc<DiscordRPCService, std::string()> func_getDetails(&DiscordRPCService::getDetails, "GetDetails", Security::None);

	DiscordRPCService::DiscordRPCService()
		:Super()
	{

#ifndef RBX_RCC_SECURITY
#ifdef ARL_STUDIO_BUILD
		DiscordHandler::Initialise(DFString::DiscordRPCStudioID.c_str());
#else
		DiscordHandler::Initialise(DFString::DiscordRPCClientID.c_str());
#endif
#endif
		this->setName(sDiscordRPCService);
	}

	void DiscordRPCService::setState(std::string value) {
		if (state != value) {
			state = value;
#ifndef RBX_RCC_SECURITY
			DiscordHandler::SetState(state);
#endif
		}
	}

	void DiscordRPCService::setDetails(std::string value) {
		if (details != value) {
			details = value;
#ifndef RBX_RCC_SECURITY
			DiscordHandler::SetDetails(details);
#endif
		}
	}
}