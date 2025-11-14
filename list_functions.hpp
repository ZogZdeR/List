#ifndef LIST_FUNC
#define LIST_FUNC

#include <stdlib.h>
#include <stdio.h>

#include "colour.hpp"

enum list_errors
{
    OK = 0,
    NULL_LIST_PTR = 1,
    NULL_DATA_PTR = 2,
    NULL_NEXT_PTR = 4,
    NULL_PREV_PTR = 8,
    INVALID_CAPACITY = 16,
    INVALID_SIZE = 32,
    INVALID_FREE = 64,
    INVALID_INDEX = 128,
    CANNARY_IS_SPOILT = 256,

};

typedef int list_data_type;
static size_t const beginning_list_capacity = 30; 

struct list_structure
{
    list_data_type *data;
    size_t *next;
    size_t *prev;
    size_t free;
    size_t capacity; // including 0 - element
};

static list_data_type const cannary = 0x001ABBA1;
static size_t const system_buffer_size = 40;

list_errors Dump (list_structure *list);
void ListConstructor (list_structure *list, size_t capacity);
void ListDestructor (list_structure *list);
list_errors verify (list_structure *list);
list_structure *ListRealloc (list_structure *list, size_t new_capacity);
void InsertAfterIndex (list_structure *list, list_data_type element, size_t index);
void InsertBeforIndex (list_structure *list, list_data_type element, size_t index);
void Remove (list_structure *list, size_t index);
size_t Next (list_structure *list, size_t index);
size_t Prev (list_structure *list, size_t index);
size_t Head (list_structure *list);
size_t Tail (list_structure *list);
list_structure *Linearisation (list_structure *list, list_structure *new_list);
#endif // LIST_FUNC