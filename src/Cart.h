#pragma once
#include "Product.h"
#include <map>
#include <vector>

namespace Store {

/**
 * @brief Корзина покупателя: id товара -> количество.
 *
 * При добавлении проверяет остаток на складе.
 */
class Cart {
public:
    /**
     * @brief Добавить товар в корзину.
     * @param product Товар.
     * @param quantity Количество, > 0.
     * @throws std::invalid_argument Если quantity <= 0.
     * @throws std::runtime_error Если quantity > stock товара.
     */
    void add(const Product& product, int quantity = 1);

    /**
     * @brief Удалить товар по id. Если товара нет — ничего не делает.
     */
    void remove(int productId);

    /** @brief Очистить корзину. */
    void clear();

    /** @brief Количество товара в корзине, 0 если товара нет. */
    int quantity(int productId) const;

    /**
     * @brief Сумма цена * количество по всем позициям.
     * @throws std::overflow_error При переполнении int.
     */
    int subtotalCents(const std::vector<Product>& products) const;

    /** @brief true, если корзина пуста. */
    bool empty() const;

    /** @brief Доступ к позициям корзины. */
    const std::map<int, int>& items() const;

private:
    std::map<int, int> items_;
};

}