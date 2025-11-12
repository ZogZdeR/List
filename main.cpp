#include "list_functions.hpp"
#include "colour.hpp"

#include <stdio.h>


int main ()
{
    list_structure list = {};
    list_structure *list_pointer = &list;
    list_errors errors = OK;
    size_t dump_quantity = 0;
    
    ListConstructor (list_pointer, beginning_list_capacity);
    InsertAfterIndex (list_pointer, 10, 0);
    InsertAfterIndex (list_pointer, 20, 1);
    InsertBeforIndex (list_pointer, 30, 1);
    errors = Dump (list_pointer, &dump_quantity);

    list_structure new_list = {};
    list_structure *line_list = Linearisation (list_pointer, &new_list);
    errors = Dump (line_list, &dump_quantity);

    ListDestructor (list_pointer);
    ListDestructor (line_list);
    return 0;
}