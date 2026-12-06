#include "push_swap.h"

void    rra(t_data *data)
{
    rev_rotate(&data->a);
    data->op[8]++;
    ft_putstr_fd("rra\n", 1);
}

void    rrb(t_data *data)
{
    rev_rotate(&data->b);
    data->op[9]++;
    ft_putstr_fd("rrb\n", 1);
}

void    rrr(t_data *data)
{
    rev_rotate(&data->a);
    rev_rotate(&data->b);
    data->op[10]++;
    ft_putstr_fd("rrr\n", 1);
}
