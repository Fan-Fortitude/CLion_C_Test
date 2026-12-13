//
// Created by Fan on 2026/12/13.
//

#ifndef C_TEST_ALGORITHM_05_H
#define C_TEST_ALGORITHM_05_H



#include <stdint.h>

typedef struct SNode{
    uint16_t value;
    struct SNode *next;
}Single_Node;

typedef struct Dnode{
    uint16_t value;
    struct Dnode *next;
    struct Dnode *previous;
}Double_Node;


typedef struct SList{
    uint16_t item_num;
    Single_Node item;
}Single_List;

typedef struct DList{
    uint16_t item_num;
    Double_Node item;
}Double_List;








#endif //C_TEST_ALGORITHM_05_H
