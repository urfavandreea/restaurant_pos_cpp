#pragma once
#include "Product.h"
#include <string>

class OrderItem{
private:
    Product product;
    int quantity;
    string note;
public:
    OrderItem(const Product&, int quantity, const string& note="");
    const Product& getProduct() const;
    int getQuantity() const;
    const string& getNote() const;
    void setQuantity(int quantity);
    int getSubtotalCents() const;
};