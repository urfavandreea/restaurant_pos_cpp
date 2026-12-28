#pragma once
#include <vector>
#include "Table.h"

class TableManager{
private:
    vector<Table> tables;
public:
    TableManager(int count);
    const vector<Table>& getTables() const;
    Table* findById(int id);
    const Table* findById(int id) const;
};