#include "push_swap.h"

double  compute_disorder(t_stack *a)
{
    int     mistakes;
    int     total_pairs;
    t_stack *node;

    if (!a || !a->next)
        return (0);
    mistakes = 0;
    total_pairs = 0;
    while (a && a->next)
    {
        node = a->next;
        while (node)
        {
            total_pairs++;
            if (a->value > node->value)
                mistakes++;
            node = node->next;
        }
        a = a->next;
    }
    return ((double)mistakes / total_pairs);
}

void    assign_ranks(t_stack *a)
{
    t_stack *current;
    t_stack *node;
    int     count;

    current = a;
    while (current)
    {
        node = a;
        count = 0;
        while (node)
        {
            if (current->value > node->value)
                count++;
            node = node->next;
        }
        current->index = count;
        current = current->next;
    }
}


int square_root(int n)
{
    int i;

    i = 0;
    while (i * i <= n)
        i++;
    return (i - 1);
}