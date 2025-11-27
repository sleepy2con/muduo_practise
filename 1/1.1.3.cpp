#include <iostream>
#include <mutex>
class Counter
{
public:
    Counter(): value_(0)
    {
    }
    ~Counter() = default;
    Counter(const Counter &) = delete;
    Counter &operator=(const Counter &) = delete;
    int64_t value() const;
    int64_t getAndIncrease();
private:
    int64_t value_;
    mutable std::mutex mutex_;
};

int main()
{

    std::cout << "Hello, World!" << std::endl;
    return 0;
}

int64_t Counter::value() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    return value_;  // lock的析构会晚于返回对象的构造
}

int64_t Counter::getAndIncrease()
{
    std::lock_guard<std::mutex> lock(mutex_);
    ++value_;
    return value_;
}