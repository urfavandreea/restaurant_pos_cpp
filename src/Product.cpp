#include "Product.h"

Product::Product(int id, const string& name, const string& category, int price_cents, bool available):id(id), name(name), category(category), price_cents(price_cents), available(available){}

int Product::getId() const{
    return id;
}

const string& Product::getName() const{
    return name;
}

const string& Product::getCategory() const{
    return category;
}

int Product::getPriceCents() const{
    return price_cents;
}

bool Product::isAvailable() const{
    return available;
}