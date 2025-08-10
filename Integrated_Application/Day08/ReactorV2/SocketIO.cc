#include "SocketIO.hpp"

#include <errno.h>

namespace wd
{

SocketIO::SocketIO(int fd)
:_fd(fd)
{
}
    
// 读指定字节数的数据
int SocketIO::readn(char *buf, int len)
{
    int left = len;
    char *pbuf = buf;
    while(left > 0)
    {
        int ret = recv(_fd, pbuf, left, 0);
        if(ret == -1 && errno == EINTR)
        {
            // 被中断打断,重新执行一遍
            continue;
        }
        else if(ret == -1)
        {
            // 此时出现异常,直接返回-1
            perror("recv");
            return ret;
        }
        else if(ret == 0)
        {
            // 读取结束,返回读取到的字节数
            return len - left;
        }
        else 
        {
            // ret > 0 的情况
            left -= ret;
            pbuf += ret;
        }

    }
    // 最后全部读完
    return len;
}

// 发送指定字节数的数据
int SocketIO::sendn(const char *buf, int len)
{
    int left = len;
    const char *pbuf = buf;
    while(left > 0)
    {
        int ret = send(_fd, pbuf, left, 0);
        if(ret < 0)
        {
            perror("send");
            return ret;
        }
        else
        {
            // ret > 0 的情况
            left -= ret;
            pbuf += ret;
        }
    }
    return len;
}
    
// 读一行数据(以'\n'或者最大字节数为分隔符的数据)
int SocketIO::readline(char *buf, int maxlen)
{
    int left = maxlen - 1;
    char *pbuf = buf;
    int total = 0; // 表示读取的总的字节数
    while(left > 0)
    {
        int ret = recvPeek(pbuf, left);
        // 查找'\n'
        for(int i = 0; i < ret; ++i)
        {
            // 找到了'\n'
            if(pbuf[i] == '\n')
            {
                // 表示包含'\n'的字节数
                int sz = i + 1;
                ret = readn(pbuf, sz);
                total += ret;
                pbuf[i] = '\0';
                return total;
            }
        }
        // 这一次没有找到'\n',从内核缓冲区中移走
        ret = readn(pbuf, ret);
        left -= ret;
        pbuf += ret;
        total += ret;
    }
    // 直到遍历到最大上限也没找到'\n'
    buf[maxlen - 1] = '\0';
    return maxlen - 1;

}

int SocketIO::recvPeek(char *buf, int maxlen) const
{
    int ret = 0;
    do
    {
        // 只拷贝,不会删除内核接收缓冲区数据
        ret = recv(_fd, buf, maxlen, MSG_PEEK);

    }while(ret == -1 && errno == EINTR); // 发生错误继续循环
    if(ret < 0)
    {
        perror("recv");
    }
    return ret;
}

} // end of namespace wd

