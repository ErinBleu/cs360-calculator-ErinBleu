#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "calculator.h"

/**********************************************************
 * functions for the operand stack
 **********************************************************/

// initialize a stack with a capacity
void stack_init(operand_stack *s, int capacity)
{
    s->values = (double *) malloc(sizeof(double) * capacity); //Allocate memory for the stack
    s->size = 0; //start out empty
    s->capacity = capacity;  //store intital capacity
}

// push val onto the stack, growing the stack if needed
void stack_push(operand_stack *s, double val)
{
}

// pop a value off the top of the stack, returning ERROR_VALUE if the stack
// is empty.
double stack_pop(operand_stack *s)
{
    return ERROR_VALUE;
}

// return the value on top of the stack without popping it. Returns
// ERROR_VALUE if the stack is empty.
double stack_peek(operand_stack *s)
{
    return ERROR_VALUE;
}

// dump the contents of the stack - used for debugging.
void stack_dump(operand_stack *s)
{
    printf("capacity: %d, size: %d, values: \n", s->capacity, s->size);
    for (int i = 0; i < s->size; i++)
    {
        printf("   %g\n", s->values[i]);
    }
}

/**********************************************************
 * functions for variable storage
 **********************************************************/

// initialize a variable list with a given capacity
void variable_list_init(variable_list *vl, int capacity)
{
}

// store a value with a name, overwriting any previous value. This may cause
// the list to grow if it's already full.
void variable_list_store(variable_list *vl, char *name, double value)
{
    /* look if it's already in list */
    /* add it, grown the list if needed*/
}

// fetch a variable by name or return ERROR_VALUE if it's undefined.
double variable_list_fetch(variable_list *vl, char *name)
{
    return ERROR_VALUE;
}

// dump the list of variables - useful for debugging.
void variable_list_dump(variable_list *vl)
{
    printf("varaible_list: size=%d, capacity=%d, varaiable:\n", vl->size, vl->capacity);
    for (int i = 0; i < vl->size; i++)
    {
        printf("%-14s: %g\n", vl->vars[i].name, vl->vars[i].value);
    }
}

/**********************************************************
 * functions for calculator
 **********************************************************/

// initialize the calculator with a size of the operand stack and a size for
// the variable list.
void calculator_init(calculator *c, int stack_size, int num_vars)
{
    /* initialize the stack and the variables */
}

// get the value on top of the operand stack without changing the stack.
double calculator_display(calculator *c)
{
    return ERROR_VALUE;
}

// push an operand on to the stack.
void calculator_push(calculator *c, double val)
{
}

// pop an operand from the stack and return the value. Returns
// ERROR_VALUE if the stack is empty.
double calculator_pop(calculator *c)
{
    return ERROR_VALUE;
}

// store the value at the top of the stack into a varaible. Leaves the stack
// as it was - does not pop the value. Returns the value that was stored.
double calculator_store(calculator *c, char *var_name)
{
    return ERROR_VALUE;
}

// fetch the value of a variable, push it onto the stack, and return it. May result in 
// ERROR_VALUE if the variable is undefined.
double calculator_fetch(calculator *c, char *var_name)
{
    return ERROR_VALUE;
}

// pop the top two values on the stack, add them, push the result, and
// return it.
double calculator_add(calculator *c)
{
    return ERROR_VALUE;
}

// pop the top two values on the stack, subtact them, push the result, and
// return it. The top value on the stack is subtracted from the value below it.
double calculator_subtract(calculator *c)
{
    return ERROR_VALUE;
}

// pop the top two values on the stack, add them, push the result, and
// return it.
double calculator_multiply(calculator *c)
{
    return ERROR_VALUE;
}

// pop the top two values on the stack, divide them, push the result, and
// return it. The top value on the stack is divided into the value below it.
double calculator_divide(calculator *c)
{
    return ERROR_VALUE;
}
