#ifndef __TcpConnection_H_
#define __TcpConnection_H_

#include "Socket.hpp"
#include "InetAddress.hpp"
#include "SocketIO.hpp"
#include <my_header.h>

#include <memory>
#include <functional>
using std::shared_ptr;
using std::function;

namespace wd
{

class EventLoop;
class TcpConnection;
using TcpConnectionPtr = shared_ptr<TcpConnection>;
// 利用function设置TcpConnection的回调函数
using TcpConnectionCallback = function<void(TcpConnectionPtr)>; 

// 要实现通过this指针获取本对象的shared_ptr的话,
// 必须继承辅助类enable_shared_from_this
class TcpConnection
: public std::enable_shared_from_this<TcpConnection>
{
public:
    TcpConnection(int fd, EventLoop *loop);
    ~TcpConnection();
    // 配置三个回调函数
    void setAllCallbacks(const TcpConnectionCallback && cb1,
                         const TcpConnectionCallback && cb2,
                         const TcpConnectionCallback && cb3)
    {
        // 要表达完整的移动语义,就需要使用std::move进行强转
        // 调用的是function(类)的移动赋值运算符函数
        _onConnection = cb1;
        _onMessage = cb2;
        _onClose = cb3;
    }

    // 接收信息
    string receive();
    // 发送信息
    void send(const string &msg);
    // 在事件循环中处理发送的函数
    // sendInLoop通过EventLoop的runInLoop确保在IO线程发送
    void sendInLoop(const string &msg);

    // 关闭读写端的函数
    void shutdown();
    // 判断TCP连接是否断开
    bool isClosed() const;
    // 打印连接信息的函数
    string toString() const;

    // 回调函数的调用问题的解决
    void handleNewConnectionCallback();
    void handleMessageCallback();
    void handleCloseCallback();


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
    // 保存一个EventLoop的对象或指针
    EventLoop *_loop;
    
    // 回调函数对象
    TcpConnectionCallback _onConnection;
    TcpConnectionCallback _onMessage;
    TcpConnectionCallback _onClose;

};

} // end of namespace wd


#endif

