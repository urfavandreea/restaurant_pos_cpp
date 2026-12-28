#pragma once
#include <vector>
#include "OrderItem.h"

class Order{
private:
    vector<OrderItem> items;
public:
    void addItem(const OrderItem& item);
    const vector<OrderItem>& getItems() const;
    int getTotalCents() const;
    bool isEmpty() const;
    void clear();
};