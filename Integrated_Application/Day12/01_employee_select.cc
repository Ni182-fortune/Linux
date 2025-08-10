#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// mysql客户端头文件
#include <mysql/mysql.h>

int main()
{
    // 1.初始化MySQL结构体
    MYSQL conn;
    MYSQL *pconn = mysql_init(&conn);

    // 2.连接数据库
    const char *host = "192.168.91.128";
    const char *user = "root";
    const char *passwd = "1234";
    const char *db = "3th";
    pconn = mysql_real_connect(&conn, host, user, passwd, db, 0, NULL, 0);
    if(pconn == nullptr)
    {
        fprintf(stderr, "%s\n", mysql_error(&conn));
        return EXIT_FAILURE;
    }

    // 3.执行查询操作
    const char * sql = "select * from employee";
    //易错点：sizeof(sql) 返回的是指针变量本身的大小
    int ret = mysql_real_query(pconn, sql, strlen(sql));
    if(ret != 0)
    {
        fprintf(stderr, "Error: %d, %s\n", mysql_errno(pconn), mysql_error(pconn));
        return EXIT_FAILURE;
    }
    
    // 4.获取查询的结果集
    MYSQL_RES *result = mysql_store_result(pconn);
    if(result != nullptr)
    {
        // 表示已经查询到了
        int cols = mysql_num_fields(result);
        int rows = mysql_num_rows(result);
        printf("result: (rows, cols):(%d, %d)\n", rows, cols);

        // 打印所有字段名
        MYSQL_FIELD *pArr = mysql_fetch_field(result);
        for(int i = 0; i < cols; ++i)
        {
            printf("%s\t", pArr[i].name);
        }
        printf("\n");

        // 打印所有的每一行数据
        MYSQL_ROW row;
        while((row = mysql_fetch_row(result)) != nullptr)
        {
            for(int i = 0; i < cols; ++i)
            {
                printf("%s\t", row[i]);
            }
            printf("\n");
        }

    }
    else
    {
        // 没有查询到
        printf("cannot find mysql_result\n");
    }

    // 5.释放结果集
    mysql_free_result(result);
    // 6.关闭连接
    mysql_close(pconn);


    return 0;
}

