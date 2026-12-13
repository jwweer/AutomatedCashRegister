#pragma once
#include <string>

namespace Store {

/**
 * @brief Товар в магазине.
 *
 * Цена хранится в копейках (целое число). Остаток не может быть отрицательным.
 */
class Product {
public:
    Product() = default;

    /**
     * @brief Создать товар.
     * @param id Идентификатор, должен быть > 0.
     * @param name Название, не пустое.
     * @param priceCents Цена в копейках, >= 0.
     * @param stock Остаток, >= 0.
     * @throws std::invalid_argument При некорректных данных.
     */
    Product(int id, std::string name, int priceCents, int stock);

    int id() const;
    const std::string& name() const;
    int priceCents() const;
    int stock() const;

    /**
     * @brief Установить цену.
     * @throws std::invalid_argument Если цена отрицательная.
     */
    void setPriceCents(int priceCents);

    /**
     * @brief Установить остаток.
     * @throws std::invalid_argument Если остаток отрицательный.
     */
    void setStock(int stock);

    /**
     * @brief Уменьшить остаток.
     * @param quantity Сколько единиц списать, > 0.
     * @throws std::invalid_argument Если quantity <= 0.
     * @throws std::runtime_error Если quantity > stock.
     */
    void reduceStock(int quantity);

private:
    int id_ = 0;
    std::string name_;
    int priceCents_ = 0;
    int stock_ = 0;
};

}