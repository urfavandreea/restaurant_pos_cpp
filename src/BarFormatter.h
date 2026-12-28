#pragma once
#include "IDocumentFormatter.h"

class BarFormatter : public IDocumentFormatter{
public:
    string format(const Order& order) const override;
};