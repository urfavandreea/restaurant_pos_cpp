#include "Table.h"

Table::Table(int id):id(id), occupied(false) {}

int Table::getId() const{
    return id;
}

bool Table::isOccupied() const{
    return occupied;
}

Order& Table::getOrder(){
    return currentOrder;
}

const Order& Table::getOrder() const{
    return currentOrder;
}

void Table::open(){
    occupied=true;
}
void Table::close(){
    occupied=false;
    currentOrder.clear();
}