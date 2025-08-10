#include "Acceptor.hpp"

namespace wd
{

Acceptor::Acceptor(unsigned short port, const string &ip)
:_addr(port, ip)
,_sock()
{
}
   
// ready是对bind、listen、setReuseAddr和setReusePort的封装
void Acceptor::ready()
{
    setReuseAddr(true);
    setReusePort(true);
    bind();
    listen();
}
    
int Acceptor::accept()
{ 
    int net_fd = ::accept(_sock.fd(), nullptr, nullptr);
    if(net_fd < 0)
    {
        perror("accept");
    }
    return net_fd;

}

// 重用网络地址
void Acceptor::setReuseAddr(bool on)
{
    int value = on;
    int ret = setsockopt(_sock.fd(), 
                         SOL_SOCKET,
                         SO_REUSEADDR,
                         &value,
                         sizeof(value));
    if(ret < 0)
    {
        perror("setsockopt");
    }

}

void Acceptor::setReusePort(bool on)
{
    int value = on;
    int ret = setsockopt(_sock.fd(),
                         SOL_SOCKET,
                         SO_REUSEADDR,
                         &value,
                         sizeof(value));
    if(ret < 0)
    {
        perror("setsockopt");
    }

}
    
void Acceptor::bind()
{
    // 使用匿名空间访问linux下的bind函数
    int ret = ::bind(_sock.fd(), 
           (const struct sockaddr *)_addr.getInetAddressPtr(),
           sizeof(_addr));
    if(ret < 0)
    {
        perror("bind");
    }

}
    
void Acceptor::listen()
{
    int ret = ::listen(_sock.fd(), 10000);
    if(ret < 0)
    {
        perror("listen");
    }
}

} // end of namespace wd

