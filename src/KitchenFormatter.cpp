#include "KitchenFormatter.h"

string KitchenFormatter::format(const Order& order) const{
    string ticket="";
    const vector<OrderItem>& items=order.getItems();
    const string categories[3]={"starter","main","dessert"};

    for(int c=0;c<3;c++){
        for(size_t i=0;i<items.size();i++){
            if(items[i].getProduct().getCategory()==categories[c]){
                ticket+=to_string(items[i].getQuantity())+" x "+items[i].getProduct().getName();
                if(items[i].getNote()!=""){
                    ticket+=" ("+items[i].getNote()+")";
                }
                ticket+="\n";
            }
        }
    }
    if(ticket!=""){
        ticket="BUCATARIE\n"+ticket;
    }
    return ticket;
}