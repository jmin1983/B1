//
// B1AMHSClientSession.cpp
//
// Library: B1SEM
// Package: AMHS
// Module:  B1SEM
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "B1SEM.h"
#include "B1AMHSClientSession.h"

#include <B1GEM/B1GEMDataManager.h>
#include <B1SECS2/B1SECS2DataManager.h>
#include <B1SECS2/B1SECS2DataTypes.h>

using namespace BnD;

B1AMHSClientSession::B1AMHSClientSession(B1ClientSocket* clientSocket, B1BaseClientSessionListener* listener)
    : B1GEMClientSession(clientSocket, listener)
{
}

void B1AMHSClientSession::onRecvMessageS1F4(const std::vector<uint8>& systemBytes, const std::vector<B1SECS2DataSV>& svs)
{
}

void B1AMHSClientSession::onRecvMessageS1F14(const std::vector<uint8>& systemBytes,
                                             const B1SECS2DataCOMMACK& commAck, const B1SECS2DataMDLN& mdln, const B1SECS2DataSOFTREV& softRev)
{
}

void B1AMHSClientSession::onRecvMessageS1F16(const std::vector<uint8>& systemBytes, const B1SECS2DataOFLACK& oflAck)
{
}

void B1AMHSClientSession::onRecvMessageS1F18(const std::vector<uint8>& systemBytes, const B1SECS2DataONLACK& onlAck)
{
}

void B1AMHSClientSession::onRecvMessageS2F32(const std::vector<uint8>& systemBytes, const B1SECS2DataTIACK& tiAck)
{
}

void B1AMHSClientSession::onRecvMessageS2F34(const std::vector<uint8>& systemBytes, const B1SECS2DataDRACK& drAck)
{
}

void B1AMHSClientSession::onRecvMessageS2F36(const std::vector<uint8>& systemBytes, const B1SECS2DataLRACK& lrAck)
{
}

void B1AMHSClientSession::onRecvMessageS2F38(const std::vector<uint8>& systemBytes, const B1SECS2DataERACK& erAck)
{
}

void B1AMHSClientSession::onRecvMessageS2F42(const std::vector<uint8>& systemBytes,
                                             const B1SECS2DataHCACK& hcAck, const std::map<B1SECS2DataCPNAME, B1SECS2DataCPACK>& cps)
{
}

void B1AMHSClientSession::onRecvMessageS2F50(const std::vector<uint8>& systemBytes,
                                             const B1SECS2DataHCACK& hcAck, const std::map<B1SECS2DataCPNAME, B1SECS2DataCEPACK>& cps)
{
}

void B1AMHSClientSession::onRecvMessageS5F1(bool wait, const std::vector<uint8>& systemBytes,
                                            const B1SECS2DataALCD& alcd, const B1SECS2DataALID& alid, const B1SECS2DataALTX& altx)
{
}

void B1AMHSClientSession::onRecvMessageS5F4(const std::vector<uint8>& systemBytes, const B1SECS2DataACKC5& ackc5)
{
}

void B1AMHSClientSession::onRecvMessageS6F11(bool wait, const std::vector<uint8>& systemBytes,
                                             const B1SECS2DataDATAID dataID, const B1SECS2DataCEID& ceID, const std::map<B1SECS2DataRPTID, std::vector<B1SECS2DataV> >& reportData)
{
    if (wait) {
        sendMessageS6F12(systemBytes, B1SECS2DataACKC6(gemDataManager()->newDataNumber(B1SECS2DataBase::INDEX_ACKC6, B1GEMDataACKC6::VALUE_ACCEPTED)));
    }
}

void B1AMHSClientSession::onRecvMessageS64F2(const std::vector<uint8>& systemBytes,
                                             const B1SECS2DataHCACK& hcAck, const std::map<B1SECS2DataCPNAME, B1SECS2DataCPACK>& cps)
{
}

void B1AMHSClientSession::onSelectCompleted()
{
    onAMHSSelectCompleted();
}

void B1AMHSClientSession::implOnConnect()
{
    onAMHSConnect();
}

void B1AMHSClientSession::implOnDisconnected(int32 reason)
{
    onAMHSDisconnected(reason);
}
