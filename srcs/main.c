#include "push_swap.h"

static void    data_init(t_data *data)
{
    int i;

    data->a = NULL;
    data->b = NULL;
    data->strategy = ADAPTIVE;
    data->bench = 0;
    i = 0;
    while (i < 11)
        data->op[i++] = 0;
}

void    run(t_data *data, double disorder)
{
    if (data->strategy == SIMPLE)
		sort_simple(data);
	else if (data->strategy == MEDIUM)
		sort_medium(data);
	else if (data->strategy == COMPLEX)
		sort_complex(data);
	else
		sort_adaptive(data, disorder);
    if (data->bench)
    {
        print_disorder(disorder);
		print_strategy(data->strategy, disorder);
		print_counts(data->op);
    }
}

int main(int argc, char **argv)
{
    t_data  data;
    double  disorder;

    data_init(&data);
    parse_args(argc, argv, &data);
    disorder = compute_disorder(data.a);
    assign_ranks(data.a);
    if (disorder > 0)
        run(&data, disorder);
    return (0);
}