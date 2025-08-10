#ifndef __MySQLClient_H_ 
#define __MySQLClient_H_

#include <stdio.h>
#include <stdlib.h>
#include <mysql/mysql.h>
#include <vector>
#include <string>

using std::vector;
using std::string;

namespace wd
{

class MySQLClient
{
public:
    MySQLClient();

    ~MySQLClient();

    // 初始化MYSQL结构体
    void init();

    // 连接数据库
    bool connect(const string & host,
                 const string & user,
                 const string & passwd,
                 const string & db,
                 unsigned short port);

    // 写操作封装(insert / update / delete)
    bool writeOperationQuery(const string & sql);

    // 读操作封装(select)
    vector<vector<string>> readOperationQuery(const string &sql);

    // 对结果集进行打印操作
    void print(const vector<vector<string>> & res);

private:
    MYSQL _conn;

};

} // end of namespace wd
#endif

