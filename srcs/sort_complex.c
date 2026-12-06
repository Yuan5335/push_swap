#include "push_swap.h"

static int count_bits(int n)
{
    int count;

    count = 0;
    while (n > 0)
    {
        n /= 2;
        count++;
    }
    return (count);
}

void    sort_complex(t_data *data)
{
    int bits_count;
    int size;
    int i;
    int j;

    size = stack_size(data->a);
    bits_count = count_bits(size - 1);
    i = 0;
    while (i < bits_count)
    {
        j = 0;
        while (j < size)
        {
            if ((data->a->index >> i) & 1)
                ra(data);
            else
                pb(data);
            j++;
        }
        while (data->b)
            pa(data);
        i++;
    }
}
