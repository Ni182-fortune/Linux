#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// mysql的客户端头文件
#include <mysql/mysql.h>

int main()
{
    // 1.初始化MYSQL结构体
    MYSQL conn;
    MYSQL * pconn = mysql_init(&conn);
    printf("&conn: %p, pconn: %p\n", &conn, pconn);

    // 2.连接数据库
    const char * host = "192.168.91.128";
    const char * user = "root";
    const char * passwd = "1234";
    const char * db = "3th";
    // 数据库连接错误返回NULL
    pconn = mysql_real_connect(&conn, host, user, passwd, db, 0, NULL, 0);
    if(!pconn)
    {
        fprintf(stderr, "%s\n", mysql_error(&conn));
        return EXIT_FAILURE;
    }
    
    // 3.执行查询,读操作(执行成功返回0,失败返回非0)
    const char * sql = "select * from student";
    int ret = mysql_real_query(pconn, sql, strlen(sql));
    if(ret != 0)
    {
        fprintf(stderr, "ERROR %d: %s\n", 
                mysql_errno(pconn),
                mysql_error(pconn));
        return EXIT_FAILURE;
    }

    // 4.获取查询的结果集,未查询到返回NULL
    MYSQL_RES * result = mysql_store_result(pconn);
    if(result)
    {
        // 查询到了的情况,读取其行列
        int cols = mysql_num_fields(result);
        int rows = mysql_num_rows(result);
        // 打印一下能够读到的行列信息
        printf("result: (rows, cols): (%d, %d)\n", rows, cols);

        // 打印所有的字段名
        MYSQL_FIELD * pArr = mysql_fetch_fields(result);
        for(int i = 0; i < cols; ++i)
        {
            printf("%s     ", pArr[i].name);
        }
        printf("\n");

        // 打印每一行的数据
        MYSQL_ROW row;
        // 若获取的每一行数据都不为空时继续遍历打印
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
        // 未查询到的情况
        printf("can not find mysql_result\n");
    }
    
    // 5.释放结果集
    mysql_free_result(result);
    // 6.关闭连接
    mysql_close(pconn);

    return 0;
}

