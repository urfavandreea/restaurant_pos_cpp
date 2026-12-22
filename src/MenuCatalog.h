#pragma once
#include <string>
#include <vector>
#include "Product.h"
using namespace std;

class MenuCatalog{
private:
    vector<Product> products;
public:
    bool loadFromFile(const string& filename);
    const Product* findById(int id) const;
    const vector<Product>& getAllProducts() const;
};