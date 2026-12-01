//
// B1Acceptor.h
//
// Library: B1Network
// Package: B1Network
// Module:  B1Network
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _B1NETWORK_ACCEPTOR_H
#define _B1NETWORK_ACCEPTOR_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <B1Base/B1Lock.h>

#include <atomic>

namespace boost {
    namespace system {
        class error_code;
    };
};

namespace BnD {
    class B1AcceptorListener;
    class B1BaseSocket;
    class B1IOContext;
    class B1ServerSocket;
    class B1Acceptor : public std::enable_shared_from_this<B1Acceptor> {   //  an accept handler can outlive finalize(). see accept().
    public:
        B1Acceptor(const B1IOContext* context);
        virtual ~B1Acceptor();
    protected:
        enum CONSTS {
            CONSTS_ACCEPT_RETRY_INTERVAL = 1000,
        };
    private:
        const B1IOContext* _context;
    protected:
        std::shared_ptr<boost::asio::ip::tcp::acceptor> _acceptor;
        std::shared_ptr<boost::asio::steady_timer> _retryTimer;
        std::atomic<bool> _closed;
        B1RecursiveLock _listenerLock;     //  recursive: finalize() can be called in a listener callback(io thread).
        B1AcceptorListener* _listener;
    private:
        void acceptComplete(std::shared_ptr<B1ServerSocket> serverSocket, const boost::system::error_code& error);
        void acceptLater();
    protected:
        void accept();
    public:
        bool initialize(uint16 port, B1AcceptorListener* listener);
        void finalize();
    };
}   //  !BnD

#endif  // !_B1NETWORK_ACCEPTOR_H
