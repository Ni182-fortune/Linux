#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// mysql的客户端头文件
#include <mysql/mysql.h>

int main()
{
    // 1.初始化MYSQL结构体
    MYSQL conn;
    MYSQL *pconn = mysql_init(&conn);
    printf("&conn: %p, pconn: %p\n\n", &conn, pconn);

    // 2.链接数据库
    const char * host = "192.168.91.128";
    const char * user = "root";
    const char * passwd = "1234";
    const char * db = "3th";
    pconn = mysql_real_connect(&conn, host, user, passwd, db, 0, NULL, 0);
    if(!pconn)
    {
        // 连接失败
        fprintf(stderr, "%s\n", mysql_error(&conn));
        return EXIT_FAILURE;
    }

    // 3.执行查询,读操作
    const char * sql = "select * from student";
    printf("execute 1st query\n");
    int ret = mysql_real_query(pconn, sql, strlen(sql));
    if(ret != 0)
    {
        fprintf(stderr, "ERROR %d: %s\n",
                mysql_errno(pconn),
                mysql_error(pconn));
        return EXIT_FAILURE;
    }

// 第一次查询操作还没查询完立马开始第二次查询
#if 0
    printf("execute 2nd query\n");
    ret = mysql_real_query(pconn, sql, sizeof(sql));
    if(ret != 0)
    {
        fprintf(stderr, "ERROR %d: %s\n",
                mysql_errno(pconn),
                mysql_error(pconn));
        return EXIT_FAILURE;
    }
#endif

    // 4.获取查询的结果集
    MYSQL_RES * result = mysql_use_result(pconn);
    // 未获取到会返回NULL
    if(result)
    {
        // 查询到的情况
        int cols = mysql_num_fields(result);
        int rows = mysql_num_rows(result);
        // 打印结果集行列信息
        printf("result: (rows, cols):(%d, %d)", rows, cols);
        
        // 打印所有字段名
        MYSQL_FIELD * pArr = mysql_fetch_fields(result);
        for(int i = 0; i < cols; ++i)
        {
            printf("%s\t", pArr[i].name);
        }
        printf("\n");

        // 打印每一行数据
        MYSQL_ROW row;
        // 只有真正调用了mysql_fetch_row之后才会真正的获取数据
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
        // 未查询到
        printf("can not find mysql_result\n");
    }

    //5. 释放结果集
    mysql_free_result(result);
    //6.关闭连接
    mysql_close(pconn);
    return 0;
}

