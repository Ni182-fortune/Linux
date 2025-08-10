#include "MySQLClient.hpp"
#include <iostream>

int main() {
    // 1. 创建客户端对象
    wd::MySQLClient client;
    
    // 2. 初始化并连接数据库（修改为您的实际参数）
    client.init();
    client.connect("192.168.91.128", "root", "1234", "3th", 3306);
    
    // 3. 测试写操作
    client.writeOperationQuery("CREATE TABLE IF NOT EXISTS simple_test(id INT, name VARCHAR(20))");
    client.writeOperationQuery("INSERT INTO simple_test VALUES(1, 'Alice')");
    
    // 4. 测试读操作
    auto results = client.readOperationQuery("SELECT * FROM simple_test");
    
    // 5. 打印结果（最简单的验证方式）
    client.print(results);

    // 6. 清理（可选）
    client.writeOperationQuery("DROP TABLE simple_test");
    
    return 0;
}
