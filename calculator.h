/* Definitions that are shared among various source files */

/**********************************************************
 * definitions for the operand stack
 **********************************************************/

#define ERROR_VALUE -13 // returned if a stack is empty or a variable is undefined

// a stack of operands
typedef struct
{
    double *values;
    int size;
    int capacity;
} operand_stack;

// the operations on operand_stack - see calculator.c for more info.
void stack_init(operand_stack *s, int capacity);
void stack_push(operand_stack *s, double val);
double stack_pop(operand_stack *s);
double stack_peek(operand_stack *s);
void stack_dump(operand_stack *s);

/**********************************************************
 * definitions for variable storage
 **********************************************************/
#define MAX_VAR_SIZE 10

// a named varaible - up to MAX_VAR_SIZE characters in the name
typedef struct
{
    char name[MAX_VAR_SIZE + 1];
    double value;
} variable;

// a list of variables
typedef struct
{
    variable *vars;
    int size;
    int capacity;
} variable_list;

// the operations on variable_list - see calculator.c for more info.
void variable_list_init(variable_list *vl, int capacity);
void variable_list_store(variable_list *vl, char *name, double value);
double variable_list_fetch(variable_list *vl, char *name);
void variable_list_dump(variable_list *vl);

/**********************************************************
 * definitions for calculator with stack and variables
 **********************************************************/

// a calculator instance with an operand stack and a variable list
typedef struct
{
    operand_stack stack;
    variable_list vars;
} calculator;

// the operations on calculator - see calculator.c for more info.
void calculator_init(calculator *c, int stack_size, int num_vars);
double calculator_display(calculator *c);
void calculator_push(calculator *c, double val);
double calculator_pop(calculator *c);
double calculator_store(calculator *c, char *var_name);
double calculator_fetch(calculator *c, char *var_name);
double calculator_add(calculator *c);
double calculator_subtract(calculator *c);
double calculator_multiply(calculator *c);
double calculator_divide(calculator *c);
