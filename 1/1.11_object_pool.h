#include <map>
#include <memory>
#include <mutex>
#include <string>

class Stock {
public:
  std::string key() { return key; }

private:
  std::string key;
}

class StockFactory {
public:
  explicit StockFactory = default;
  StockFactory(const StockFactory &) = delete;
  StockFactory &operator=(const StockFactory &) = delete;
  std::shared_ptr<Stock> get(const std::string &key) {
    std::shared_ptr<Stock> pStock;
    std::lock_guard lock(mutex_);
    std::weak_ptr<Stock> &wkStock = stocks_
        [key]; // weakptr只创建一个空的对象，它不能创建任何对象，这里并没有创建一个stack
    pStock = wkStock;
    if (!pStock) {
      // pStock.reset(new Stock(key), std::bind(&StockFactory::deleteStock,
      // this, _1));
      pStock.reset(new Stock(key), [this](Stock *stock) {
        if (stock) {
          std::lock_guard lock(mutex_);
          stocks_.erase(stock->key());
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
}