#include "push_swap.h"

void    sort_adaptive(t_data   *data, double disorder)
{
    if (disorder < 0.2)
        sort_simple(data);
    else if (disorder < 0.5)
        sort_medium(data);
    else
        sort_complex(data);
}