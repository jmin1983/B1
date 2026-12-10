//
// B1AMHSTransferCommand.h
//
// Library: B1SEM
// Package: AMHS
// Module:  B1SEM
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _B1SEM_AMHS_TRANSFER_COMMAND_H
#define _B1SEM_AMHS_TRANSFER_COMMAND_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

namespace BnD {
    //  TRANSFER of S2F49 (SEMI E153): COMMANDINFO {COMMANDID, PRIORITY}, TRANSFERINFO {CARRIERID, SOURCEPORT, DESTPORT}.
    struct B1AMHSTransferCommand {
        B1AMHSTransferCommand() : _commandID(), _priority(0), _carrierID(), _sourcePort(), _destPort() {}
        B1String _commandID;
        uint32 _priority;
        B1String _carrierID;
        B1String _sourcePort;
        B1String _destPort;
    };
}   //  !BnD

#endif  // !_B1SEM_AMHS_TRANSFER_COMMAND_H
