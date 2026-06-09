#pragma once
#ifndef ELECTRONICS_H
#define ELECTRONICS_H

#include "Product.h"

//Электроника.

class Electronics : public Product {
private:
    std::string m_name; //Наименование.
    std::string m_model; //Модель.
    std::string m_manufacturer; //Производитель.

public:
    Electronics(const std::string& article, const std::string& name,
        const std::string& model, const std::string& manufacturer,
        double price, int quantity);

    std::string getCategory() const override;
    void print(std::ostream& os) const override;
};

#endif