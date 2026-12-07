#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

char stack[100];
int top = -1;

void push(char x)
{
    stack[++top] = x;
}

char pop()
{
    return stack[top--];
}

int priority(char x)
{
    if (x == '+' || x == '-')
        return 1;
    if (x == '*' || x == '/' || x == '%')
        return 2;
    return 0;
}

int main()
{
    char infix[100], postfix[100];
    int i, j = 0;

    printf("Enter infix expression: ");
    scanf("%99s", infix);

    // Check balanced parentheses
    int count = 0;

    for (i = 0; infix[i] != '\0'; i++)
    {
        if (infix[i] == '(')
            count++;
        else if (infix[i] == ')')
            count--;

        if (count < 0)
            break;
    }

    if (count != 0)
    {
        printf("Unbalanced parentheses");
        return 0;
    }

    // Infix to Postfix
    top = -1;

    printf("\n--- Conversion ---\n");

    for (i = 0; infix[i] != '\0'; i++)
    {
        char ch = infix[i];

        if (isdigit(ch))
            postfix[j++] = ch;

        else if (ch == '(')
            push(ch);

        else if (ch == ')')
        {
            while (top != -1 && stack[top] != '(')
                postfix[j++] = pop();

            pop();
        }

        else
        {
            while (top != -1 && priority(stack[top]) >= priority(ch))
                postfix[j++] = pop();

            push(ch);
        }

        printf("Token: %c | Stack: ", ch);
        for (int k = 0; k <= top; k++)
            printf("%c ", stack[k]);
        printf("\n");
    }

    while (top != -1)
        postfix[j++] = pop();

    postfix[j] = '\0';

    printf("\nPostfix: ");
    for (i = 0; postfix[i] != '\0'; i++)
        printf("%c ", postfix[i]);

    // Postfix Evaluation
    int value[100], t = -1;

    printf("\n\n--- Evaluation ---\n");

    for (i = 0; postfix[i] != '\0'; i++)
    {
        char ch = postfix[i];

        if (isdigit(ch))
            value[++t] = ch - '0';

        else
        {
            int b = value[t--];
            int a = value[t--];

            switch (ch)
            {
                case '+': value[++t] = a + b; break;
                case '-': value[++t] = a - b; break;
                case '*': value[++t] = a * b; break;
                case '/': value[++t] = a / b; break;
                case '%': value[++t] = a % b; break;
            }
        }

        printf("Token: %c | Stack: ", ch);
        for (int k = 0; k <= t; k++)
            printf("%d ", value[k]);
        printf("\n");
    }

    printf("\nResult = %d\n", value[t]);

    return 0;
}
