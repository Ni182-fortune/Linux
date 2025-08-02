#ifndef __TcpConnection_H_
#define __TcpConnection_H_

#include "Socket.hpp"
#include "InetAddress.hpp"
#include "SocketIO.hpp"
#include <my_header.h>

namespace wd
{

class TcpConnection
{
public:
    TcpConnection(int fd);
    string receive();
    void send(const string &msg);
    void shutdown();
    bool isClosed() const;
    string toString() const;
private:
    InetAddress getLocalAddress();
    InetAddress getPeerAddress();

private:
    // 获取网络套接字
    Socket _sock;
    // 处理接收和发送的对象
    SocketIO _sockIO;
    // 获取本地网络地址
    InetAddress _localAddr;
    // 获取对端网络地址
    InetAddress _peerAddr;

    
};

} // end of namespace wd


#endif

