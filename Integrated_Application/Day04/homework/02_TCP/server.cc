#include <my_header.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <iostream>

using namespace std;

int main()
{
    // 1.创建socket套接字
    int listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    ERROR_CHECK(listen_fd, -1, "socket");

    // 2.调用bind函数绑定服务器IP和端口
    struct sockaddr_in serveraddr;
    // 先将sockaddr_in中的数据清空
    memset(&serveraddr, 0, sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(8080);
    serveraddr.sin_addr.s_addr = inet_addr("192.168.91.128"); 

    int ret = bind(listen_fd, (const struct sockaddr *)&serveraddr, sizeof(serveraddr));
    ERROR_CHECK(ret, -1, "bind");
    
    // 3.监听指定端口和IP
    int ret2 = listen(listen_fd, 1);
    ERROR_CHECK(ret2, -1, "listen");
    cout << "server is listening\n";

    // 4.接收客户端的请求
    int netfd = accept(listen_fd, NULL, NULL);
    cout << "111, netfd\n";
    ERROR_CHECK(netfd, -1, "accept");
    
    while(1)
    {
        // 5.与客户端进行通信
        char buf[1024] = "\0";
        recv(netfd, buf, sizeof(buf), 0);
        cout << "recv from client: " << buf << endl;
        cout << "服务端回消息：";
        cin >> buf;
        send(netfd, buf, strlen(buf), 0);
        memset(buf, 0, sizeof(buf));


    }
    
    close(listen_fd);
    close(netfd);
    return 0;
}

