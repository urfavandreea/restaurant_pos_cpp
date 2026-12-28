#include "Order.h"

void Order::addItem(const OrderItem& item){
    items.push_back(item);
}

const vector<OrderItem>& Order::getItems() const{
    return items;
}

int Order::getTotalCents() const{
    int total = 0;
    for (size_t i = 0; i < items.size(); i++) {
        total+=items[i].getSubtotalCents();
    }
    return total;
}

bool Order::isEmpty() const{
    return items.empty();
}

void Order::clear(){
    items.clear();
}