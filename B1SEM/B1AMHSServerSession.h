//
// B1AMHSServerSession.h
//
// Library: B1SEM
// Package: AMHS
// Module:  B1SEM
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _B1SEM_AMHS_SERVER_SESSION_H
#define _B1SEM_AMHS_SERVER_SESSION_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <B1GEM/B1GEMServerSession.h>

namespace BnD {
    class B1AMHSServer;
    class B1AMHSServerSession : public B1GEMServerSession {
    public:
        B1AMHSServerSession(B1ServerSocket* serverSocket, B1BaseServerSessionListener* listener, uint16 secs2SessionID, B1AMHSServer* owner,
                            uint32 timeoutT3, uint32 timeoutT6, uint32 timeoutT7, uint32 timeoutT8, uint32 timeoutLinkTest);
    protected:
        void onRecvMessageS2F41(uint16 sessionID, bool wait, const std::vector<uint8>& systemBytes,
                                const B1SECS2DataRCMD& rcmd, const std::map<B1SECS2DataCPNAME, B1SECS2DataCPVAL>& cps) override;
        void onRecvMessageS2F49(uint16 sessionID, bool wait, const std::vector<uint8>& systemBytes,
                                const B1SECS2DataDATAID& dataID, const B1SECS2DataRCMD& rcmd, const std::map<B1SECS2DataCPNAME, B1SECS2DataCEPVAL>& cps) override;
    protected:
        B1AMHSServer* owner() const;
    };
}   //  !BnD

#endif  // !_B1SEM_AMHS_SERVER_SESSION_H
