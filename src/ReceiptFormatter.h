#pragma once
#include "IDocumentFormatter.h"

class ReceiptFormatter : public IDocumentFormatter{
public:
    string format(const Order& order) const override;
};