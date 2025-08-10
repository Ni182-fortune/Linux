#ifndef __SocketIO_H_
#define __SocketIO_H_

#include <my_header.h>
#include <errno.h>
namespace wd
{

class SocketIO
{
public:
    SocketIO(int fd);
    // 读指定字节数的数据
    int readn(char *buf, int len);
    // 发送指定字节数的数据
    int sendn(const char *buf, int len);
    
    // 读一行数据(以'\n'或者最大字节数为分隔符的数据)
    int readline(char *buf, int maxlen);

    int recvPeek(char *buf, int maxlen) const;

private:
    int _fd;
};

} // end of namespace wd

#endif

