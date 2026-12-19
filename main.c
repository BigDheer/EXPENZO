#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Expense structure
struct Expense
{
    int id;
    float amount;
    char category[30];
    char date[15];
    char description[100];
};

// Save expenses to a file
void saveExpenses(struct Expense expenses[], int count)
{
    FILE *fp = fopen("expenses.txt", "w");

    if (fp == NULL)
    {
        printf("Error saving expenses!\n");
        return;
    }

    for (int i = 0; i < count; i++)
    {
        fprintf(fp, "%d|%.2f|%s|%s|%s\n",
                expenses[i].id,
                expenses[i].amount,
                expenses[i].category,
                expenses[i].date,
                expenses[i].description);
    }

    fclose(fp);

    printf("Expenses saved successfully!\n");
}

// Load expenses from a file
int loadExpenses(struct Expense expenses[], int *nextId)
{
    FILE *fp = fopen("expenses.txt", "r");

    if (fp == NULL)
    {
        printf("No previous expenses found. Starting fresh!\n");
        return 0;
    }

    int count = 0;
    char line[256];

    while (count < 100 && fgets(line, sizeof(line), fp) != NULL)
    {
        int id;

        int result = sscanf(line, "%d|%f|%29[^|]|%14[^|]|%99[^\n]",
                            &id,
                            &expenses[count].amount,
                            expenses[count].category,
                            expenses[count].date,
                            expenses[count].description);

        if (result == 5)
        {
            expenses[count].id = id;
            count++;

            if (id >= *nextId)
            {
                *nextId = id + 1;
            }
        }
    }

    fclose(fp);

    printf("%d expenses loaded successfully!\n", count);

    return count;
}

// Case-insensitive string comparison
int compareIgnoreCase(char str1[], char str2[])
{
    int i = 0;

    while (str1[i] != '\0' && str2[i] != '\0')
    {
        if (tolower((unsigned char)str1[i]) !=
            tolower((unsigned char)str2[i]))
        {
            return 1;
        }

        i++;
    }

    return str1[i] - str2[i];
}

int main(void)
{
    int choice;
    int nextId = 1;
    struct Expense expenses[100];
    int count = loadExpenses(expenses, &nextId);

    do
    {
        printf("\n====================================\n");
        printf("             EXPENZO                \n");
        printf("       PERSONAL EXPENSE TRACKER     \n");
        printf("====================================\n");

        printf("1. Add New Expense\n");
        printf("2. View All Expenses\n");
        printf("3. Search Expenses\n");
        printf("4. Monthly Summary\n");
        printf("5. Delete Expense\n");
        printf("6. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            // ADD NEW EXPENSE
            case 1:
            {
                if (count >= 100)
                {
                    printf("Expense limit reached!\n");
                    break;
                }

                expenses[count].id = nextId;
                nextId++;

                printf("\n========== ADD EXPENSE ==========\n");

                printf("Enter amount: ");
                scanf("%f", &expenses[count].amount);

                getchar();

                printf("Enter category: ");
                fgets(expenses[count].category,
                      sizeof(expenses[count].category), stdin);

                expenses[count].category[
                    strcspn(expenses[count].category, "\n")] = '\0';

                printf("Enter date (DD/MM/YYYY): ");
                fgets(expenses[count].date,
                      sizeof(expenses[count].date), stdin);

                expenses[count].date[
                    strcspn(expenses[count].date, "\n")] = '\0';

                printf("Enter description: ");
                fgets(expenses[count].description,
                      sizeof(expenses[count].description), stdin);

                expenses[count].description[
                    strcspn(expenses[count].description, "\n")] = '\0';

                count++;

                saveExpenses(expenses, count);

                printf("\nExpense added successfully!\n");

                break;
            }

            // VIEW ALL EXPENSES
            case 2:
            {
                if (count == 0)
                {
                    printf("No expenses recorded yet!\n");
                }
                else
                {
                    printf("\n========== ALL EXPENSES ==========\n");

                    for (int i = 0; i < count; i++)
                    {
                        printf("ID: %d\n", expenses[i].id);
                        printf("Amount: %.2f\n", expenses[i].amount);
                        printf("Category: %s\n", expenses[i].category);
                        printf("Date: %s\n", expenses[i].date);
                        printf("Description: %s\n", expenses[i].description);
                        printf("----------------------------------\n");
                    }
                }

                break;
            }

            // SEARCH EXPENSES
            case 3:
            {
                if (count == 0)
                {
                    printf("No expenses recorded yet!\n");
                    break;
                }

                char searchCategory[30];
                int found = 0;

                printf("\nEnter category to search: ");
                getchar();

                fgets(searchCategory, sizeof(searchCategory), stdin);

                searchCategory[
                    strcspn(searchCategory, "\n")] = '\0';

                printf("Searching for: %s\n", searchCategory);

                for (int j = 0; j < count; j++)
                {
                    if (compareIgnoreCase(
                            expenses[j].category, searchCategory) == 0)
                    {
                        printf("\nMatch found!\n");
                        printf("ID: %d\n", expenses[j].id);
                        printf("Amount: %.2f\n", expenses[j].amount);
                        printf("Category: %s\n", expenses[j].category);
                        printf("Date: %s\n", expenses[j].date);
                        printf("Description: %s\n", expenses[j].description);
                        printf("----------------------------------\n");

                        found = 1;
                    }
                }

                if (!found)
                {
                    printf("\nNo expenses found for category: %s\n",
                           searchCategory);
                }

                break;
            }

            // MONTHLY SUMMARY
            case 4:
            {
                float total = 0;

                if (count == 0)
                {
                    printf("No expenses recorded yet!\n");
                    break;
                }

                printf("Number of Expenses: %d\n", count);

                for (int k = 0; k < count; k++)
                {
                    total += expenses[k].amount;
                }

                printf("Total Expenses: %.2f\n", total);

                float highest = expenses[0].amount;

                for (int k = 1; k < count; k++)
                {
                    if (expenses[k].amount > highest)
                    {
                        highest = expenses[k].amount;
                    }
                }

                printf("Highest Expense: %.2f\n", highest);

                float average = total / count;

                printf("Average Expense: %.2f\n", average);

                break;
            }

            // DELETE EXPENSE
            case 5:
            {
                if (count == 0)
                {
                    printf("No expenses recorded yet!\n");
                    break;
                }

                int deleteId;
                int deleteIndex = -1;

                printf("\nEnter the ID of the expense to delete: ");
                scanf("%d", &deleteId);

                // Find the expense
                for (int i = 0; i < count; i++)
                {
                    if (expenses[i].id == deleteId)
                    {
                        deleteIndex = i;
                        break;
                    }
                }

                // Check whether ID exists
                if (deleteIndex == -1)
                {
                    printf("Invalid expense ID!\n");
                    break;
                }

                // Shift elements to delete the expense
                for (int i = deleteIndex; i < count - 1; i++)
                {
                    expenses[i] = expenses[i + 1];
                }

                count--;

                saveExpenses(expenses, count);

                printf("Expense deleted successfully!\n");

                break;
            }

            // EXIT
            case 6:
            {
                printf("\nThank you for using EXPENZO!\n");
                break;
            }

            // INVALID CHOICE
            default:
            {
                printf("\nInvalid choice! Try again.\n");
            }
        }

    } while (choice != 6);

    return 0;
}
