#include "CommandProcessor.h"
#include <iostream>
#include <sstream>
using namespace std;

CommandProcessor::CommandProcessor(const MenuCatalog& catalog,TableManager& tableManager,Printer& printer,const string& outputBaseDir)
    :catalog(catalog),tableManager(tableManager),printer(printer),outputBaseDir(outputBaseDir){}

void CommandProcessor::printNotifications(){
    vector<string> results=printer.collectResults();
    for(size_t i=0;i<results.size();i++){
        cout<<results[i]<<endl;
    }
}

void CommandProcessor::listMenu() const{
    const string categories[4]={"starter","main","dessert","drink"};
    const vector<Product>& products=catalog.getAllProducts();

    for(int c=0;c<4;c++){
        cout<<categories[c]<<":"<<endl;
        for(size_t i=0;i<products.size();i++){
            if(products[i].getCategory()==categories[c]){
                cout<<"  "<<products[i].getId()<<" - "<<products[i].getName()
                    <<" ("<<products[i].getPriceCents()<<" bani) ["
                    <<(products[i].isAvailable()?"disponibil":"indisponibil")<<"]"<<endl;
            }
        }
    }
}

void CommandProcessor::listTables() const{
    const vector<Table>& tables=tableManager.getTables();
    bool anyActive=false;
    for(size_t i=0;i<tables.size();i++){
        if(tables[i].isOccupied()){
            cout<<tables[i].getId()<<" ";
            anyActive=true;
        }
    }
    if(!anyActive){
        cout<<"Nicio masa activa.";
    }
    cout<<endl;
}

void CommandProcessor::openTable(int tableId){
    Table* table=tableManager.findById(tableId);
    if(table==nullptr){
        cout<<"Eroare: masa "<<tableId<<" nu exista."<<endl;
        return;
    }
    if(table->isOccupied()){
        cout<<"Eroare: masa "<<tableId<<" este deja activa."<<endl;
        return;
    }
    table->open();
    cout<<"Masa "<<tableId<<" deschisa."<<endl;
}

void CommandProcessor::addItem(int tableId,int productId,int quantity,const string& note){
    Table* table=tableManager.findById(tableId);
    if(table==nullptr){
        cout<<"Eroare: masa "<<tableId<<" nu exista."<<endl;
        return;
    }
    if(!table->isOccupied()){
        cout<<"Eroare: masa "<<tableId<<" nu este deschisa."<<endl;
        return;
    }
    const Product* product=catalog.findById(productId);
    if(product==nullptr){
        cout<<"Eroare: produsul "<<productId<<" nu exista."<<endl;
        return;
    }
    if(!product->isAvailable()){
        cout<<"Eroare: produsul "<<product->getName()<<" este indisponibil."<<endl;
        return;
    }
    if(quantity<=0){
        cout<<"Eroare: cantitatea trebuie sa fie pozitiva."<<endl;
        return;
    }

    table->getOrder().addItem(OrderItem(*product,quantity,note));
    cout<<"Adaugat "<<quantity<<" x "<<product->getName()<<" la masa "<<tableId<<endl;
}

void CommandProcessor::showTable(int tableId) const{
    Table* table=tableManager.findById(tableId);
    if(table==nullptr){
        cout<<"Eroare: masa "<<tableId<<" nu exista."<<endl;
        return;
    }
    if(!table->isOccupied()){
        cout<<"Eroare: masa "<<tableId<<" nu este deschisa."<<endl;
        return;
    }

    const Order& order=table->getOrder();
    const vector<OrderItem>& items=order.getItems();
    cout<<"Masa "<<tableId<<" - total curent: "<<order.getTotalCents()<<" bani"<<endl;
    for(size_t i=0;i<items.size();i++){
        cout<<"  "<<items[i].getQuantity()<<" x "<<items[i].getProduct().getName();
        if(items[i].getNote()!=""){
            cout<<" ("<<items[i].getNote()<<")";
        }
        cout<<" = "<<items[i].getSubtotalCents()<<" bani"<<endl;
    }
}

