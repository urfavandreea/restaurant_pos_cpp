#pragma once
#include "MenuCatalog.h"
#include "TableManager.h"
#include "Printer.h"
#include "KitchenFormatter.h"
#include "BarFormatter.h"
#include "ReceiptFormatter.h"
#include <string>
using namespace std;

class CommandProcessor{
private:
    const MenuCatalog& catalog;
    TableManager& tableManager;
    Printer& printer;
    KitchenFormatter kitchenFormatter;
    BarFormatter barFormatter;
    ReceiptFormatter receiptFormatter;
    string outputBaseDir;

    void printNotifications();
    void listMenu() const;
    void listTables() const;
    void openTable(int tableId);
    void addItem(int tableId,int productId,int quantity,const string& note);
    void showTable(int tableId) const;
    void sendOrder(int tableId);
    void printReceipt(int tableId,const string& method);
    void closeTable(int tableId);

public:
    CommandProcessor(const MenuCatalog& catalog,TableManager& tableManager,Printer& printer,const string& outputBaseDir="printers");
    bool execute(const string& line);
};