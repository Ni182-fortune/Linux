#include "Acceptor.hpp"
#include "TcpConnection.hpp"
#include <iostream>
using std::cout;
using std::endl;

int main()
{
    wd::Acceptor acceptor(8080);
    acceptor.ready();

    // 获取用于通信的fd,此时两个类之间产生依赖关系
    wd::TcpConnection conn(acceptor.accept());
    cout << conn.toString() << "has connected\n";

    string msg = conn.receive();

    cout << "recv msg: " << msg << endl;

    conn.send(msg);
    return 0;
}

