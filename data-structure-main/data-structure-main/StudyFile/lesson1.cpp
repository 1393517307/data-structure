#include <iostream>

class Object
{
public:
    Object(int i)
    {
        std::cout << "Object(int i)" << std::endl;
    }
    ~Object()
    {
        std::cout << "~Object(int i)" << std::endl;
    }
    static void *operator new(std::size_t size)
    {
        void *ptr = malloc(size);
        printf("allocate bytes %ld,addr %p\n", size, ptr);
        return ptr;
    }

    static void operator delete(void *ptr)
    {
        printf("free adr %p\n", ptr);
        free(ptr);
    }
};

int main()
{
    Object *objPtr = new Object(2);
    // 1.ptr=malloc(xx); 申请内存
    // 2.ptr->T(); 调用构造
    delete (objPtr);
    // 3.ptr->~T(); 调用析构
    // 4.free(ptr); 释放内存
    auto p = new int;
    delete p;
}