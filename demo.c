/* main function for running the calculator demo */

#include <stdio.h>
#include "calculator.h"

void demo_stack()
{
    printf("hello world\n");
    operand_stack ops;
    stack_init(&ops, 10);
    stack_push(&ops, 3.14);
    stack_push(&ops, 69);

    double d = stack_pop(&ops);
    printf("popped: %g\n", d);

    /*
    for (int i = 0; i < 12; i++)
    {
        stack_push(&ops, i * i);
    }
    */

    stack_dump(&ops);
}

void demo_vars()
{
    variable_list vl;
    variable_list_init(&vl, 10);

    variable_list_store(&vl, "one", 1.0);
    printf("variable 'one': %g\n", variable_list_fetch(&vl, "one"));
    variable_list_store(&vl, "one", 69.0);
    printf("again variable 'one': %g\n", variable_list_fetch(&vl, "one"));

    for (int i = 0; i < 12; i++)
    {
        char var_name[100];
        sprintf(var_name, "var-%d", i);
        variable_list_store(&vl, var_name, i * i);
    }

    variable_list_dump(&vl);
}

void demo_calc()
{
    calculator calc;
    calculator_init(&calc, 10, 10);
    calculator_push(&calc, 3.14);
    printf("popped from calculator: %g\n", calculator_pop(&calc));

    calculator_push(&calc, 66.0);
    calculator_push(&calc, 600.6);
    printf("result of add: %g\n", calculator_add(&calc));
    printf("display: %g\n", calculator_display(&calc));

    calculator_push(&calc, 600);
    printf("result of subtract: %g\n", calculator_subtract(&calc));
    printf("display: %g\n", calculator_display(&calc));

    calculator_push(&calc, 111);
    printf("result of multiply: %g\n", calculator_multiply(&calc));
    printf("display: %g\n", calculator_display(&calc));

    calculator_push(&calc, 100);
    calculator_push(&calc, 3);
    printf("result of divide: %g\n", calculator_divide(&calc));
    printf("display: %g\n", calculator_display(&calc));

    calculator_store(&calc, "x");
    calculator_push(&calc, 100);
    calculator_fetch(&calc, "x");
    printf("display: %g\n", calculator_display(&calc));
    stack_dump(&calc.stack);
}

int main(int argc, char **argv)
{
    demo_stack();
    demo_vars();
    demo_calc();
}
