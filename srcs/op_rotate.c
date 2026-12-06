#include "push_swap.h"

void    ra(t_data *data)
{
    rotate(&data->a);
    data->op[5]++;
    ft_putstr_fd("ra\n", 1);
}

void    rb(t_data *data)
{
    rotate(&data->b);
    data->op[6]++;
    ft_putstr_fd("rb\n", 1);
}

void    rr(t_data *data)
{
    rotate(&data->a);
    rotate(&data->b);
    data->op[7]++;
    ft_putstr_fd("rr\n", 1);
}
