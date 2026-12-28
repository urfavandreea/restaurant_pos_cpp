#pragma once
#include "Order.h"
#include <string>
using namespace std;

class IDocumentFormatter{
public:
    virtual ~IDocumentFormatter()=default;
    virtual string format(const Order& order) const=0;
};