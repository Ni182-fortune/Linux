#include <my_header.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <iostream>

using namespace std;

int main()
{
    // 客户端创建socket套接字
    int client_fd = socket(AF_INET, SOCK_STREAM, 0);
    ERROR_CHECK(client_fd, -1, "socket");

    // 2.连接服务器
    struct sockaddr_in clientaddr;
    memset(&clientaddr, 0 , sizeof(clientaddr));
    clientaddr.sin_family = AF_INET;
    clientaddr.sin_port  = htons(8080);
    clientaddr.sin_addr.s_addr = inet_addr("192.168.91.128");

    int ret = connect(client_fd, (const struct sockaddr *)&clientaddr, sizeof(clientaddr));
    ERROR_CHECK(ret, -1, "connect");
    cout << "client has connect" << endl;

    while(1)
    {
        // 3.与客户端进行通信
        char buf[1024] = "\0";
        cout << "客户端发消息：";
        cin >> buf;
        send(client_fd, buf, strlen(buf), 0);
        memset(buf, 0, sizeof(buf));

        recv(client_fd, buf, sizeof(buf), 0);
        cout << "recv from client: " << buf << endl;

    }
    
    close(client_fd);
    return 0;
}

