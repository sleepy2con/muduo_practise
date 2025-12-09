#include <cassert>
#include <map>
#include <memory>
#include <mutex>
#include <string>


class Stock {
public:
  explicit Stock(const std::string &key_) : m_key(key_) {}
  std::string key() { return m_key; }

private:
  std::string m_key{};
};

// 防止StockFactory生命周期比Stock短，在析构Stock时会没法用Stock的函数或对象，令this指针变成shared_ptr
class StockFactory : public std::enable_shared_from_this<StockFactory> {
public:
  explicit StockFactory() = default;
  StockFactory(const StockFactory &) = delete;
  StockFactory &operator=(const StockFactory &) = delete;
  std::shared_ptr<Stock> get(const std::string &key) {
    std::shared_ptr<Stock> pStock;
    std::lock_guard lock(mutex_);
    std::weak_ptr<Stock> &wkStock = stocks_
        [key]; // weakptr只创建一个空的对象，它不能创建任何对象，这里并没有创建一个stock
    pStock = wkStock.lock();
    if (!pStock) {
      // pStock.reset(new Stock(key), std::bind(&StockFactory::deleteStock,
      // this, _1)); // 懒得学习bind的用法，
      // 智能指针构造可以传入一个函数指针或仿函数d，析构时执行
      auto self = shared_from_this();
      auto weak_self = std::weak_ptr<StockFactory>(self);
      pStock.reset(new Stock(key), [weak_self](Stock *stock) {
        // 弱回调：如不想延长this（StockFactory）生命周期，可以传入一个weakptr，然后尝试升级为sharedptr
        std::shared_ptr _stock_fac_shared(weak_self.lock());
        // 能升级成功则移除之
        if (_stock_fac_shared) {
          if (stock) {
            std::lock_guard lock(_stock_fac_shared->mutex_);
            _stock_fac_shared->stocks_.erase(stock->key());
          }
        }
        delete stock;
      });
      wkStock = pStock;
    }
    return pStock;
  }

private:
  void deleteStock(Stock *stock) {
    if (stock) {
      std::lock_guard lock(mutex_);
      stocks_.erase(stock->key());
    }
    delete stock;
  }

  std::mutex mutex_;
  std::map<std::string, std::weak_ptr<Stock>> stocks_;
};

void testLongLifeFactory() {
  std::shared_ptr<StockFactory> factory(new StockFactory);
  {
    std::shared_ptr<Stock> s1 = factory->get("caiji1");
    std::shared_ptr<Stock> s2 = factory->get("caiji1");
    // 即两个指针不相等 程序会直接终止，并提示 assert 失败。
    assert(s1 == s2);
  }
}
void testShortLifeFactory() {
  std::shared_ptr<Stock> s1;
  {
    std::shared_ptr<StockFactory> factory(new StockFactory);
    s1 = factory->get("caiji1");
    std::shared_ptr<Stock> s2 = factory->get("caiji1");
    assert(s1 == s2);
  }
}

int main() {
  // testLongLifeFactory();
  testShortLifeFactory();
  return 0;
}