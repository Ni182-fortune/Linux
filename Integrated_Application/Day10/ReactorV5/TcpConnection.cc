#include "TcpConnection.hpp"
#include "EventLoop.hpp"
#include <sstream>

namespace wd
{

TcpConnection::TcpConnection(int fd, EventLoop *loop)
:_sock(fd)
,_sockIO(fd)
,_localAddr(getLocalAddress())
,_peerAddr(getPeerAddress())
,_loop(loop)
{

}

TcpConnection::~TcpConnection()
{
    printf("~TcpConnection()\n");
}

string TcpConnection::receive()
{
    // 在栈上设置64KB空间
    char buf[65536] = {0};
    // 直接读一行
    int ret = _sockIO.readline(buf, sizeof(buf));
    //设置第二个参数ret,是为了防止字符串内容中间有'\0'
    return string(buf, ret);

}
    
void TcpConnection::send(const string &msg)
{
    // 先判断要发送的字节数是否大于0
    if(msg.size() > 0)
    {
        _sockIO.sendn(msg.c_str(), msg.size());
    }

}

void TcpConnection::sendInLoop(const string &msg)
{
    if(_loop)
    {
        // 绑定TcpConnection的send函数并打包
        _loop->runInLoop(std::bind(&TcpConnection::send, this, msg));
    }
}

void TcpConnection::shutdown()
{
    _sock.shutdownWrite();
}
    
// 判断一个连接是否断开了
bool TcpConnection::isClosed() const
{
    char buf[20] = {0};
    // 根据recvPeek中ret的返回值进行判断,为0的话就表示没有读到,也就意味着断开了
    return _sockIO.recvPeek(buf, sizeof(buf)) == 0;
}
    
string TcpConnection::toString() const
{
    std::ostringstream oss;
    oss << "tcp: [" << _localAddr.ip() << ":" << _localAddr.port()
        << " --> " << _peerAddr.ip() << ":" << _peerAddr.port() << "]\n";
    return oss.str();
}

// 三个回调函数的调用处理
void TcpConnection::handleNewConnectionCallback()
{
    // 有值的情况下去调用
    if(_onConnection)
    {
        // 在成员函数的内部获取本对象的智能指针shared_ptr
        // 要通过this指针获取本对象的shared_ptr
        // enable_shared_from_this类中有成员函数shared_from_this    
        _onConnection(shared_from_this());
    }

}

void TcpConnection::handleMessageCallback()
{
    if(_onMessage)
    {
        _onMessage(shared_from_this());
    }
}
    
void TcpConnection::handleCloseCallback()
{
    if(_onClose)
    {
        _onClose(shared_from_this());
    }

}

InetAddress TcpConnection::getLocalAddress()
{
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    socklen_t len = sizeof(addr);
    int ret = getsockname(_sock.fd(), (struct sockaddr*)&addr, &len);
    if(ret < 0)
    {
        perror("getsokename");
    }
    return InetAddress(addr);

}

InetAddress TcpConnection::getPeerAddress()
{
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    socklen_t len = sizeof(addr);
    int ret = getpeername(_sock.fd(), (struct sockaddr*)&addr, &len);
    if(ret < 0)
    {
        perror("getpeername");
    }
    return InetAddress(addr);
}
    

} // end of namespace wd
