#include "TableManager.h"

TableManager::TableManager(int count){
    for(int i=1; i<=count; i++){
        tables.push_back(Table(i));
    }
}

const vector<Table>& TableManager::getTables() const{
    return tables;
}

Table* TableManager::findById(int id){
    for(int i=0; i<tables.size(); i++){
        if(tables[i].getId()==id){
            return &tables[i];
        }
        
    }
        return nullptr;
}

const Table* TableManager::findById(int id) const{
    for(int i=0; i<tables.size(); i++){
        if(tables[i].getId()==id){
            return &tables[i];
        }
       
    }
    return nullptr;
}