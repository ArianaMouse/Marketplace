#include "Product.h"

Product::Product(const std::string& article, double price, int quantity)
    : m_article(article)
    , m_price(price)
    , m_quantity(quantity) {
}

std::string Product::getArticle() const {
    return m_article;
}

double Product::getPrice() const {
    return m_price;
}

int Product::getQuantity() const {
    return m_quantity;
}

void Product::setQuantity(int quantity) {
    m_quantity = quantity;
}

void Product::reduceQuantity(int amount) {
    if (amount <= m_quantity) {
        m_quantity -= amount;
    }
}

std::ostream& operator<<(std::ostream& os, const Product& product) {
    product.print(os);
    return os;
}