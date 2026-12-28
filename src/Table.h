#pragma once
#include "Order.h"

class Table{
private:
    int id;
    bool occupied;
    Order currentOrder;
public:
    Table(int id);
    int getId() const;
    bool isOccupied() const;
    Order& getOrder();
    const Order& getOrder() const;
    void open();
    void close();
};