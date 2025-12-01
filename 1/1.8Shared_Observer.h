#include <memory>
#include <vector>
#include <mutex>

// not 100% thread safe
class Observer
{
public:
    explicit Observer() = default;
    Observer(const Observer &) = delete;
    Observer &operator=(const Observer &) = delete;

    void register_(std::weak_ptr<Observer> x);
    // void unregister_(std::weak_ptr<Observer> x); // issue:在调用ungister时可能对象已经析构？
    void notifyObservers();

private:
    mutable std::mutex mutex_;
    std::vector<std::weak_ptr<Observer>> observers_;
    typedef std::vector<weak_ptr<Observer>>::iterator Iterator;
}

void Observer::register(std::weak_ptr<Observer> x)
{
    // issue：可能会无限等待获取锁，notifyObservers的调用时间可能没上限
    std::lock_guard<std::mutex> lock(mutex_);
    observers_.push_back(x);
}

void Observer::notifyObservers()
{
    std::lock_guard<std::mutex> lock(mutex_);
    for (iterator it = observers_.begin(); it != observers_.end(); )
    {
        std::shared_ptr<Observer> obj(it->lock());
        if(obj){
            // 现在对象不太可能在作用域内被销毁，如果不用sharedptr，
            // 该对象可能在另外的线程被销毁掉了，但是仍然能执行到对象的update
            obj->update(); // issue:如果update中又调用了register，会死锁
            ++it;
        }
        else{
            // 对象已经销毁，剔除
            it = observers_.erase(it);
        }
    }
}

// 重温下读写锁，shared_mutex啥的，重新了解下可重入的锁