#include <stdio.h>
#define NUMBER 256

int yylval;
//prototypes of functions
int T();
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
    printf("Syntax Error");
}
void main(){
    next_symbol();
    while(symbol!=0)
    {
        Z();
        next_symbol();
    }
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
    return E1(T());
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
            return E1(T()+value);
        }
        else if (symbol=='-')
        {
            next_symbol();
            return E1(value - T());
        }
        else
            error();
    }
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
}

