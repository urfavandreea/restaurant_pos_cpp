#include "BarFormatter.h"

string BarFormatter::format(const Order& order) const{
    string ticket="";
    const vector<OrderItem>& items=order.getItems();
    for(size_t i=0;i<items.size();i++){
        if(items[i].getProduct().getCategory()=="drink"){
            ticket+=to_string(items[i].getQuantity())+" x "+items[i].getProduct().getName();
            if(items[i].getNote()!=""){
                ticket+=" ("+items[i].getNote()+")";
            }
            ticket+="\n";
        }
    }

    if(ticket!=""){
        ticket="BAR\n"+ticket;
    }
    return ticket;
}