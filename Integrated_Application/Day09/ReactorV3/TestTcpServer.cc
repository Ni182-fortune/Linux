#include "TcpServer.hpp"

#include <iostream>
using std::cout;
using std::endl;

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
    // compute
    // encode
    
    // 执行回显服务
    string response = msg;
    conn->send(response);
}

void onClose(wd::TcpConnectionPtr conn)
{
    cout << conn->toString() << "has closed.\n"; 
} 

int main()
{
    cout << "TestTcpServer" << endl;
    wd::TcpServer server(8080);

    // 将函数注册过去了
    server.setAllCallbacks(onConnection,
                         onMessage,
                         onClose);
    // 开启事件循环
    server.start();

    return 0;
}

