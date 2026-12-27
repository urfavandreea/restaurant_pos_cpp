#include "MenuCatalog.h"
#include <fstream>
#include <sstream>
// elimina spatiile si caracterele invizibile de la inceputul si sfarsitul unui string
static string trim(const string& s){
    size_t start=s.find_first_not_of(" \t\r\n");
    if (start==string::npos) return "";
    size_t end=s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}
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
bool MenuCatalog::loadFromFile(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    products.clear();
    string line;
    if (!getline(file, line)) {
        return true;
    }
    while (getline(file, line)) {
        line=trim(line);
        if (line.empty()) {
            continue;
        }
        stringstream ss(line);
        string idStr, name, category, priceStr, availStr;
        if (!getline(ss, idStr, ',') ||
            !getline(ss, name, ',') ||
            !getline(ss, category, ',') ||
            !getline(ss, priceStr, ',') ||
            !getline(ss, availStr, ',')) {
            continue;
        }
        idStr=trim(idStr);
        name=trim(name);
        category=trim(category);
        priceStr=trim(priceStr);
        availStr=trim(availStr);
        if (category!="starter" && category!="main" && category!="dessert" && category!="drink") {
            continue;
        }
        bool available=false;
        if (availStr=="true") {
            available=true;
        } else if (availStr=="false") {
            available=false;
        } else {
            continue;
        }
        int id=0;
        int price_cents=0;
        try {
            id=stoi(idStr);
            price_cents=stoi(priceStr);
        } catch (...) {
            continue;
        }
        if (price_cents<=0 || findById(id) != nullptr) {
            continue;
        }
        products.push_back(Product(id, name, category, price_cents, available));
    }
    return true;
}