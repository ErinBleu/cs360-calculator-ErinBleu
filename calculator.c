#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "calculator.h"

/**********************************************************
 * functions for the operand stack
 **********************************************************/

// Initialize the stack with a given capacity
void stack_init(operand_stack *s, int capacity)
{

    
    // Allocate memory for 'capacity' doubles
    s->values = (double *)malloc(sizeof(double) * capacity);

    // If malloc fails, make stack safe but empty
    if (s->values == NULL)
    {
        s->size = 0;
        s->capacity = 0;
        return;
    }

    s->size = 0;
    s->capacity = capacity;

    
}


// push val onto the stack, growing the stack if needed
void stack_push(operand_stack *s, double val)
{
    /* Defensive: if stack_init was never called, allocate now */
    if (s->values == NULL || s->capacity <= 0)
    {
        s->capacity = 4;
        s->size = 0;
        s->values = malloc(sizeof(double) * s->capacity);
        if (s->values == NULL)
            return;   // allocation failed
    }

    /* Grow stack if full */
    if (s->size >= s->capacity)
    {
        int new_capacity = s->capacity * 2;
        double *new_values = realloc(s->values, sizeof(double) * new_capacity);
        if (new_values == NULL)
            return;
        s->values = new_values;
        s->capacity = new_capacity;
    }

    s->values[s->size++] = val;
}


// pop a value off the top of the stack, returning ERROR_VALUE if the stack
// is empty.
double stack_pop(operand_stack *s)
{
    //Check if the stack is empty
    if(s->size == 0)
    {
        return ERROR_VALUE;
    }

    //Decrease size and return the top value
    s->size--;
    return s->values[s->size];
}

// return the value on top of the stack without popping it. Returns
// ERROR_VALUE if the stack is empty.
double stack_peek(operand_stack *s)
{

    //Check if stack is empty
    if (s->size == 0)
    {
        return ERROR_VALUE;
    }
    
    //Return the top value without removing it
    return s->values[s->size - 1];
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
    vl->vars = (variable *)malloc(sizeof(variable) * capacity);
    if (vl->vars == NULL)   
    {
        vl->size = 0;
        vl->capacity = 0;
        return;
    }

    vl->size = 0;
    vl->capacity = capacity;
}


// store a value with a name, overwriting any previous value. This may cause
// the list to grow if it's already full.
void variable_list_store(variable_list *vl, char *name, double value)
{
    /* Defensive: if variable_list_init was never called, allocate now */
    if (vl->vars == NULL || vl->capacity <= 0)
    {
        vl->capacity = 4;
        vl->size = 0;
        vl->vars = malloc(sizeof(variable) * vl->capacity);
        if (vl->vars == NULL)
            return;
    }

    /* Overwrite if name already exists */
    for (int i = 0; i < vl->size; i++)
    {
        if (strncmp(vl->vars[i].name, name, MAX_VAR_SIZE) == 0)
        {
            vl->vars[i].value = value;
            return;
        }
    }

    /* Grow list if full */
    if (vl->size >= vl->capacity)
    {
        int new_capacity = vl->capacity * 2;
        variable *new_vars = realloc(vl->vars, sizeof(variable) * new_capacity);
        if (new_vars == NULL)
            return;
        vl->vars = new_vars;
        vl->capacity = new_capacity;
    }

    strncpy(vl->vars[vl->size].name, name, MAX_VAR_SIZE);
    vl->vars[vl->size].name[MAX_VAR_SIZE] = '\0';
    vl->vars[vl->size].value = value;
    vl->size++;
}


// fetch a variable by name or return ERROR_VALUE if it's undefined.
double variable_list_fetch(variable_list *vl, char *name)
{
    //check each variable stored in the list
    for (int i = 0; i < vl->size; i++)
    {
        //compare input name to stored variable name
        if (strncmp(vl->vars[i].name, name, MAX_VAR_SIZE) == 0)
        {
            //If found, return the value
            return vl->vars[i].value;
        }
    }
    //If no match found, return error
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
    stack_init(&c->stack, stack_size);
    variable_list_init(&c->vars, num_vars);
}


