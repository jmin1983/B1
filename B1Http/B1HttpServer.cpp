//
// B1HttpServer.cpp
//
// Library: B1Http
// Package: Http
// Module:  B1Http
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "B1Http.h"
#include "B1HttpServer.h"
#include "B1HttpMessage.h"
#include "B1HttpServerSession.h"
#include "B1HttpServerSessionManager.h"
#include "B1WebSocketServerSession.h"

#include <B1Network/B1BaseSessionManager.h>
#include <B1Network/B1NetworkTypeConverter.h>
#include <B1Network/B1ServerSocket.h>

using namespace BnD;

B1HttpServer::B1HttpServer(B1String&& contentsRootPath)
    : B1BaseServer()
    , _contentsRootPath(contentsRootPath)
{
}

B1WebSocketServerSession* B1HttpServer::createWebSocketServerSession(B1ServerSocket* serverSocket)
{
    return new B1WebSocketServerSession(serverSocket, this);
}

void B1HttpServer::onHttpServerSessionUpgradeRequested(B1ServerSocket* serverSocket, const B1HttpServerMessage& httpMessage)
{
    auto baseSocket = B1NetworkTypeConverter::toBaseSocket(serverSocket);
    auto baseSession = sessionManager()->getBaseSession(baseSocket);

    //  called in the read handler of the http session(io thread).
    //  finalizeSession() detaches the http session from the socket, and releasing baseSession at the end of this function destroys the http session itself(with its readWriteImpl).
    //  callers(B1HttpServerSession::onReadComplete(), B1HttpServerReadWriteImpl::implOnReadComplete(), B1BaseReadWriteImpl::readComplete()) must not access their members after this returns.
    //  httpMessage refers to the member of the readWriteImpl. copy it before finalizeSession().
    auto httpMessageMoved = std::move(httpMessage);
    baseSession->finalizeSession();

    std::shared_ptr<B1WebSocketServerSession> session(createWebSocketServerSession(serverSocket));
    if (session->initializeSession() != true) {
        B1LOG("initialize session failed -> disconnect: peerAddress[%s], localPort:[%d]", serverSocket->peerAddress().cString(), serverSocket->localPort());
        disconnect(serverSocket);
        assert(false);
        return;
    }
    session->acceptWebSocket(httpMessageMoved);
    if (sessionManager()->modifySession(B1NetworkTypeConverter::toBaseSocket(serverSocket), session) != true) {
        B1LOG("modify session failed -> disconnect: peerAddress[%s], localPort:[%d]", serverSocket->peerAddress().cString(), serverSocket->localPort());
        disconnect(serverSocket);
        assert(false);
    }
}

auto B1HttpServer::createSessionManager() -> std::shared_ptr<B1BaseSessionManager>
{
    return std::make_shared<B1HttpServerSessionManager>();
}

B1BaseServerSession* B1HttpServer::createSession(B1ServerSocket* serverSocket)
{
    return new B1HttpServerSession(serverSocket, this, this, _contentsRootPath);
}

bool B1HttpServer::implInitialize(int32 port)
{
    if (port < 1 || port > UINT16_MAX) {
        return false;
    }
    if (startup() != true) {
        return false;
    }
    if (accept(static_cast<uint16>(port)) != true) {
        return false;
    }
    return true;
}

void B1HttpServer::implFinalize()
{
    close();
    shutdown();
}

auto B1HttpServer::allWebSocketSessions() const -> std::map<int32, std::shared_ptr<B1BaseSession> >
{
    return static_cast<B1HttpServerSessionManager*>(sessionManager())->webSocketSessions();
}

auto B1HttpServer::webSocketSessionByHandleID(int32 handleID) const -> std::shared_ptr<B1BaseSession>
{
    return static_cast<B1HttpServerSessionManager*>(sessionManager())->webSocketSessionByHandleID(handleID);
}

bool B1HttpServer::initialize(int32 port)
{
    return implInitialize(port);
}

void B1HttpServer::finalize()
{
    implFinalize();
}
