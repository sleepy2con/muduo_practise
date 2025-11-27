#include "1.1.3Counter.h"

// 一个死锁示例
void swap(Counter&a, Counter&b)
{
    std::lock_guard<std::mutex> lock1(a.mutex_);
    std::lock_guard<std::mutex> lock2(b.mutex_);
    int64_t temp = a.value();
    a.value_ = b.value_;
    b.value_ = temp;
}