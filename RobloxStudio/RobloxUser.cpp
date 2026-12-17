/**
 * RobloxUser.cpp
 * Copyright (c) 2013 ROBLOX Corp. All Rights Reserved.
 */

#include "stdafx.h"
#include "RobloxUser.h"

// Roblox headers
#include "rbx/Debug.h"

// Roblox Studio headers
#include "RobloxCookieJar.h"
#include "RobloxNetworkAccessManager.h"
#include "RobloxNetworkReply.h"
#include "RobloxSettings.h"
#include "AuthenticationHelper.h"
#include "RobloxMainWindow.h"
#include "UpdateUIManager.h"

#include "v8datamodel/Stats.h"
#include "v8xml/WebParser.h"

RobloxUser& RobloxUser::singleton()
{
    static RobloxUser user;
	return user;
}

RobloxUser::RobloxUser()
	: m_webKitUserId(-1)
	, m_webKitUserName("")
{
    connect(&AuthenticationHelper::Instance(), SIGNAL(authenticationChanged(bool)), this, SLOT(onAuthenticationChanged(bool)));
}

RobloxUser::~RobloxUser()
{
	m_webKitUserInfoQuery.get();
}

void RobloxUser::init()
{
	if (m_webKitUserId == -1)
		getWebkitUserInfo();
	if (m_webKitUserName.length() == 0)
		getWebkitUserInfo();
}

// Keep this user up to sync on auth changes
void RobloxUser::onAuthenticationChanged(bool)
{
	m_webKitUserId = -1;
	m_webKitUserName = "";
	getWebkitUserInfo();
}

void RobloxUser::currentUserReplied(RBX::HttpFuture future)
{
	try
	{
		std::string result = future.get();
		RBX::StandardOut::singleton()->printf(RBX::MESSAGE_WARNING, result.c_str());
		shared_ptr<const RBX::Reflection::ValueTable> v(new RBX::Reflection::ValueTable);
		RBX::WebParser::parseJSONTable(result, v);
		m_webKitUserId   = v->at("UserId").cast<int>();
		m_webKitUserName = v->at("Name").cast<std::string>();
	}
	catch (std::exception e)
	{
		RBX::StandardOut::singleton()->printf(RBX::MESSAGE_ERROR, e.what());
		m_webKitUserId = -1;
		m_webKitUserName = "";
	}

	// stupid fucking hacking because studio is a FAGGOT.
	RobloxMainWindow& mainWindow = UpdateUIManager::Instance().getMainWindow();
	mainWindow.updateUser(m_webKitUserName);
}

void RobloxUser::getWebkitUserInfo()
{
	std::string url(AuthenticationHelper::getLoggedInUserUrl().toStdString());
    m_webKitUserInfoQuery = RBX::HttpAsync::get(url).then(boost::bind(&RobloxUser::currentUserReplied, this, _1));
}

int RobloxUser::getUserId()
{
	if(m_webKitUserId == -1)
	{
		// make sure we are authenticated before querying user id		
		AuthenticationHelper::Instance().waitForHttpAuthentication();
		if (!m_webKitUserInfoQuery.valid())
			getWebkitUserInfo();		

		m_webKitUserInfoQuery.get();
	}

	return m_webKitUserId;
}

std::string RobloxUser::getUserName() {
	if (m_webKitUserName.length() == 0 || m_webKitUserName == "")
	{
		// make sure we are authenticated before querying user id		
		AuthenticationHelper::Instance().waitForHttpAuthentication();
		if (!m_webKitUserInfoQuery.valid())
			getWebkitUserInfo();		

		m_webKitUserInfoQuery.get();
	}

	return m_webKitUserName;
}