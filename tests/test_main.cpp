#include "MenuCatalog.h"
#include "TableManager.h"
#include "Printer.h"
#include "CommandProcessor.h"
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main(){
    MenuCatalog catalog;
    if(!catalog.loadFromFile("menu.csv")){
        cout<<"Eroare: nu s-a putut incarca menu.csv"<<endl;
        return 1;
    }
    TableManager tableManager(10);
    Printer printer;
    CommandProcessor processor(catalog,tableManager,printer,"test_output");
    ifstream file("tests/scenario_basic.txt");
    if(!file.is_open()){
        cout<<"Eroare: nu s-a putut deschide tests/scenario_basic.txt"<<endl;
        return 1;
    }
    string line;
    while(getline(file,line)){
        if(!processor.execute(line)){
            break;
        }
    }
    printer.waitAll();
    return 0;
}