#ifndef __EventLoop_H_
#define __EventLoop_H_

#include "TcpConnection.hpp"
#include "MutexLock.hpp"
#include <sys/eventfd.h>
#include <my_header.h>
#include <vector>
#include <map>
#include <memory>
#include <functional>
using std::vector;
using std::map;
using std::shared_ptr;

namespace wd
{

class Acceptor; // 使用Acceptor的引用,前向声明即可

// 使用shared_ptr管理TcpConnection对象
using TcpConnectionPtr = shared_ptr<TcpConnection>;
// 使用TcpConnection的函数调用
using TcpConnectionCallback = std::function<void(TcpConnectionPtr)>;
// 回调函数
using Functor = function<void()>;

class EventLoop
{
public:
    EventLoop(Acceptor&);
    ~EventLoop();
    // 用loop封装整个事件循环的执行
    void loop();

    //用于改变标志位停止事件循环的执行
    void unloop(); // 要运行在不同的线程中
    
    // 把注册的函数对象转交给runInLoop函数
    void runInLoop(Functor &&cb);
    
    void setAllCallbacks(TcpConnectionCallback &&cb1,
                         TcpConnectionCallback &&cb2,
                         TcpConnectionCallback &&cb3)
    {
        _onConnection = std::move(cb1);
        _onMessage = std::move(cb2);
        _onClose = std::move(cb3);
    }
    

private:
    // waitEpollFd是对loop内部循环体的封装
    void waitEpollFd();
    // waitEpollFd内部要处理1.新连接
    void handleNewConnection();
    // waitEpollFd对已经建立好的连接的处理
    void handleMessage(int);

    // 创建epoll_create1的实例fd
    int createEpollFd();
    // 添加要监听的读事件
    void addEpollReadEvent(int);
    // 从监听的读事件中删除
    void delEpollReadEvent(int);

    // 创建eventfd
    int createEventfd();
    // 处理poll的读事件
    void handleReadEvent();
    // 修改内核计数值从而通知读事件的处理
    void notify();
    // 执行已经注册过的函数
    void doPendingFunctors();
private:
    // epoll_create1返回的实例fd
    int _epfd;
    // eventfd返回的事件通知fd
    // 用于线程间通知（如主线程通知 IO 线程执行任务）
    int _eventfd;

    // 新连接的接收器
    Acceptor &_acceptor;
    // 标志事件循环是否开启
    bool _isLooping;
    // 创建eventArray数组(vector)存储循环事件
    vector<struct epoll_event> _eventArr;
    // map中存储的是fd和TcpConnection指针对象
    map<int, TcpConnectionPtr> _conns_map;
    
    // 在EventLoop中使用TcpConnectionCallback进行传递
    TcpConnectionCallback _onConnection;
    TcpConnectionCallback _onMessage;
    TcpConnectionCallback _onClose;

    // 用vector存储等待执行的函数
    vector<Functor> _pengdingFunctors;
    // 利用互斥锁保证对_pengdingFunctors的互斥访问
    MutexLock _mutex;

};


} // end of namespace wd

#endif

