//
// Created by Kurtis Baker on 14/03/2023.
//

#ifndef DESIGNPATTERNSASSIGNMENT_UTILS_H
#define DESIGNPATTERNSASSIGNMENT_UTILS_H

#include "Includes.h"

#include "Item.h"

class Utils {

    void ReadItemsFromFile(std::string fileName, std::vector<Item*>& items);

    void ReadAccessoriesFromFile(std::string fileName, Item item, std::vector<Item*>& items);

};


#endif //DESIGNPATTERNSASSIGNMENT_UTILS_H