void CommandProcessor::sendOrder(int tableId){
    Table* table=tableManager.findById(tableId);
    if(table==nullptr){
        cout<<"Eroare: masa "<<tableId<<" nu exista."<<endl;
        return;
    }
    if(!table->isOccupied()){
        cout<<"Eroare: masa "<<tableId<<" nu este deschisa."<<endl;
        return;
    }
    if(table->getOrder().isEmpty()){
        cout<<"Eroare: comanda pentru masa "<<tableId<<" este goala."<<endl;
        return;
    }

    string filename="table_"+to_string(tableId)+"_order_1.txt";
    string kitchenText=kitchenFormatter.format(table->getOrder());
    string barText=barFormatter.format(table->getOrder());

    if(kitchenText!=""){
        printer.print(outputBaseDir+"/kitchen",filename,kitchenText);
    }
    if(barText!=""){
        printer.print(outputBaseDir+"/bar",filename,barText);
    }
    cout<<"Comanda pentru masa "<<tableId<<" a fost trimisa la imprimare."<<endl;
}

void CommandProcessor::printReceipt(int tableId,const string& method){
    Table* table=tableManager.findById(tableId);
    if(table==nullptr){
        cout<<"Eroare: masa "<<tableId<<" nu exista."<<endl;
        return;
    }
    if(!table->isOccupied()){
        cout<<"Eroare: masa "<<tableId<<" nu este deschisa."<<endl;
        return;
    }
    if(table->getOrder().isEmpty()){
        cout<<"Eroare: masa "<<tableId<<" nu are produse pentru nota."<<endl;
        return;
    }
    if(method!="cash"&&method!="card"){
        cout<<"Eroare: metoda de plata invalida ("<<method<<"). Folositi cash sau card."<<endl;
        return;
    }

    string text=receiptFormatter.format(table->getOrder())+"PLATA: "+method+"\n";
    string filename="table_"+to_string(tableId)+"_receipt.txt";
    printer.print(outputBaseDir+"/receipts",filename,text);
    cout<<"Nota de plata pentru masa "<<tableId<<" a fost trimisa la imprimare."<<endl;
}

void CommandProcessor::closeTable(int tableId){
    Table* table=tableManager.findById(tableId);
    if(table==nullptr){
        cout<<"Eroare: masa "<<tableId<<" nu exista."<<endl;
        return;
    }
    if(!table->isOccupied()){
        cout<<"Eroare: masa "<<tableId<<" nu este deschisa."<<endl;
        return;
    }
    table->close();
    cout<<"Masa "<<tableId<<" inchisa."<<endl;
}

bool CommandProcessor::execute(const string& line){
    printNotifications();

    stringstream ss(line);
    string cmd;
    if(!(ss>>cmd)){
        return true;
    }

    if(cmd=="exit"){
        printer.waitAll();
        printNotifications();
        return false;
    }else if(cmd=="list-menu"){
        listMenu();
    }else if(cmd=="list-tables"){
        listTables();
    }else if(cmd=="open-table"){
        int id;
        if(ss>>id){
            openTable(id);
        }else{
            cout<<"Eroare: folosire open-table <id-masa>"<<endl;
        }
    }else if(cmd=="add-item"){
        int tableId,productId,qty;
        if(ss>>tableId>>productId>>qty){
            string note;
            getline(ss,note);
            if(!note.empty()&&note[0]==' '){
                note=note.substr(1);
            }
            addItem(tableId,productId,qty,note);
        }else{
            cout<<"Eroare: folosire add-item <id-masa> <id-produs> <cantitate> [detalii]"<<endl;
        }
    }else if(cmd=="show-table"){
        int id;
        if(ss>>id){
            showTable(id);
        }else{
            cout<<"Eroare: folosire show-table <id-masa>"<<endl;
        }
    }else if(cmd=="send-order"){
        int id;
        if(ss>>id){
            sendOrder(id);
        }else{
            cout<<"Eroare: folosire send-order <id-masa>"<<endl;
        }
    }else if(cmd=="print-receipt"){
        int id;
        string method;
        if(ss>>id>>method){
            printReceipt(id,method);
        }else{
            cout<<"Eroare: folosire print-receipt <id-masa> <cash|card>"<<endl;
        }
    }else if(cmd=="close-table"){
        int id;
        if(ss>>id){
            closeTable(id);
        }else{
            cout<<"Eroare: folosire close-table <id-masa>"<<endl;
        }
    }else{
        cout<<"Eroare: comanda necunoscuta: "<<cmd<<endl;
    }

    return true;
}