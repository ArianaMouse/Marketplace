#pragma once
#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>
#include <iostream>

//Базовый класс.

class Product {
protected:
    std::string m_article; //Уникальный артикул товара.
    double m_price; //Цена за единицу.
    int m_quantity; //Кколичество на складе.

public:
    Product(const std::string& article, double price, int quantity);
    virtual ~Product() = default;

    std::string getArticle() const;
    double getPrice() const;
    int getQuantity() const;

    void setQuantity(int quantity);
    void reduceQuantity(int amount);

    virtual std::string getCategory() const = 0;
    virtual void print(std::ostream& os) const = 0;

    friend std::ostream& operator<<(std::ostream& os, const Product& product);
};

#endif