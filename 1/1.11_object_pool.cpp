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
      // this, _1));
      // 智能指针构造可以传入一个函数指针或仿函数d，析构时执行
      auto self = shared_from_this();
      pStock.reset(new Stock(key), [self](Stock *stock) {
        if (stock) {
          std::lock_guard lock(self->mutex_);
          self->stocks_.erase(stock->key());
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

int main() {
  std::shared_ptr<StockFactory> _stock_fac = std::make_shared<StockFactory>();
  std::string _caiji_str{"caiji"};
  std::shared_ptr<Stock> _caiji_stock = _stock_fac->get(_caiji_str);
  return 0;
}