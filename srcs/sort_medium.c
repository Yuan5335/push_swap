#include "push_swap.h"

void    bring_to_top_b(t_data *data, int max)
{
    int size;
    int pos;

    size = stack_size(data->b);
    while (data->b->value != max)
    {
        pos = find_pos(data->b, max);
        if (pos <= size / 2)
            rb(data);
        else
            rrb(data);
    }
}

int find_max(t_stack *a)
{
    int max;

    max = a->value;
    while (a)
    {
        if (max < a->value)
            max = a->value;
        a = a->next;
    }
    return (max);
}

static void    sort_medium1(t_data *data, int  chunksize)
{
    int limit;

    limit = chunksize;
    while (data->a)
    {
        if (data->a->index < limit)
            pb(data);
        else
            ra(data);
        if (stack_size(data->b) == limit)
            limit += chunksize;
    }
}
static void    sort_medium2(t_data *data)
{
    int max;
    while (data->b)
    {
        max = find_max(data->b);
        bring_to_top_b(data, max);
        pa(data);
    }
}
void    sort_medium(t_data  *data)
{
    int chunksize;

    chunksize = 3 * square_root(stack_size(data->a)) / 2;
    sort_medium1(data, chunksize);
    sort_medium2(data);
}