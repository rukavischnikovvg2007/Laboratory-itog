#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <string>

struct WarehouseData {
    std::string sku;
    std::string ts;
    std::string movement;
    int qty = 0;
};

#endif 
