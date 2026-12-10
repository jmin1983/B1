//
// B1AMHSServerSession.cpp
//
// Library: B1SEM
// Package: AMHS
// Module:  B1SEM
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "B1SEM.h"
#include "B1AMHSServerSession.h"
#include "B1AMHSServer.h"
#include "B1AMHSTransferCommand.h"

#include <B1GEM/B1GEMDataManager.h>
#include <B1SECS2/B1SECS2Data.h>
#include <B1SECS2/B1SECS2DataManager.h>
#include <B1SECS2/B1SECS2DataTypes.h>

#include <cstdlib>

using namespace BnD;

namespace {
    //  CEPVAL of {L:2 CPNAME CEPVAL} items: the list headers are skipped and the rest are name and value pairs.
    void readNamedValues(const B1SECS2DataCEPVAL& cepVal, std::map<B1String, B1String>* values)
    {
        std::vector<const B1SECS2Data*> items;
        if (cepVal->isFormatList() != true) {
            items.push_back(cepVal.get());
        }
        for (const auto& element : cepVal._list) {
            if (element->isFormatList() != true) {
                items.push_back(element.get());
            }
        }
        for (size_t i = 0; i + 1 < items.size(); i += 2) {
            B1String name, value;
            if (B1GEMDataManager::toText(items[i], &name) && B1GEMDataManager::toText(items[i + 1], &value)) {
                (*values)[std::move(name)] = std::move(value);
            }
        }
    }
}

B1AMHSServerSession::B1AMHSServerSession(B1ServerSocket* serverSocket, B1BaseServerSessionListener* listener, uint16 secs2SessionID, B1AMHSServer* owner,
                                         uint32 timeoutT3, uint32 timeoutT6, uint32 timeoutT7, uint32 timeoutT8, uint32 timeoutLinkTest)
    : B1GEMServerSession(serverSocket, listener, secs2SessionID, owner, timeoutT3, timeoutT6, timeoutT7, timeoutT8, timeoutLinkTest)
{
}

B1AMHSServer* B1AMHSServerSession::owner() const
{
    return static_cast<B1AMHSServer*>(B1GEMServerSession::owner());
}

void B1AMHSServerSession::onRecvMessageS2F41(uint16 sessionID, bool wait, const std::vector<uint8>& systemBytes,
                                             const B1SECS2DataRCMD& rcmd, const std::map<B1SECS2DataCPNAME, B1SECS2DataCPVAL>& cps)
{
    B1String command;
    B1GEMDataHCACK::VALUE hcAck = B1GEMDataHCACK::VALUE_COMMAND_DOES_NOT_EXIST;
    if (B1GEMDataManager::toText(rcmd.get(), &command)) {
        hcAck = owner()->onHostRemoteCommand(command);
    }
    writeLog("S2F41: rcmd[%s], hcack[%d]", command.cString(), hcAck);
    if (wait) {
        sendMessageS2F42(sessionID, systemBytes, owner()->toHCACK(hcAck),
                         std::map<B1SECS2DataCPNAME, B1SECS2DataCPACK>());
    }
}

void B1AMHSServerSession::onRecvMessageS2F49(uint16 sessionID, bool wait, const std::vector<uint8>& systemBytes,
                                             const B1SECS2DataDATAID& dataID, const B1SECS2DataRCMD& rcmd, const std::map<B1SECS2DataCPNAME, B1SECS2DataCEPVAL>& cps)
{
    B1String command;
    B1GEMDataHCACK::VALUE hcAck = B1GEMDataHCACK::VALUE_COMMAND_DOES_NOT_EXIST;
    if (B1GEMDataManager::toText(rcmd.get(), &command) && command == "TRANSFER") {
        std::map<B1String, B1String> values;
        for (const auto& cp : cps) {
            readNamedValues(cp.second, &values);
        }
        B1AMHSTransferCommand transfer;
        transfer._commandID = values["COMMANDID"].copy();
        transfer._priority = values["PRIORITY"].isEmpty() ? 0 : static_cast<uint32>(atoi(values["PRIORITY"].cString()));
        transfer._carrierID = values["CARRIERID"].copy();
        transfer._sourcePort = values["SOURCEPORT"].copy();
        transfer._destPort = values["DESTPORT"].copy();
        hcAck = owner()->onHostTransferCommand(transfer);
        writeLog("S2F49 TRANSFER: command_id[%s], priority[%u], carrier_id[%s], source_port[%s], dest_port[%s], hcack[%d]",
                 transfer._commandID.cString(), transfer._priority, transfer._carrierID.cString(), transfer._sourcePort.cString(), transfer._destPort.cString(), hcAck);
    }
    else {
        writeLog("S2F49: unsupported rcmd[%s]", command.cString());
    }
    if (wait) {
        sendMessageS2F50(sessionID, systemBytes, owner()->toHCACK(hcAck),
                         std::map<B1SECS2DataCPNAME, B1SECS2DataCEPACK>());
    }
}
