#include <stdio.h>
#include <stdlib.h>
#define NUMBER 256

int yylval;
// prototypes of functions
int T();           // factor (NUMBER or parenthesized expression)
int P();           // product-level (handles * and /)
int P1(int value);
void Z();
int E();
int E1(int value);

int yylex();
int symbol;

void next_symbol(){
    symbol=yylex();
}
void error()
{
    printf("Syntax Error\n");
    exit(1);
}
int main(){
    next_symbol();
    while(symbol!=0)
    {
        Z();
        next_symbol();
    }
    return 0;
}
void Z()
{
    printf("%d\n", E());
    if (symbol!='\n')
    {
        error();
    }
}
int E()
{
    return E1(P());
}
int E1(int value)
{
    if (symbol=='\n'||symbol==')')
        return value;
    else
    {
        if (symbol=='+')
        {
            next_symbol();
            return E1(value + P());
        }
        else if (symbol=='-')
        {
            next_symbol();
            return E1(value - P());
        }
        else
            error();
    }
}

// product-level: handles * and /
int P()
{
    return P1(T());
}

int P1(int value)
{
    if (symbol=='\n' || symbol==')' || symbol=='+' || symbol=='-')
        return value;
    else
    {
        if (symbol=='*')
        {
            next_symbol();
            return P1(value * T());
        }
        else if (symbol=='/')
        {
            next_symbol();
            int divisor = T();
            if (divisor == 0) {
                printf("Division by zero\n");
                exit(1);
            }
            return P1(value / divisor);
        }
        else
            error();
    }
    return 0;
}

int T()
{
    if (symbol==NUMBER)
    {
        int value = yylval;
        next_symbol();
        return value;
    }
    else if (symbol=='(')
    {
        next_symbol();
        int value = E();
        if (symbol==')')
        {
            next_symbol();
            return value;
        }
        else
            error();
    }
    else
        error();
    return 0;
}

int yywrap(void) { return 1; }

