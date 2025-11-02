
#include "unity/unity.h"
#include "calculator.h"

#define DEFAULT_SIZE 10

operand_stack ops;
variable_list vl;

void setUp(void)
{
    stack_init(&ops, DEFAULT_SIZE);
    variable_list_init(&vl, DEFAULT_SIZE);
}

void tearDown(void)
{
    // clean stuff up here
    // could add a destructor to stack
}

/**** operand_stack tests ****/
void test_stack_push_should_push_values(void)
{
    /* assume stack_peek works, too */
    stack_push(&ops, 3.14);
    double observed = stack_peek(&ops);
    TEST_ASSERT_EQUAL_DOUBLE(3.14, observed);

    stack_push(&ops, 22.7);
    observed = stack_peek(&ops);
    TEST_ASSERT_EQUAL_DOUBLE(22.7, observed);
}

void test_stack_pop_should_work(void)
{
    /* assume stack_peek works, too */
    stack_push(&ops, 3.14);
    stack_push(&ops, 22.7);

    double observed = stack_pop(&ops);
    TEST_ASSERT_EQUAL_DOUBLE(22.7, observed);
    observed = stack_pop(&ops);
    TEST_ASSERT_EQUAL_DOUBLE(3.14, observed);
}

void test_stack_push_should_grow_stack(void)
{
    int i; /* not local to for loop */
    for (i = 0; i < (DEFAULT_SIZE + 3); i++)
    {
        stack_push(&ops, i);
    }

    for (int j = i - 1; j > 0; j--)
    {
        double observed = stack_pop(&ops);
        TEST_ASSERT_EQUAL_DOUBLE(j, observed);
    }
}

void test_stack_peek_and_pop_should_return_error_empty(void)
{
    double observed = stack_peek(&ops);
    TEST_ASSERT_EQUAL_DOUBLE(ERROR_VALUE, observed);

    observed = stack_pop(&ops);
    TEST_ASSERT_EQUAL_DOUBLE(ERROR_VALUE, observed);
}

/**** variable_list tests ****/
void test_var_list_store_should_work(void)
{
    variable_list_store(&vl, "pi", 3.14);
    double observed = variable_list_fetch(&vl, "pi");

    TEST_ASSERT_EQUAL_DOUBLE(3.14, observed);
}

void test_var_list_should_overwrite(void)
{
    variable_list_store(&vl, "pi", 3.14);
    variable_list_store(&vl, "pi", 13.0);
    double observed = variable_list_fetch(&vl, "pi");

    TEST_ASSERT_EQUAL_DOUBLE(13.0, observed);
}

void test_var_list_should_resize(void)
{
    /* put in a lot of values */
    for (int i = 0; i < DEFAULT_SIZE + 5; i++)
    {
        char var_name[MAX_VAR_SIZE * 2];
        sprintf(var_name, "var-%d", i);
        variable_list_store(&vl, var_name, i * i);
    }
    /* read them back and check them */
    for (int i = 0; i < DEFAULT_SIZE + 5; i++)
    {
        char var_name[MAX_VAR_SIZE * 2];
        sprintf(var_name, "var-%d", i);
        double observed = variable_list_fetch(&vl, var_name);

        TEST_ASSERT_EQUAL_DOUBLE(i * i, observed);
    }
}

/**** calculator tests ****/
void test_calculator_init_and_display_empty(void)
{
    calculator calc;
    calculator_init(&calc, DEFAULT_SIZE, DEFAULT_SIZE);
    double observed = calculator_display(&calc);
    TEST_ASSERT_EQUAL_DOUBLE(ERROR_VALUE, observed);
}

void test_calculator_push_and_pop(void)
{
    calculator calc;
    calculator_init(&calc, DEFAULT_SIZE, DEFAULT_SIZE);

    calculator_push(&calc, 2.5);
    TEST_ASSERT_EQUAL_DOUBLE(2.5, calculator_display(&calc));

    calculator_push(&calc, 7.3);
    TEST_ASSERT_EQUAL_DOUBLE(7.3, calculator_display(&calc));

    TEST_ASSERT_EQUAL_DOUBLE(7.3, calculator_pop(&calc));
    TEST_ASSERT_EQUAL_DOUBLE(2.5, calculator_display(&calc));

    TEST_ASSERT_EQUAL_DOUBLE(2.5, calculator_pop(&calc));
    TEST_ASSERT_EQUAL_DOUBLE(ERROR_VALUE, calculator_pop(&calc));
}

void test_calculator_add_two_values(void)
{
    calculator calc;
    calculator_init(&calc, DEFAULT_SIZE, DEFAULT_SIZE);

    calculator_push(&calc, 2.0);
    calculator_push(&calc, 3.0);
    double result = calculator_add(&calc);
    TEST_ASSERT_EQUAL_DOUBLE(5.0, result);
    TEST_ASSERT_EQUAL_DOUBLE(5.0, calculator_display(&calc));
}

void test_calculator_subtract_two_values(void)
{
    calculator calc;
    calculator_init(&calc, DEFAULT_SIZE, DEFAULT_SIZE);

    calculator_push(&calc, 10.0);
    calculator_push(&calc, 4.0);
    double result = calculator_subtract(&calc);
    /* Expect RPN semantics: (10, 4) -> 10 - 4 = 6 */
    TEST_ASSERT_EQUAL_DOUBLE(6.0, result);
    TEST_ASSERT_EQUAL_DOUBLE(6.0, calculator_display(&calc));
}

