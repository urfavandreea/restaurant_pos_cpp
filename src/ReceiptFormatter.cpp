#include "ReceiptFormatter.h"

string ReceiptFormatter::format(const Order& order) const{
    string receipt="BON FISCAL\n";
    const vector<OrderItem>& items=order.getItems();
    for(size_t i=0;i<items.size();i++){
        receipt+=to_string(items[i].getQuantity())+" x "+items[i].getProduct().getName()+" = "+to_string(items[i].getSubtotalCents())+" bani\n";
    }

    receipt+="TOTAL: "+to_string(order.getTotalCents())+" bani\n";
    return receipt;
}