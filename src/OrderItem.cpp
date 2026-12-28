#include "OrderItem.h"

OrderItem::OrderItem(const Product& product, int quantity, const string& note): product(product), quantity(quantity), note(note){
}

const Product& OrderItem::getProduct() const{
    return product;
}

int OrderItem::getQuantity() const{
    return quantity;
}

const string& OrderItem::getNote() const{
    return note;
}

void OrderItem::setQuantity(int quantity){
    if(quantity>0){
    this->quantity=quantity;
}
}
int OrderItem::getSubtotalCents() const{
    return product.getPriceCents()*quantity;
}