#include "push_swap.h"

int find_pos(t_stack *a, int value)
{
    int i;

    i = 0;
    while (a)
    {
        if (a->value == value)
            return (i);
        i++;
        a = a->next;
    }
    return (0);
}

void    bring_to_top_a(t_data *data, int min)
{
    int pos;
    int size;

    size = stack_size(data->a);
    while (data->a->value != min)
    {
        pos = find_pos(data->a, min);
        if (pos <= size / 2)
            ra(data);
        else
            rra(data);
    }
}

int find_min(t_stack *a)
{
    int min;

    min = a->value;
    while (a)
    {
        if (min > a->value)
            min = a->value;
        a = a->next;
    }
    return (min);
}

void    sort_simple(t_data *data)
{
    int     min;

    while (data->a)
    {
        min = find_min(data->a);
        bring_to_top_a(data, min);
        pb(data);
    }
    while (data->b)
        pa(data);
}