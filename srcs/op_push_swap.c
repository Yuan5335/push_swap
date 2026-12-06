#include "push_swap.h"

void    pa(t_data *data)
{
    push(&data->b, &data->a);
    data->op[0]++;
    ft_putstr_fd("pa\n", 1);
}

void    pb(t_data *data)
{
    push(&data->a, &data->b);
    data->op[1]++;
    ft_putstr_fd("pb\n", 1);
}

void    sa(t_data *data)
{
    swap(&data->a);
    data->op[2]++;
    ft_putstr_fd("sa\n", 1);
}

void    sb(t_data *data)
{
    swap(&data->b);
    data->op[3]++;
    ft_putstr_fd("sb\n", 1);
}
void    ss(t_data *data)
{
    swap(&data->a);
    swap(&data->b);
    data->op[4]++;
    ft_putstr_fd("ss\n", 1);
}