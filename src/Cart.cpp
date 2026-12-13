#include "Cart.h"
#include <stdexcept>
#include <limits>

namespace Store {

void Cart::add(const Product& product, int quantity) {
    if (quantity <= 0)
        throw std::invalid_argument("Количество должно быть положительным");

    const long long newQuantity =
        static_cast<long long>(this->quantity(product.id())) + quantity;
    if (newQuantity > product.stock())
        throw std::runtime_error("Недостаточно товара на складе");

    items_[product.id()] = static_cast<int>(newQuantity);
}

void Cart::remove(int productId) {
    items_.erase(productId);
}

void Cart::clear() {
    items_.clear();
}

int Cart::quantity(int productId) const {
    std::map<int, int>::const_iterator it = items_.find(productId);
    return it == items_.end() ? 0 : it->second;
}

int Cart::subtotalCents(const std::vector<Product>& products) const {
    long long total = 0;

    std::map<int, int>::const_iterator item = items_.begin();
    for (; item != items_.end(); ++item) {
        std::vector<Product>::const_iterator product = products.begin();
        for (; product != products.end(); ++product) {
            if (product->id() == item->first) {
                total += static_cast<long long>(product->priceCents()) * item->second;
                break;
            }
        }
    }

    if (total > 2147483647LL)
        throw std::overflow_error("Сумма корзины слишком велика");
    return static_cast<int>(total);
}

bool Cart::empty() const { return items_.empty(); }

const std::map<int, int>& Cart::items() const { return items_; }

}