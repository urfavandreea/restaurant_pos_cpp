#include "MenuCatalog.h"

const vector<Product>& MenuCatalog::getAllProducts() const{
    return products;
}
const Product* MenuCatalog::findById(int id) const{
    for(int i=0; i<products.size(); i++){
        if(products[i].getId()==id){
            return &products[i];
        }
    }
    return nullptr;
}