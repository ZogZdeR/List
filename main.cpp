#include "list_functions.hpp"
#include "colour.hpp"

#include <stdio.h>


int main ()
{
    list_structure list = {};
    list_structure *list_pointer = &list;
    
    ListConstructor (list_pointer, beginning_list_capacity);
    InsertAfterIndex (list_pointer, 10, 0);
    InsertAfterIndex (list_pointer, 20, 1);
    InsertBeforIndex (list_pointer, 30, 1);
    list_errors errors = Dump (list_pointer);

    list_structure new_list = {};
    list_structure *line_list = Linearisation (list_pointer, &new_list);
    errors = Dump (line_list);
    InsertAfterIndex (line_list, 99, 0);
    errors = Dump (line_list);
    Remove (line_list, 3);
    errors = Dump (line_list);

    ListDestructor (list_pointer);
    ListDestructor (line_list);
    return 0;
}