[![Open in Codespaces](https://classroom.github.com/assets/launch-codespace-2972f46106e565e64193e422d61a12cf1da4916b45550586e14ef0a7c637dd04.svg)](https://classroom.github.com/open-in-codespaces?assignment_repo_id=21427801)
# Reverse Polish Notation (RPN) Calculator

In this lab you will implement a simple 
[RPN calculator](https://en.wikipedia.org/wiki/Reverse_Polish_notation) in C.
RPN is also known as postfix notation in that the operators come after the
operands. So for example:
```
3 4 +  --> 7
22 2 / --> 11
```

The central concept of RPN is the stack of operands. Operands are pushed
onto the stack. Operations consume operands and push the result onto the
stack. One consequence is that we don't need parentheses, but we do have to
rearrange our expression. So, for example: `3 * (4 + 5)` is computed as:
```
3 4 5      // the stack has those values in that order
+          // adds 4 and 5 and pushes 9 onto the stack
*          // multiplies 3 * 9 and push 27 on the stack
```

Our calculator will also have variables/memory to store values. Those work
by storing the value on top of the stack into a named variable or fetching
the variable and putting it on top of the stack.

# Code Structure

There are three abstract data types (ADTs) in the code: an operand stack, a
variable store, and the calculator that contains the other two.

In general, we won't obsess about error cases. There is a constant called
`ERROR_VALUE` that is returned if there are any errors.

## Operand Stack

The operand stack is a stack of doubles. It has an initial capacity. The
push operation adds a value to the stack. If the stack is already full, the
capacity will be expanded by doubling it, which requires copying the values
from the old location to the new, expanded memory location.

The pop operation removes the value on the top of the stack. If the stack is
empty, just return `ERROR_VALUE`. There is a peek operation that gets the
value on top of the stack without removing it.

## Variable List

The variable list stores named variables. 
Each variable is represented by structure called `variable` which contains
the name and the `double` value.
The variable list a simple array of these structures.

The store operation adds a variable to the list if it isn't already present.
Otherwise, it overwrites the previous value. If the list is already full,
the capacity will be expanded by doubling it, which again will require
copying the `variable`s in the old array.

The fetch operation fetchs a variable value, returning `ERROR_VALUE` if the
variable doesn't exist. For both fetch and store, just use a simple, linear
search; we don't need to worry about efficiency.

## Calculator

The calculator contains an operand stack and a variable list, both of which
have to be initialized when the calculator is initialized. The calculator
supports the following operations:

- display - show the top of the stack
- push - push a value onto the stack
- pop - pop the value from the stack
- store - store the value on the top of the stack in a variable
- fetch - fetch the value of a variable and push it on the stack
- add - add the top two values on the stack and store the result on the stack
- subtract - subtract the top two values on the stack and store the result on the stack
- multiply - multiply the top two values on the stack and store the result on the stack
- divide - divide the top two values on the stack and store the result on the stack

# Development

There are skeletons of the ADTs in `calculator.c` and `calculator.h`.
(Ideally, each ADT would be in its own file, but I thought it would be
easier to work with if they were all in the same file.)

There is a `Makefile` that will build the calculator and a demo program
using the command: `make` from the terminal or command line.

It would probably be easiest to start by implementing the operand stack,
then the variable list. After that, implementing the calculator is pretty
straightforward.

## Testing

As usual, there are some basic unit tests in `test_calculator.c`. Your
objective is to get the tests to all pass. (Again, there should be separate
test files for each ADT. So, sue me.) The tests are run with: `make test`

(The unit tests are based on a simple C unit testing framework called 
[Unity](https://github.com/ThrowTheSwitch/Unity).
The code for that lives in the `unity` directory rather than having you
install it as a package, which would be a pain.)

## Demo Program

There is a demo program that shows how the ADTs can be invoked and used. As
usual, you don't have to use it, and you're welcome to hack it up for your
own purposes to exercise your code. The demo program can be built with: 
`make demo` and run with `./demo`.

## C Library Functions

Below is a list of standard C library functions for working with memory and
strings. You don't have to use all of these, and you can use others if you
like.

- [malloc](https://devdocs.io/c/memory/malloc) - allocate a block of dynamic memory.
- [realloc](https://devdocs.io/c/memory/realloc) - reallocate a block of dynamic memory.
- [free](https://devdocs.io/c/memory/free) - free dynamic memory.
- [memcpy](https://devdocs.io/c/string/byte/memcpy) - copy memory.
- [memset](https://devdocs.io/c/string/byte/memset) - set a block of memory
  to a value, e.g., zero.
- [strncmp](https://devdocs.io/c/string/byte/strncmp) - compare string values.
- [strncpy](https://devdocs.io/c/string/byte/strncpy) - copy a string value.

I linked to documentation at [this site](https://devdocs.io/c/) that includes
documentation on the language and the standard libraries.
