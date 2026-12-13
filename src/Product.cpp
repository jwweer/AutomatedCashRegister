#include "Product.h"
#include <stdexcept>
#include <utility>

namespace Store {

Product::Product(int id, std::string name, int priceCents, int stock)
    : id_(id), name_(std::move(name)), priceCents_(priceCents), stock_(stock) {
    if (id_ <= 0 || name_.empty() || priceCents_ < 0 || stock_ < 0)
        throw std::invalid_argument("Некорректные данные товара");
}

int Product::id() const { return id_; }
const std::string& Product::name() const { return name_; }
int Product::priceCents() const { return priceCents_; }
int Product::stock() const { return stock_; }

void Product::setPriceCents(int priceCents) {
    if (priceCents < 0)
        throw std::invalid_argument("Цена не может быть отрицательной");
    priceCents_ = priceCents;
}

void Product::setStock(int stock) {
    if (stock < 0)
        throw std::invalid_argument("Остаток не может быть отрицательным");
    stock_ = stock;
}

void Product::reduceStock(int quantity) {
    if (quantity <= 0)
        throw std::invalid_argument("Количество должно быть положительным");
    if (quantity > stock_)
        throw std::runtime_error("Недостаточно товара на складе");
    stock_ -= quantity;
}

}