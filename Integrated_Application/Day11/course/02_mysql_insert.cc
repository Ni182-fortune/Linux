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
    printf("&conn: %p, pconn: %p\n", &conn, pconn);  
    
    // 2.连接数据库
    const char * host = "192.168.91.128";
    const char * user = "root";
    const char * passwd = "1234";
    const char * db = "3th";
    pconn = mysql_real_connect(&conn, host, user, passwd, db, 0, NULL, 0);
    // 连接失败时的处理
    if(!pconn)
    {
        // 此处使用&conn的原因是此时pconn为NULL
        fprintf(stderr, "%s\n", mysql_error(&conn));
        return EXIT_FAILURE;
    }

    // 3.执行查询
    const char * sql = "insert into student(id, name, birth, chinese, math, english)"
        "values(7, 'beisuosi', '2008-08-08', 66, 77, 88)";
    int ret = mysql_real_query(pconn, sql, strlen(sql));
    // 查询失败的处理
    if(ret != 0)
    {
        // 后面的错误判断pconn和&conn都可以用,它俩是相等的
        fprintf(stderr, "ERROR %d: %s\n", mysql_errno(pconn),
                mysql_error(pconn));
        return EXIT_FAILURE;
    }
    
    // 4.写操作成功
    printf("QUERY OK, %ld row affected.\n", mysql_affected_rows(pconn));

    // 5.关闭连接
    mysql_close(pconn);
    return 0;
}

