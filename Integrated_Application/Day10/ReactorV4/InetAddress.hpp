#ifndef __InetAddress_H_
#define __InetAddress_H_

#include <my_header.h>
#include <string>
using namespace std;

namespace wd
{
class InetAddress
{
public:
    InetAddress(unsigned short port, const string &ip = "0.0.0.0");
    InetAddress(const struct sockaddr_in &);

    string ip() const;
    unsigned short port() const;
    
    struct sockaddr_in *getInetAddressPtr()
    {
        return &_addr;
    }

private:
    struct sockaddr_in _addr;
};









} // end of namespace wd 

#endif

