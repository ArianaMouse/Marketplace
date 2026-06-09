#include "Book.h"

Book::Book(const std::string & article, const std::string & author,
    const std::string & title, const std::string & publisher,
    double price, int quantity)
    : Product(article, price, quantity)
    , m_author(author)
    , m_title(title)
    , m_publisher(publisher) {
}

std::string Book::getCategory() const {
    return "Books";
}

void Book::print(std::ostream& os) const {
    os << "Артикул: " << m_article
        << ", Автор: " << m_author
        << ", Название: " << m_title
        << ", Издательство: " << m_publisher
        << ", Цена: " << m_price
        << ", Кол-во: " << m_quantity;
}