void test_calculator_multiply_two_values(void)
{
    calculator calc;
    calculator_init(&calc, DEFAULT_SIZE, DEFAULT_SIZE);

    calculator_push(&calc, 1.5);
    calculator_push(&calc, 4.0);
    double result = calculator_multiply(&calc);
    TEST_ASSERT_EQUAL_DOUBLE(6.0, result);
    TEST_ASSERT_EQUAL_DOUBLE(6.0, calculator_display(&calc));
}

void test_calculator_divide_two_values(void)
{
    calculator calc;
    calculator_init(&calc, DEFAULT_SIZE, DEFAULT_SIZE);

    calculator_push(&calc, 22.0);
    calculator_push(&calc, 7.0);
    double result = calculator_divide(&calc);
    /* 22 / 7 ≈ 3.142857142857 */
    TEST_ASSERT_DOUBLE_WITHIN(1e-9, 22.0 / 7.0, result);
    TEST_ASSERT_DOUBLE_WITHIN(1e-9, 22.0 / 7.0, calculator_display(&calc));
}

void test_calculator_store_should_save_to_variable(void)
{
    calculator calc;
    calculator_init(&calc, DEFAULT_SIZE, DEFAULT_SIZE);

    calculator_push(&calc, 3.14159);
    double result = calculator_store(&calc, "pi");

    /* store should return the value stored */
    TEST_ASSERT_EQUAL_DOUBLE(3.14159, result);

    /* stack top should remain unchanged (peek, not pop) */
    TEST_ASSERT_EQUAL_DOUBLE(3.14159, calculator_display(&calc));

    /* verify variable was stored correctly */
    double fetched = variable_list_fetch(&calc.vars, "pi");
    TEST_ASSERT_EQUAL_DOUBLE(3.14159, fetched);
}

void test_calculator_fetch_should_push_variable_value(void)
{
    calculator calc;
    calculator_init(&calc, DEFAULT_SIZE, DEFAULT_SIZE);

    /* store a value in a variable first */
    calculator_push(&calc, 42.0);
    calculator_store(&calc, "answer");

    /* clear stack */
    calculator_pop(&calc);

    /* fetch should push variable value onto stack */
    double result = calculator_fetch(&calc, "answer");
    TEST_ASSERT_EQUAL_DOUBLE(42.0, result);
    TEST_ASSERT_EQUAL_DOUBLE(42.0, calculator_display(&calc));
}

void test_calculator_store_should_overwrite_existing(void)
{
    calculator calc;
    calculator_init(&calc, DEFAULT_SIZE, DEFAULT_SIZE);

    /* store initial value */
    calculator_push(&calc, 100.0);
    calculator_store(&calc, "x");

    /* store new value with same name */
    calculator_pop(&calc);
    calculator_push(&calc, 200.0);
    calculator_store(&calc, "x");

    /* verify variable was updated */
    calculator_pop(&calc);
    double result = calculator_fetch(&calc, "x");
    TEST_ASSERT_EQUAL_DOUBLE(200.0, result);
}

void test_calculator_store_and_fetch_multiple_variables(void)
{
    calculator calc;
    calculator_init(&calc, DEFAULT_SIZE, DEFAULT_SIZE);

    /* store multiple variables */
    calculator_push(&calc, 1.0);
    calculator_store(&calc, "a");
    calculator_pop(&calc);

    calculator_push(&calc, 2.0);
    calculator_store(&calc, "b");
    calculator_pop(&calc);

    calculator_push(&calc, 3.0);
    calculator_store(&calc, "c");
    calculator_pop(&calc);

    /* fetch them in different order */
    calculator_fetch(&calc, "c");
    TEST_ASSERT_EQUAL_DOUBLE(3.0, calculator_display(&calc));

    calculator_fetch(&calc, "a");
    TEST_ASSERT_EQUAL_DOUBLE(1.0, calculator_display(&calc));

    calculator_fetch(&calc, "b");
    TEST_ASSERT_EQUAL_DOUBLE(2.0, calculator_display(&calc));
}

int main(void)
{
    UNITY_BEGIN();

    /* operand stack tests */
    RUN_TEST(test_stack_push_should_push_values);
    RUN_TEST(test_stack_pop_should_work);
    RUN_TEST(test_stack_push_should_grow_stack);
    RUN_TEST(test_stack_peek_and_pop_should_return_error_empty);

    /* variable list tests */
    RUN_TEST(test_var_list_store_should_work);
    RUN_TEST(test_var_list_should_overwrite);
    RUN_TEST(test_var_list_should_resize);

    /* calculator tests */
    RUN_TEST(test_calculator_init_and_display_empty);
    RUN_TEST(test_calculator_push_and_pop);
    RUN_TEST(test_calculator_add_two_values);
    RUN_TEST(test_calculator_subtract_two_values);
    RUN_TEST(test_calculator_multiply_two_values);
    RUN_TEST(test_calculator_divide_two_values);
    RUN_TEST(test_calculator_store_should_save_to_variable);
    RUN_TEST(test_calculator_fetch_should_push_variable_value);
    RUN_TEST(test_calculator_store_should_overwrite_existing);
    RUN_TEST(test_calculator_store_and_fetch_multiple_variables);

    return UNITY_END();
}
