#include "MySQLClient.hpp"

namespace wd
{

MySQLClient::MySQLClient()
{
    MYSQL * pconn = mysql_init(&_conn);
    if(!pconn)
    {
        printf("mysqlclient init error\n");
    }
}

MySQLClient::~MySQLClient()
{
    // 关闭连接
    mysql_close(&_conn);
}

// 初始化MySQL结构体
void MySQLClient::init()
{
    mysql_init(&_conn);

}

// 数据库的连接
bool MySQLClient::connect(const string & host,
                    const string & user,
                    const string & passwd,
                    const string & db,
                    unsigned short port)
{
    MYSQL * pconn = mysql_real_connect(&_conn, host.c_str(), user.c_str(), passwd.c_str(), 
                                       db.c_str(), port, nullptr, 0);
    if(pconn == nullptr)
    {
        fprintf(stderr, "%s\n", mysql_error(&_conn));
        return false;
    }
    else 
    {
        return true;
    }
}

// 写操作封装(insert / update / delete)
bool MySQLClient::writeOperationQuery(const string & sql)
{
    int ret = mysql_real_query(&_conn, sql.c_str(), sql.size());
    if(ret != 0)
    {
        fprintf(stderr, "%d:%s\n", mysql_errno(&_conn), mysql_error(&_conn));
        return false;
    }
    printf("Query OK, %ld row(s) affected\n", mysql_affected_rows(&_conn));
    return true;
}

// 读操作封装(select)
vector<vector<string>> MySQLClient::readOperationQuery(const string &sql)
{
    /* printf("111\n"); */
    int ret = mysql_real_query(&_conn, sql.c_str(), sql.size());
    if(ret != 0)
    {
        fprintf(stderr, "%d:%s\n", mysql_errno(&_conn), mysql_error(&_conn));
        //return vector<vector<string>>();
        return {}; // 直接返回空向量,与上面这句等价
    }
    
    /* printf("222\n"); */
    // 设置存储查询结果的vector
    vector<vector<string>> queryRes;
    // 获取查询的结果集
    MYSQL_RES * result = mysql_store_result(&_conn);
    if(result == nullptr)
    {
        fprintf(stderr, "%d:%s\n", mysql_errno(&_conn), mysql_error(&_conn));
        //return vector<vector<string>>();
        return {};
    }

    // 有结果集的情况
    // 结果集的行数
    int rows = mysql_num_rows(result);
    // 虽然查询到了,但没内容
    if(rows == 0)
    {
        //return vector<vector<string>>();
        return {};
    }

    // 有内容的情况,先对存储结果的queryRes进行预留空间
    queryRes.reserve(rows + 1);
    // 结果集的列数
    int cols = mysql_num_fields(result);
    printf("(rows, cols):(%d:%d)\n", rows, cols);
    
    // 先存储所有的字段名
    MYSQL_FIELD * pArr = mysql_fetch_fields(result);
    vector<string> fields;
    if(pArr != nullptr)
    {
        for(int i = 0; i < cols; ++i)
        {
            fields.push_back(pArr[i].name);
        }
    }
    // 转移到容器中
    queryRes.push_back(std::move(fields)); // 字段名作为第一行

    // 存储每一行的数据(从第二行开始)
    MYSQL_ROW row;
    while((row = mysql_fetch_row(result)) != nullptr)
    {
        vector<string> temp;
        for(int i = 0; i < cols; ++i)
        {
            if(row[i] != NULL)
            {
                temp.push_back(row[i]);
            }
            else
            {
                temp.push_back(string());
            }
        }
        // 获取了一行数据后存储到结果集中
        queryRes.push_back(temp);
    }
    //printf("444\n");
    mysql_free_result(result);
    return queryRes;
}

// 对结果集进行打印操作
void MySQLClient::print(const vector<vector<string>> & res)
{
    printf("result set has %ld rows\n", res.size());
    for(auto &vec : res)
    {
        for(size_t i = 0; i < vec.size(); ++i)
        {
            // 用空格分隔字段,最后一个字段后直接换行
            if(i != vec.size() - 1)
            {
                printf("%s ", vec[i].c_str());
            }
            else 
            {
                printf("%s\n", vec[i].c_str());
            }
        }
    }
    printf("\n");
}



} // end of namespace wd

