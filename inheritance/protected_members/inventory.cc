#include <iostream>
#include <string>

class InventoryItem {
 public:
  InventoryItem(std::string sku, int initial_stock)
      : sku_(sku), stock_count_(initial_stock), total_shipped_(0) {}

  // Enforces the class invariants:
  // 1. stock_count_ never goes negative.
  // 2. total_shipped_ always equals total units successfully removed.
  bool ShipUnits(int quantity) {
    if (quantity <= 0 || quantity > stock_count_) {
      return false;
    }
    stock_count_ -= quantity;
    total_shipped_ += quantity;
    return true;
  }

  void PrintStatus() const {
    std::cout << sku_ << " | In Stock: " << stock_count_
              << " | Shipped: " << total_shipped_ << "\n";
  }

 protected:
  // Exposed as protected so subclasses can implement custom fulfillment
  int stock_count_;
  int total_shipped_;

 private:
  std::string sku_;
};

class ExpressItem : public InventoryItem {
 public:
  ExpressItem(std::string sku, int initial_stock)
      : InventoryItem(sku, initial_stock) {}

  // A teammate wrote this subclass to ship "rush" orders with a bonus sample
  void RushShip(int quantity) {
    int total_to_pull = quantity + 1;  // +1 free promotional sample
    stock_count_ -= total_to_pull;     // BUG 1: Bypasses bounds check!
    total_shipped_ += quantity;        // BUG 2: Forgets to count the sample!
  }
};

int main() {
  ExpressItem laptop("LAP-900", 5);
  laptop.PrintStatus();

  laptop.RushShip(6);  // Only 5 in stock, yet no error is reported!
  laptop.PrintStatus();

  return 0;
}