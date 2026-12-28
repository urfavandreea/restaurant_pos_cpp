#pragma once
#include "IDocumentFormatter.h"

class KitchenFormatter : public IDocumentFormatter{
public:
    string format(const Order& order) const override;
};