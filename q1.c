#include <stdio.h>
#include <string.h>
#define maxbooks 100

void addingBook(int isbns[], char titles[][100], float prices[], int quantities[], int *books)
{
    if (*books >= maxbooks)
    {
        printf("\nCannot add more books; the maximum has been reached.");
        return;
    }

    int isbn;
    printf("\nPlease enter the ISBN: ");
    scanf("%d", &isbn);

    for (int i = 0; i < *books; i++)
    {
        if (isbns[i] == isbn)
        {
            printf("\nDuplicate ISBN has been entered. Please add a different one.");
            return;
        }
    }

    char title[100];
    printf("\nPlease enter the title of the book: ");
    getchar();
    fgets(title, sizeof(title), stdin);
    title[strcspn(title, "\n")] = '\0';

    float price;
    printf("\nPlease enter the price of the book: ");
    scanf("%f", &price);

    int quantity;
    printf("\nPlease enter the quantity: ");
    scanf("%d", &quantity);

    isbns[*books] = isbn;
    strcpy(titles[*books], title);
    prices[*books] = price;
    quantities[*books] = quantity;

    (*books)++;
    printf("\nThe book has been added.\n");
}

void sale(int isbns[], char titles[][100], float prices[], int quantities[], int books)
{
    if (books == 0)
    {
        printf("\nThere are no books present.");
        return;
    }

    int quantsold, isbn;
    printf("\nPlease enter the ISBN of the book: ");
    scanf("%d", &isbn);
    printf("\nPlease enter the amount of books sold: ");
    scanf("%d", &quantsold);

    for (int i = 0; i < books; i++)
    {
        if (isbns[i] == isbn)
        {
            if (quantities[i] >= quantsold)
            {
                quantities[i] -= quantsold;
                printf("\nPurchase has been completed and the remaining books are %d.", quantities[i]);
            }
            else
            {
                printf("\nThe purchase is not completed because only %d are in stock.", quantities[i]);
            }
            return;
        }
    }

    printf("\nThe book with ISBN %d could not be found.\n", isbn);
}

void low_stockreport(int quantities[], int books, int isbns[])
{
    printf("\nLow Stock Report:\n");
    for (int i = 0; i < books; i++)
    {
        if (quantities[i] < 5)
        {
            printf("The book with ISBN %d is low on stock: only %d remaining.\n", isbns[i], quantities[i]);
        }
    }
}

void mainmenu(int *choice, int *bookcount, int isbns[], char titles[][100], float prices[], int quantities[])
{
    do
    {
        printf("\nMenu:\n");
        printf("1. Add a book\n");
        printf("2. Process a sale\n");
        printf("3. Generate low stock report\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", choice);

        if (*choice > 4 || *choice < 1)
        {
            printf("\nYou have entered a wrong choice.");
            continue;
        }

        switch (*choice)
        {
        case 1:
            addingBook(isbns, titles, prices, quantities, bookcount);
            break;
        case 2:
            sale(isbns, titles, prices, quantities, *bookcount);
            break;
        case 3:
            low_stockreport(quantities, *bookcount, isbns);
            break;
        case 4:
            printf("Exiting...\n");
            break;
        default:
            printf("Invalid choice. Please try again.\n");
            break;
        }
    } while (*choice != 4);
}

int main()
{
    int isbns[maxbooks];
    char titles[maxbooks][100];
    float prices[maxbooks];
    int quantities[maxbooks];
    int bookcounter = 0;
    int choice;

    mainmenu(&choice, &bookcounter, isbns, titles, prices, quantities);

    return 0;
}