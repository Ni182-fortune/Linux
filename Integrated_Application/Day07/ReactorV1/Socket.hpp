#ifndef __Socket_H_
#define __Socket_H_

#include "Noncopyable.hpp"
#include <my_header.h>

namespace wd
{

class Socket
    :private Noncopyable
{

public:
    Socket();
    explicit Socket(int);
    ~Socket();

    int fd() const
    {
        return _fd;
    }
    
    void shutdownWrite();

private:
    int _fd;
};

} // end of namespace wd

#endif

