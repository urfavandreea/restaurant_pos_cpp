#include <iostream>
#include "MenuCatalog.h"
#include "OrderItem.h"
#include "Order.h"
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
    const Product* p = catalog.findById(2);
    if (p != nullptr) {
        OrderItem item(*p, 2, "fara ceapa");
        cout << "\nTest OrderItem: "
             << item.getQuantity() << " x "
             << item.getProduct().getName()
             << " (" << item.getNote() << ") = "
             << item.getSubtotalCents() << " bani" << endl;

        item.setQuantity(3);
        cout << "Dupa setQuantity(3): "
             << item.getSubtotalCents() << " bani" << endl;
    }
    Order order;
    const Product* p1 = catalog.findById(1);
    const Product* p2 = catalog.findById(2);

    if (p1 != nullptr && p2 != nullptr) {
        order.addItem(OrderItem(*p1, 2, ""));
        order.addItem(OrderItem(*p2, 1, "fara ceapa"));
    }

    cout << "\nProduse in comanda: " << order.getItems().size() << endl;
    cout << "Total comanda: " << order.getTotalCents() << " bani" << endl;

    order.clear();
    cout << "Comanda goala dupa clear: " << order.isEmpty() << endl;
    return 0;
}