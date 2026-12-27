#include <iostream>
#include "MenuCatalog.h"

using namespace std;

int main() {
    MenuCatalog catalog;

    if (!catalog.loadFromFile("menu.csv")) {
        cout << "Nu am putut deschide menu.csv" << endl;
        return 1;
    }

    const vector<Product>& all = catalog.getAllProducts();
    cout << "Produse incarcate: " << all.size() << endl;

    for (size_t i = 0; i < all.size(); i++) {
        cout << all[i].getId() << " | "
             << all[i].getName() << " | "
             << all[i].getCategory() << " | "
             << all[i].getPriceCents() << " bani" << endl;
    }

    return 0;
}