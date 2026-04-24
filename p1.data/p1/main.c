//////////////////////// name :nawras yacob;;;;;;;;;;;;;;;; id:1221904;;;;;;;;;;;;;;;;;;;sec:2;;;;;;;DR:Radi Jarrar///////////////////////
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Forward declaration of types
typedef struct poly* p;
typedef struct stack* s;

// Polynomial structure definition
struct poly
{
    int coef;
    int exp;
    struct poly* next;
};

// Stack structure definition
struct stack
{
    struct poly* head;
    struct stack* next;
};

// Prototypes
void display_menu();
p createTerm(int coef, int exp);
s createStack();
void push(s sk, p poly);
void pop(s sk);
void insertTerm(p l, int coef, int exp);
s loadPolynomials(s sk);
void printpolynomial(s sk);
void sortPolynomial(p poly);
p addPolynomials(p poly1, p poly2);
p subtractPolynomials(p poly1, p poly2);
p multiplyPolynomials(p poly1, p poly2);
void printResultsToScreen(s sk);
void printResultsToFile(s sk);
// Menu display
void display_menu()
{
    printf("Menu :\n");
    printf("1- Load the polynomials file.\n");
    printf("2- Print the polynomials.\n");
    printf("3- Add the polynomials.\n");
    printf("4- Subtract the polynomials.\n");
    printf("5- Multiply the polynomials.\n");
    printf("6- Print the results to the screen.\n");
    printf("7- Print the results to file.\n");
    printf("8- Exit.\n");
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Function to create a new term (node)
p createTerm(int coef, int exp)
{
    p term = (p)malloc(sizeof(struct poly));
    if (term == NULL)
    {
        printf("Out of memory!\n");
        exit(1);
    }
    term->coef = coef;
    term->exp = exp;
    term->next = NULL;
    return term;
}
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Function to create a new stack
s createStack()
{
    s sk = (s)malloc(sizeof(struct stack));
    if (sk == NULL)
    {
        printf("Out of memory!\n");
    }
    sk->next = NULL;
    return sk;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// function push:
void push(s sk, p poly)
{
    s temp = (s)malloc(sizeof(struct stack));
    if (temp == NULL)
    {
        printf("Out of memory!\n");
    }
    temp->head = poly;
    temp->next = sk->next;
    sk->next = temp;
}
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// function pop:
void pop(s sk)
{
    if (sk == NULL || sk->next == NULL)
    {
        printf("Stack is empty\n");
        return;
    }
    s cell = sk->next;
    sk->next = sk->next->next;
    free(cell);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Function to insert a term
void insertTerm(p l, int coef, int exp)
{
    p term = createTerm(coef, exp);
    term->next = l->next;
    l->next = term;
}
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

  // sort function  descending order
void sortPolynomial(p poly)
{
    if (poly == NULL || poly->next == NULL)
        return;


    p i, j;
    for (i = poly; i != NULL; i = i->next)
    {
        for (j = i->next; j != NULL; j = j->next)
        {
            if (i->exp < j->exp)
            {
                                            // Swap coefficients and exponents
                int tempCoef = i->coef;
                int tempExp = i->exp;
                i->coef = j->coef;
                i->exp = j->exp;
                j->coef = tempCoef;
                j->exp = tempExp;
            }
        }
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// main function :
int main()
{
    s newstack=createStack();
    s stack = createStack();
    int m;
    stack = loadPolynomials(stack);

    printf("Please enter the number of operation that you want\n");
    display_menu();
    scanf("%d", &m);

    while (m != 8)
    {
        switch (m)
        {
        case 1:
            printf("loaded succ:: \n");
            printf("\n");
            if (stack->next == NULL)
            {
                stack = loadPolynomials(stack);

            }
            break;
                    case 2:
                        printf("\n");
                        printpolynomial(stack);  // Print the loaded polynomials
                        break;
                                    case 3:
                                        printf("add the tow polynomial:: \n");
                                        if (stack->next == NULL || stack->next->next == NULL)
                                        {
                                            printf("the stack dont have enof equation to add .\n");
                                        }
                                        else
                                        {
                                            p poly1 = stack->next->head;// pop the first equation
                                            pop(stack);
                                            p poly2 = stack->next->head;// pop the first equation
                                            pop(stack);
                                            p result = addPolynomials(poly1, poly2);
                                                   push(newstack, result);
                                            push(stack, result);//push the result

                                            printf("Polynomials added successfully.\n");
                                        }
                                        break;

                                                                case 4:
                                                                    printf("\n sub 2 polynomiales on the stack::..\n");
                                                                    if (stack->next == NULL || stack->next->next == NULL)
                                                                    {
                                                                        printf("the stack dont have enof equation .\n");
                                                                    }
                                                                    else
                                                                    {
                                                                                        p poly1 = stack->next->head;
                                                                                        pop(stack);
                                                                                        p poly2 = stack->next->head;
                                                                                        pop(stack);

                                                                                        p result = subtractPolynomials(poly1, poly2);

                                                                                        push(stack, result);
                                                                                        push(newstack, result);
                                                                                        printf("Polynomials subtracted successfully.\n");
                                                                                    }
                                                                                    break;
                                                                case 5:
                                                                    printf("\n make multy 2 polynomial::..\n");
                                                                    if (stack->next == NULL || stack->next->next == NULL)
                                                                    {
                                                                        printf(" no enof equation.\n");
                                                                    }
                                                                    else
                                                                    {                               // pop to poly:
                                                                        p poly1 = stack->next->head;
                                                                        pop(stack);
                                                                        p poly2 = stack->next->head;
                                                                        pop(stack);
                                                                        p result = multiplyPolynomials(poly1, poly2); //the result of xxx multy
                                                                        push(stack, result);// push to the stack
                                                                        push(newstack, result);
                                                                        printf("Polynomials multiplied successfully.\n");
                                                                    }
                                                                    break;
                                case 6:
                                    printf("\nPrinting the results to the screen...\n");
                                    printResultsToScreen(stack);
                                     printResultsToScreen(newstack);
                                    break;
                                                        case 7:
                                                            printf("\nPrinting the results to file...\n");
                                                            printResultsToFile(stack);
                                                            break;

        default:
            printf("\nInvalid operation number, please try again...\n");
        }

        printf("\nPlease enter the number of operatio\n");
        display_menu();
        scanf("%d", &m);
    }

    printf("Exit from the program...\nThank you for using this program. \n im so tired good by..\n");
    return 0;
}
///////////////////////////////////////////////////////////////////////////MY REGARDS///////////////////////////////////////////////////////////////////////////
// first function:Load the polynomials file
s loadPolynomials(s sk)
{
    FILE* input = fopen("input.txt", "r");
    if (input == NULL)
    {
        printf("canot open file;;\n");
        return sk;
    }

    char nosa[300];
    while (fgets(nosa, sizeof(nosa), input) != NULL)
    {
        p head = createTerm(0, 0);
        p current = head;
        int coefficient = 0, exponent = 0;
        int sign = 1;
        int hasCoefficient = 0;

        for (int i = 0; nosa[i] != '\0'; i++)
        {
            char ch = nosa[i];

            if (ch == '+')
            {
                sign = 1;
            }
            else if (ch == '-')
            {
                sign = -1;
            }
            else if (ch >= '0' && ch <= '9')    // Check if the character is a digit
            {
                int value = ch - '0';
                while (nosa[++i] >= '0' && nosa[i] <= '9')
                {
                    value = value * 10 + (nosa[i] - '0');
                }
                i--;

                if (!hasCoefficient)
                {
                    coefficient = sign * value;
                    hasCoefficient = 1;
                }
                else
                {
                    exponent = value;
                }
            }

            else if (ch == 'X' || ch == 'x')
            {
                if (!hasCoefficient)
                {
                    coefficient = sign * 1;
                    hasCoefficient = 1;
                }
                exponent = 1;
            }

            // When we encounter space or end of the term, add the term to the polynomial list
            if ((ch == ' ' || nosa[i + 1] == '\0' || nosa[i + 1] == '+' || nosa[i + 1] == '-') && hasCoefficient)
            {
                insertTerm(head, coefficient, exponent);
                coefficient = 0;
                exponent = 0;
                sign = 1;
                hasCoefficient = 0;
            }

        }
        push(sk, head->next);
    }
    fclose(input);
    return sk;
}
////////////////////////////////////////////////////////////////////////////////ALOT OF PEACE ///////////////////////////////////////////////////////////////
//function 2 :Print	the	polynomials
void printpolynomial(s sk)
{
    if (sk == NULL || sk->next == NULL)
    {
        printf("the stack is empty....\n");
        return;
    }

    s current = sk->next;
    while (current != NULL)
    {
        p poly = current->head;

        sortPolynomial(poly);    //sort the polynomial;;

        int firstTerm = 0;
        while (poly != NULL)
        {
            if (firstTerm)
            {
                if (poly->coef < 0)
                {
                    printf("-");
                }
                firstTerm = 0;
            }
            else
            {
                if (poly->coef > 0)
                {
                    printf("+");
                }
            }


            if (poly->exp == 0)     // Print the term
            {
                printf("%d", poly->coef);
            }
            else if (poly->exp == 1)
            {
                if (poly->coef == 1)
                    printf("x");
                else if (poly->coef == -1)
                    printf("-x");
                else
                    printf("%dx", poly->coef);
            }
            else
            {
                printf("%dx^%d", poly->coef, poly->exp);
            }
            poly = poly->next;
        }
        printf("\n");
        current = current->next;
    }
}
//////////////////////////////////////////////////////////////////////I WISH EOR U THE BEST/////////////////////////////////////////////////////////////////
// function 3:Add	the	polynomials	:
p addPolynomials(p poly1, p poly2)
{
    p result = createTerm(0, 0);
    p current = result;

    while (poly1 != NULL && poly2 != NULL)
    {
        if (poly1->exp > poly2->exp)
        {
            insertTerm(current, poly1->coef, poly1->exp);
            poly1 = poly1->next;
        }
        else if (poly1->exp < poly2->exp)
        {
            insertTerm(current, poly2->coef, poly2->exp);
            poly2 = poly2->next;
        }
        else
        {
            // If exponents are the same, add the coefficients
            int sumCoef = poly1->coef + poly2->coef;
            if (sumCoef != 0)    // We add the term only if the sum of coefficients is non-zero
            {
                insertTerm(current, sumCoef, poly1->exp);
            }
            poly1 = poly1->next;
            poly2 = poly2->next;
        }
        current = current->next;
    }

                       // If there are remaining terms in poly1, add them to result
    while (poly1 != NULL)
    {
        insertTerm(current, poly1->coef, poly1->exp);
        poly1 = poly1->next;
        current = current->next;
    }

                     // If there are remaining terms in poly2, add them to result
    while (poly2 != NULL)
    {
        insertTerm(current, poly2->coef, poly2->exp);
        poly2 = poly2->next;
        current = current->next;
    }

    return result->next;
}
//////////////////////////////////////////////////////////////////////////////////YOU  ARE MATERIAL BUTCHRT/////////////////////////////////////////////////////////////
// function 4:Subtract	the	polynomials	:
p subtractPolynomials(p poly1, p poly2)
{
    p resultHead = createTerm(0, 0);
    p result = resultHead;

    while (poly1 != NULL && poly2 != NULL)
    {
        if (poly1->exp > poly2->exp)
        {
                      // If the exponent of poly1 is greater, add poly1's term to result
            result->next = createTerm(poly1->coef, poly1->exp);
            result = result->next;
            poly1 = poly1->next;
        }
        else if (poly1->exp < poly2->exp)
        {
                    // If the exponent of poly2 is greater, subtract poly2's term from result
            result->next = createTerm(-poly2->coef, poly2->exp);
            result = result->next;
            poly2 = poly2->next;
        }
        else
        {
                      // If exponents are the same, subtract the coefficients
            int newCoef = poly1->coef - poly2->coef;
            if (newCoef != 0)
            {
                result->next = createTerm(newCoef, poly1->exp);
                result = result->next;
            }
            poly1 = poly1->next;
            poly2 = poly2->next;
        }
    }

    while (poly1 != NULL)
    {
        result->next = createTerm(poly1->coef, poly1->exp);
        result = result->next;
        poly1 = poly1->next;
    }

    while (poly2 != NULL)
    {
        result->next = createTerm(-poly2->coef, poly2->exp);
        result = result->next;
        poly2 = poly2->next;
    }
    return resultHead->next;
}
/////////////////////////////////////////////////////////////////////////////////////////THE BEST DACTOR////////////////////////////////////////////////////////////////
// function 5:Multiply	the	polynomials	:
p multiplyPolynomials(p poly1, p poly2)
{
    p result = createTerm(0, 0);
    p currentResult = result;
                      // Multiply each term of poly1 by each term of poly2
    for (p term1 = poly1; term1 != NULL; term1 = term1->next)
    {
        for (p term2 = poly2; term2 != NULL; term2 = term2->next)
        {
            int coef = term1->coef * term2->coef;   // Multiply coefficients
            int exp = term1->exp + term2->exp;      // Add exponents

                  // Insert the new term into the result polynomial
            insertTerm(currentResult, coef, exp);
            currentResult = currentResult->next;
        }
    }

    sortPolynomial(result->next); // Sort terms by exponent in descending order
    p sortedPoly = result->next;
    p prev = NULL;

    while (sortedPoly != NULL && sortedPoly->next != NULL)
    {
        if (sortedPoly->exp == sortedPoly->next->exp)
        {
                   // Combine the coefficients of terms with the same exponent
            sortedPoly->coef += sortedPoly->next->coef;

                      // Remove the next term since it's combined with the current one
            p temp = sortedPoly->next;
            sortedPoly->next = sortedPoly->next->next;
            free(temp);
        }
        else
        {
            sortedPoly = sortedPoly->next;
        }
    }

    return result->next;
}
////////////////////////////////////////////////////////////////////////////////////YOU ARE THE BEST ///////////////////////////////////////////////////////////////////////////////////
// function 6:Print	the	results	to	the	screen	:
void printResultsToScreen(s sk)
{
    if (sk == NULL || sk->next == NULL)
    {
        printf("Stack is empty;;;.\n");
        return;
    }

    printf("Result polynomial:\n");
    printpolynomial(sk);

}

//////////////////////////////////////////////////////TANKE   FOR  YOU///////////////////////////////////////////////////////////////////////////////////////////////////////
// function 7:Print	the	results	to	file:
void printResultsToFile(s sk)
{
    if (sk == NULL || sk->next == NULL)
    {
        printf("Stack is empty;;;;;.\n");
        return;
    }

    // Open the file
    FILE *output= fopen("output.txt", "w");
    if (output == NULL)
    {
        printf("canot  open  the file for writing.\n");
        return;
    }

          // Print the polynomial at the top of the stack
    fprintf(output, "Result polynomial:\n");
    s current = sk->next;
    while (current != NULL)
    {
        p poly = current->head;

                            // Sort  descending order
        sortPolynomial(poly);

        int firstTerm = 0;
        while (poly != NULL)
        {
            if (firstTerm)
            {
                if (poly->coef < 0)
                {
                    fprintf(output, "-");
                }
                firstTerm = 0;
            }
            else
            {
                if (poly->coef > 0)
                {
                    fprintf(output, "+");
                }
            }

            if (poly->exp == 0)
            {
                fprintf(output, "%d", poly->coef);
            }
            else if (poly->exp == 1)
            {
                if (poly->coef == 1)
                    fprintf(output, "x");
                else if (poly->coef == -1)
                    fprintf(output, "-x");
                else
                    fprintf(output, "%dx", poly->coef);
            }
            else
            {
                fprintf(output, "%dx^%d", poly->coef, poly->exp);
            }
            poly = poly->next;
        }
        fprintf(output, "\n");
        current = current->next;
    }

    fclose(output);   // Close the file
    printf("Results is on the  output.txt\n");
}
////////////////////////////////// BEST;;;;;;;;;;;;; DAY;;;;;;;;;;;;;;;;;FOR;;;;;;;;;;;;;U;;;;;;;;;;/////////////////////////////////////////
