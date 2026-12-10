//
// B1AMHSClient.cpp
//
// Library: B1SEM
// Package: AMHS
// Module:  B1SEM
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "B1SEM.h"
#include "B1AMHSClient.h"
#include "B1AMHSClientSession.h"

#include <B1Network/B1BaseSessionManager.h>
#include <B1Network/B1NetworkTypeConverter.h>

using namespace BnD;

B1AMHSClient::B1AMHSClient()
    : B1GEMClient()
{
}

B1AMHSClient::~B1AMHSClient()
{
}

bool B1AMHSClient::requestOnline(uint16 deviceID)
{
    return sendMessageS1F13(deviceID);
}
