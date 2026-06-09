#pragma once
#ifndef BOOK_H
#define BOOK_H

#include "Product.h"

//Книги.

class Book : public Product {
private:
    std::string m_author; //Автор.
    std::string m_title; //Название.
    std::string m_publisher; //Издательство.

public:
    Book(const std::string& article, const std::string& author,
        const std::string& title, const std::string& publisher,
        double price, int quantity);

    std::string getCategory() const override;
    void print(std::ostream& os) const override;
};

#endif