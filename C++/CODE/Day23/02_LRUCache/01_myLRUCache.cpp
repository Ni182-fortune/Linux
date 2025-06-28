#include <iostream>
#include <unordered_map> // 用于实现O(1)查找的哈希表
#include <list> // 用于维护双向链表的访问顺序

using std::cout;
using std::endl;
using std::pair; // 每个结点存储一个pair,包含key和value
using std::unordered_map;
using std::list;

class LRUCache{
public:
    // LRUCache的构造函数
    LRUCache(int capacity)
    :_capacity(capacity)
    {

    }

    // get()用于获取key对应的cache中的value
    int get(int key){
        auto it = key_to_node.find(key);
        //未找到key对应的value,说明不在cache中
        if(it == key_to_node.end()){
            return -1;
        } else {
            // 说明已经找到key_to_node中key值对应的value(cache的迭代器)
            // 需要更新cache中结点的位置
            auto node_it = it->second;
            // 更新cache中结点的位置
            cache.splice(cache.begin(), cache, node_it);
            // 返回cache中的value
            return node_it->second; 
        }
    }
    
    // 插入或更新key-value
    void put(int key, int value){
        // 先判断key是否存在于key_to_node中
        auto it = key_to_node.find(key);
        
        if(it != key_to_node.end()){
            // key值已存在,更新value值
            auto node_it = it->second;
            node_it->second = value;
            // 更新完value值后需要将其结点移动到cache头部
            cache.splice(cache.begin(), cache, node_it);
            return;
        
        } else {
            // key值不存在,需要插入新结点
            // 在插入之前需要判断cache是否已满
            // list中并没有capacity函数,所以我们需要借助私有数据成员_capacity
            if(cache.size() == _capacity){
                // cache已满,需要删除cache最后一个结点
                // 但在执行上述行为之前,我们需要把key_to_node中的key-value删掉
                // 1.获取cache尾部结点对应的key值
                int key_to_remove = cache.back().first; 
                // 2.从哈希表中删除这个key的映射
                key_to_node.erase(key_to_remove);
                // 3.从cache中删除尾部结点
                cache.pop_back();
            }
            // 插入新key-value需要构建结点
            // 且新插入节点的位置一定是cache头部
            cache.emplace_front(key, value);
            // 然后更新key_to_node中的键值对
            key_to_node[key] = cache.begin();
        }  

    }

private:
    size_t _capacity; // 缓存容量

    // int型的key(value的唯一标识，用于快速定位)和int型的value(结点实际存储的值)
    list<pair<int, int>> cache; 

    // 哈希表: 建立从key到链表结点位置的映射
    unordered_map<int, list<pair<int, int>>::iterator> key_to_node;
    // key是int类型, value是list类型的迭代器,指向cache的结点
    

};

void test(){
#if 0
    LRUCache cache(2); // 容量为2的缓存
    
    cache.put(1, 1);   // 缓存: {1=1}
    cache.put(2, 2);   // 缓存: {1=1, 2=2}
    cout << cache.get(1) << endl; // 返回1，缓存: {2=2, 1=1}
    cache.put(3, 3);   // 淘汰2，缓存: {1=1, 3=3}
    cout << cache.get(2) << endl; // 返回-1
    cache.put(4, 4);   // 淘汰1，缓存: {3=3, 4=4}
    cout << cache.get(1) << endl; // 返回-1
    cout << cache.get(3) << endl; // 返回3
    cout << cache.get(4) << endl; // 返回4
#endif
    
    LRUCache LRU_cache(2);
    LRU_cache.put(1, 1);
    LRU_cache.put(2, 2);
    cout << LRU_cache.get(1) << endl;
    LRU_cache.put(3, 3);
    cout << LRU_cache.get(2) << endl;
    LRU_cache.put(4, 4);
    cout << LRU_cache.get(1) << endl;
    cout << LRU_cache.get(3) << endl;
    cout << LRU_cache.get(4) << endl;


}

int main()
{
    test();
    return 0;
}

