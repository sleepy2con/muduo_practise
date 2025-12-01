#include <memory>
#include <mutex>

class Foo;
std::shared_ptr<Foo> globalFooPtr;

void doit(const std::shared_ptr<Foo> &fooPtr);

void read()
{
    std::shared_ptr<Foo> localFooPtr;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        localFooPtr = globalFooPtr;
    }
    doit(localFooPtr);
}
void write()
{
    std::shared_ptr<Foo> newFooPtr = std::make_shared<Foo>();
    std::shared_ptr<Foo> _tempDeletePtr = nullptr;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        _tempDeletePtr = globalFooPtr;
        globalFooPtr = newFooPtr; // question:这里可能会销毁globalFooPtr原来指向的对象，尝试将销毁行为移出临近区
    }
    _tempDeletePtr = nullptr; // 提前销毁
    doit(newFooPtr);
}
