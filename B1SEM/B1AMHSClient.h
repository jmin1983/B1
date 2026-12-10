//
// B1AMHSClient.h
//
// Library: B1SEM
// Package: AMHS
// Module:  B1SEM
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _B1SEM_AMHS_CLIENT_H
#define _B1SEM_AMHS_CLIENT_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <B1GEM/B1GEMClient.h>

namespace BnD {
    class B1AMHSClient : public B1GEMClient {
    public:
        B1AMHSClient();
        virtual ~B1AMHSClient();
    public:
        bool requestOnline(uint16 deviceID);
    };
}   //  !BnD

#endif  // !_B1SEM_AMHS_CLIENT_H