// get the value on top of the operand stack without changing the stack.
double calculator_display(calculator *c)
{
    return stack_peek(&c->stack);
}

// push an operand on to the stack.
void calculator_push(calculator *c, double val)
{
    //Call the stack_push function on the calc stack
    stack_push(&c->stack, val);
}

// pop an operand from the stack and return the value. Returns
double calculator_pop(calculator *c)
{
    //Delegate to the stack_pop function, already handles empty stack check
    return stack_pop(&c->stack);
}

// store the value at the top of the stack into a varaible. Leaves the stack
// as it was - does not pop the value. Returns the value that was stored.
double calculator_store(calculator *c, char *var_name)
{
    //Get the top value on the stack without removing it
    double val = stack_peek(&c->stack);

    //If the stack is empty, return error
    if (val == ERROR_VALUE)
    {
        return ERROR_VALUE;
    }
    
    //Store the value in the variable list under the given name
    variable_list_store(&c->vars, var_name, val);

    //Return the value that was stored
    return val;
}

// fetch the value of a variable, push it onto the stack, and return it. May result in 
// ERROR_VALUE if the variable is undefined.
double calculator_fetch(calculator *c, char *var_name)
{

    //Look up the value of the variable by name
    double val = variable_list_fetch(&c->vars, var_name);

    //If the variable is not ddefined, return error
    if (val == ERROR_VALUE)
    {
        return ERROR_VALUE;
    }
    
    //Push the fetched value onto the stack
    stack_push(&c->stack, val);

    //Return the value that was pushed
    return val;
}

// pop the top two values on the stack, add them, push the result, and
// return it.
double calculator_add(calculator *c)
{
    //Pop the top two values from the stack
    double b = stack_pop(&c->stack);
    double a = stack_pop(&c->stack);

    //If either pop failed, return error value
    if (a == ERROR_VALUE || b == ERROR_VALUE)
    {
        return ERROR_VALUE;
    }

    //add the two values
    double result = a + b;

    //Push the result back oonto the stack
    stack_push(&c->stack, result);

    //Return result
    return result;
}

// pop the top two values on the stack, subtact them, push the result, and
// return it. The top value on the stack is subtracted from the value below it.
double calculator_subtract(calculator *c)
{

    //Pop the top two values from the stack
    double b = stack_pop(&c->stack); //Top of stack
    double a = stack_pop(&c->stack); //Below top 

    //If either pop failed, return error value
    if (a == ERROR_VALUE || b == ERROR_VALUE)
    {
        return ERROR_VALUE;
    }
    

    //Subtract a - b
    double result = a - b;

    //Push the result back on the stack
    stack_push(&c->stack, result);

    return result;
}

// pop the top two values on the stack, multiply them, push the result, and return it.

double calculator_multiply(calculator *c)
{

    //Pop two values from stack
    double b = stack_pop(&c->stack);
    double a = stack_pop(&c->stack);

    //If either pop failed return error
    if (a == ERROR_VALUE || b == ERROR_VALUE)
    {
        return ERROR_VALUE;
    }
    
    //Multiply both sides
    double result = a * b;

    //Push the result back on the stack
    stack_push(&c->stack, result);

    //Return result
    return result;
}

// pop the top two values on the stack, divide them, push the result, and
// return it. The top value on the stack is divided into the value below it.
double calculator_divide(calculator *c)
{

    //Pop two values from the stack
    double b = stack_pop(&c->stack);
    double a = stack_pop(&c->stack);

    //If either pop failed return error
    if (a == ERROR_VALUE || b == ERROR_VALUE)
    {
        return ERROR_VALUE;
    }

    //Do not want division by zero
    if (b == 0)
    {
        return ERROR_VALUE;
    }
    
    //Perform the division
    double result = a / b;

    //push the result back on the stack
    stack_push(&c->stack, result);

    return result;
}
