#include "MenuCatalog.h"
#include "TableManager.h"
#include "Printer.h"
#include "CommandProcessor.h"
#include <iostream>
#include <string>
using namespace std;

const int NUMAR_MESE=10;

int main(){
    MenuCatalog catalog;
    if(!catalog.loadFromFile("menu.csv")){
        cout<<"Eroare: nu s-a putut incarca menu.csv"<<endl;
        return 1;
    }

    TableManager tableManager(NUMAR_MESE);
    Printer printer;
    CommandProcessor processor(catalog,tableManager,printer,"printers");

    string line;
    while(getline(cin,line)){
        if(!processor.execute(line)){
            break;
        }
    }

    printer.waitAll();
    return 0;
}