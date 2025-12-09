#include <iostream>
#include <mutex>
#include <set>
#include <thread>

class Request {
public:
  void process() {
    std::lock_guard<std::mutex> lock(mutex_);
    g_Inventory.add(this);
  }
  ~Request() __attribute__((noinline)) {
    std::lock_guard<std::mutex> lock(mutex_);
    sleep(1);
    g_Inventory.remove(this);
  }
  void print() const __attribute((noinline)) {
    std::lock_guard<std::mutex> lock(mutex_);
    std::cout << "request print\n";
  }

private:
  std::mutex mutex_;
};

class Inventory {
public:
  void add(Request *req) {
    std::lock_guard<std::mutex> lock(mutex_);
    requests_.insert(req);
  }
  void remove(Request *req) {
    std::lock_guard<std::mutex> lock(mutex_);
    requests_.erase(req);
  }
  void printAll() {
    std::lock_guard<std::mutex> lock(mutex_);
    for (auto &it : requests_) {
      it->print();
    }
    std::cout << "Inventory print all\n";
  }

private:
  std::mutex mutex_;
  std::set<Request *> requests_;
};

Inventory g_Inventory;

int main() {
  std::thread thread([=]() {
    Request *req = new Request;
    req->process();
    delete req;
  });
  usleep(500 * 1000);
  g_Inventory.printAll();
  thread.join();
  return 0;
}