#pragma once
#ifndef CLOTHING_H
#define CLOTHING_H

#include "Product.h"

//Одежда.

class Clothing : public Product {
private:
    std::string m_name; //Наименование.
    std::string m_size; //Рразмер.
    std::string m_color; //Цвет.

public:
    Clothing(const std::string& article, const std::string& name,
        const std::string& size, const std::string& color,
        double price, int quantity);

    std::string getCategory() const override;
    void print(std::ostream& os) const override;
};

#endif