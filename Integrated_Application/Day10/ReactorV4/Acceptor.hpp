#ifndef __Acceptor_H_
#define __Acceptor_H_

#include "InetAddress.hpp"
#include "Socket.hpp"
#include <my_header.h>

namespace wd
{

class Acceptor
{
public:
    Acceptor(unsigned short port, const string &ip = "0.0.0.0");
    
    void ready();
    int accept();
    
    int fd() const
    {
        return _sock.fd();
    }

private:
    void setReuseAddr(bool);
    void setReusePort(bool);
    void bind();
    void listen();

private:
    InetAddress _addr;
    // Socket对象不可复制
    Socket _sock; 
};

} // end of namespace wd

#endif

