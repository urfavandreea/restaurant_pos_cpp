#pragma once
#include <string>
using namespace std;

class Product{
private:
    int id;
    string name;
    string category;
    int price_cents;
    bool available;
public:
    Product(int id, const string& name, const string& category, int price_cents, bool available);
    int getId() const;
    const string& getName() const;
    const string& getCategory() const;
    int getPriceCents() const;
    bool isAvailable() const;
};