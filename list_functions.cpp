#include "list_functions.hpp"

#include <assert.h>
#include <limits.h>

void ListConstructor (list_structure *list, size_t capacity)
{
    assert (list != NULL); 

    list->capacity = capacity;
    list->free = 1;
    list->data = (list_data_type *)calloc (capacity, sizeof (list_data_type));
    list->data[0] = cannary;
    list->next = (size_t *)calloc (capacity, sizeof (size_t));
    list->next[0] = 0;  
    list->prev = (size_t *)calloc (capacity, sizeof (size_t));
    list->prev[0] = 0;

    assert (list->data != NULL);
    assert (list->next != NULL);
    assert (list->prev != NULL);

    for (size_t i = 1; i < capacity; i++)
    {
        list->next[i] = i + 1;
        list->prev[i] = __SIZE_MAX__;
    }
    list->next[capacity - 1] = 0;
}

void ListDestructor (list_structure *list)
{
    free (list->data);
    free (list->next);
    free (list->prev);
}


list_errors verify (list_structure *list)
{
    list_errors errors = OK;
    if (list == NULL) return NULL_LIST_PTR;
    if (list->data == NULL) errors = (list_errors) (errors | NULL_DATA_PTR);
    if (list->next == NULL) errors = (list_errors) (errors | NULL_NEXT_PTR);
    if (list->prev == NULL) errors = (list_errors) (errors | NULL_PREV_PTR);
    if (list->capacity <= 0 && list->capacity > __SIZE_MAX__) errors = (list_errors) (errors | INVALID_CAPACITY);
    if (list->free <= 0 && list->free >= list->capacity) errors = (list_errors) (errors | INVALID_FREE);
    return errors;
}

void InsertAfterIndex (list_structure *list, list_data_type element, size_t index)
{
    list_errors error = verify (list);
    if (index <= 0 || index > list->capacity) error = (list_errors) (error | INVALID_INDEX);
    if (list->free == 0)// Это означает, что места закончились и free указывает на 0 эллемент
    {
        list = ListRealloc (list, list->capacity * 2);
    }

    size_t help = list->next[list->free];
    list->data[list->free] = element;
    list->prev[list->next[index]] = list->free;
    list->next[list->free] = list->next[index];
    list->prev[list->free] = index;
    list->next[index] = list->free;
    list->free = help;
    error = (list_errors) (error | verify (list));
}

void InsertBeforIndex (list_structure *list, list_data_type element, size_t index)
{
    InsertAfterIndex (list, element, list->prev[index]);
}
 
void Remove (list_structure *list, size_t index)
{
    list_errors error = verify (list);
    list->next[list->prev[index]] = list->next[index];
    list->prev[list->next[index]] = list->prev[index];
    list->next[index] = list->free;
    list->free = index;
    list->prev[index] = __SIZE_MAX__;
    error = (list_errors) (error | verify (list));
}

list_errors Dump (list_structure *list)
{
    list_errors error = OK;
    FILE *dot_file_stream = fopen("graph.dot", "w"); // FIXME: to const
    assert (dot_file_stream);

    static size_t dump_quantity = 0;
    
    fprintf (dot_file_stream, "digraph {\n");
    fprintf (dot_file_stream, "rankdir = LR;\n");
    fprintf (dot_file_stream, "nodestep = 1;\n");

    for (size_t i = 0; i < list->capacity; i++) 
    {
        fprintf (dot_file_stream, "\"Node%p\" [shape = record, label = \" <f1> prev = %lu | <f2> data =  %d | <f3> next = %lu \"];\n ", 
            &list->data[i], list->prev[i], list->data[i], list->next[i]);
    }

    fprintf (dot_file_stream, "\n");

    for (size_t i = 0; i < list->capacity - 1; i++)
    {
        fprintf (dot_file_stream, "\"Node%p\" -> \"Node%p\" [weight = 10, color = none]; \n", &list->data[i], &list->data[i+1]);
    }
    fprintf (dot_file_stream, "\n");

    for (size_t i = 0; i < list->capacity; i++)
    {
        fprintf (dot_file_stream, "\"Node%p\":<f3> -> \"Node%p\":<f1> [weight = 1, color = red]; \n", 
            &list->data[i], &list->data[list->next[i]]);
        if (list->prev[i] != __SIZE_MAX__) fprintf (dot_file_stream, "\"Node%p\":<f1> -> \"Node%p\":<f3> [weight = 1, color = blue]; \n", 
            &list->data[i], &list->data[list->prev[i]]);
    }
    fprintf (dot_file_stream, "\n}");
       
    fclose(dot_file_stream );

    char *pattern = "dot -Tpng graph.dot -o graph%zu.png";
    char *some_buffer = (char *)calloc (system_buffer_size, sizeof (char));

    dump_quantity++;
    snprintf (some_buffer, system_buffer_size, pattern, dump_quantity);
    system(some_buffer);
    free (some_buffer);
    error = verify (list);
    return error;
}

size_t Next (list_structure *list, size_t index)
{
    return (list->next[index]);
}

size_t Prev (list_structure *list, size_t index)
{
    return (list->prev[index]);
}

size_t Head (list_structure *list)
{
    return (Next (list, 0));
}

size_t Tail (list_structure *list)
{
    return (Prev (list, 0));
}

list_structure *ListRealloc (list_structure *list, size_t new_capacity)
{
    if (new_capacity > list->capacity)
    {
        list->data = (list_data_type *)realloc (list->data, sizeof(list_data_type) * new_capacity);
        list->next = (size_t *)realloc (list->next, sizeof(size_t) * new_capacity);
        list->prev = (size_t *)realloc (list->prev, sizeof(size_t) * new_capacity);
        for (size_t i = list->capacity; i < new_capacity; i++)
        {
            list-> data[i] = 0;
            list->prev[i] = __SIZE_MAX__;
            list->next[i] = i + 1;
        }
        list->next[new_capacity - 1] =  0;
        list->free = list->capacity;
        list->capacity = new_capacity;
        return list;
    }
    else 
    {
        static list_structure new_list = {};
        Linearisation (list, &new_list);
        ListDestructor (list);
        ListRealloc (&new_list, new_capacity);
        return &new_list;
    }
}

list_structure *Linearisation (list_structure *list, list_structure *new_list)
{
    size_t size = 0;
    size_t needed_index = 0;
    while (list->next[size] != 0) 
    {
        size++;
    }
    size +=2;
    ListConstructor (new_list, size);
    for (size_t i = 0; i < size; i++)
    {
        new_list->data[i] = list->data[needed_index];
        needed_index = list->next[needed_index];
        if (i > 0) new_list->prev[i] = i - 1;
        if (i < size - 1) new_list->next[i] = i + 1;
    }
    new_list->prev[0] = size - 1;
    new_list->next[size - 1] = 0;
    new_list->free = 0;
    return new_list;
}
