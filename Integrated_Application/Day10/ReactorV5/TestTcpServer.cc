#include "TcpServer.hpp"
#include "TcpConnection.hpp"
#include "ThreadPool.hpp"
#include <iostream>

using std::cout;
using std::endl;

class Mytask
{
public:
    Mytask(const string &msg, wd::TcpConnectionPtr conn)
    :_msg(msg)
    ,_conn(conn)
    {}

    // process成员函数的执行是在线程池中的某一工作线程中完成的
    void process()
    {
        cout << "Mytask::process is running" << endl;
        // decode
        // compute
        // encode
        string response = _msg;
        // send,发送消息的操作一定要给予一个工作线程来完成 
        //_conn->send(response);
        _conn->sendInLoop(response);
    }

private:
    string _msg;
    wd::TcpConnectionPtr _conn;
};

class EchoServer
{
public:
    EchoServer(unsigned short port, const string ip,
               int threadNum, int queSize)
    :_threadpool(threadNum, queSize)
    ,_server(port, ip)
    {
        printf("EchoServer()\n");
        using namespace std::placeholders;
        _server.setAllCallbacks(
                std::bind(&EchoServer::onConnection, this, _1),
                std::bind(&EchoServer::onMessage, this, _1),
                std::bind(&EchoServer::onClose, this, _1));
    }

    // 整个线程和服务的开启
    void start()
    {
        _threadpool.start();
        _server.start();
    }


    // 下面三个函数的传参只涉及到引用计数的增加,开销比较小
    void onConnection(wd::TcpConnectionPtr conn)
    {
        cout << conn->toString() << "has connected success" << endl;
    }

    void onMessage(wd::TcpConnectionPtr conn)
    {
        string msg = conn->receive();
        
        cout << "Received: " << msg << endl;
        // decode
        // compute // 业务逻辑处理时间不宜过长
        // encode
        
        Mytask task(msg, conn);
        _threadpool.addTask(std::bind(&Mytask::process, task));
        
        // 当计算线程处理完毕之后,再交给IO线程进行发送
        // 下面的操作不应该在计算线程中完成,应该通知IO线程,
        // 由IO线程最终完成数据的发送
        // 执行回显服务
        string response = msg;
        //conn->send(response);
        // 在事件循环中进行发送,这里仅作通知
        // 通知epoll进行处理
        conn->send(response);


    }

    void onClose(wd::TcpConnectionPtr conn)
    {
        cout << conn->toString() << "has closed.\n"; 
    } 

private:
    // 线程池和Reactor(TcpServer)可以直接作为组件进行使用
    wd::ThreadPool _threadpool;
    wd::TcpServer _server;

}; 

int main()
{
    EchoServer server(8080, "0.0.0.0", 4, 10);
    server.start();

    return 0;
}

