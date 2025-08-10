#ifndef __TcpServer_H_
#define __TcpServer_H_

#include "Acceptor.hpp"
#include "EventLoop.hpp"
#include "TcpConnection.hpp"

namespace wd
{
// 解决了Acceptor和EventLoop创建对象时比较分散的问题
// 组合得到Tcp的服务器
class TcpServer
{
public:
    TcpServer(unsigned short port, const string &ip = "0.0.0.0")
    :_acceptor(port, ip)
    ,_loop(_acceptor)
    {}

    // 三个函数对象的注册
    void setAllCallbacks(TcpConnectionCallback &&cb1,
                         TcpConnectionCallback &&cb2,
                         TcpConnectionCallback &&cb3)
    {
        _loop.setAllCallbacks(std::move(cb1),
                              std::move(cb2),
                              std::move(cb3));

    }
    
    // 服务器运行起来
    void start()
    {
        _acceptor.ready();
        _loop.loop();
    }
    
    // 停止服务器
    void stop()
    {
        _loop.unloop();
    }

private:
    Acceptor _acceptor;
    EventLoop _loop;

};

} // end of namespace wd

#endif

