

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct student
{
    int Roll_no;
    char name[50];
    float percentage;
    struct student *next;
} ST;

// Function declarations
void add_studentRecord(ST **ptr);
void delete_studentRecord(ST **ptr);
void delete_by_roll(ST **ptr, int n);
void delete_by_name(ST **ptr, char *n);
void modify_studentRecord(ST **ptr);
void modify_name(ST *temp);
void modify_percentage(ST *temp);
void display_Records(ST **ptr);
void sorted_Records(ST **ptr);
void reverse_Records(ST **ptr);
void save_Records(ST **ptr);
void load_Records(ST **ptr);
void exit_Program(ST **ptr);

// Input functions
void read_name(char *name);
int read_int(void);
int compare_name(const char *a, const char *b);
float read_float(void);
char read_choice(void);
void pause_screen(void);

int main()
{
    ST *hptr = NULL;
    char choice;

    load_Records(&hptr);

    while(1)
    {
        system("clear");
        printf("\n");
        printf("       ***************************************\n");
        printf("       *  STUDENT RECORD MANAGEMENT SYSTEM   *\n");
        printf("       ***************************************\n");
        printf("       * [A] Add New Student Record          *\n");
        printf("       * [D] Delete Student Record           *\n");
        printf("       * [M] Modify Student Record           *\n");
        printf("       * [S] Show All Student Records        *\n");
        printf("       * [T] Sort Student Records            *\n");
        printf("       * [R] Reverse Student Records         *\n");
        printf("       * [V] Save Records                    *\n");
        printf("       * [E] Exit Program                    *\n");
        printf("       ***************************************\n");

        printf("\nEnter your choice: ");
        choice = read_choice();

        switch(choice)
        {
            case 'A':
                add_studentRecord(&hptr);
                break;

            case 'D':
                delete_studentRecord(&hptr);
                break;

            case 'M':
                modify_studentRecord(&hptr);
                break;

            case 'S':
                display_Records(&hptr);
                break;

            case 'T':
                sorted_Records(&hptr);
                break;

            case 'R':
                reverse_Records(&hptr);
                break;

            case 'V':
                save_Records(&hptr);
                break;

            case 'E':
                exit_Program(&hptr);
                break;

            default:
                printf("\nInvalid Choice!\n");
        }

        pause_screen();
    }

    return 0;
}

// Read one character
char read_choice(void)
{
    char ch;
    scanf(" %c", &ch);

    while(getchar() != '\n');

    if(ch >= 'a' && ch <= 'z')
        ch = ch - 32;

    return ch;
}


// Compare two names without considering uppercase/lowercase
int compare_name(const char *a, const char *b)
{
    char c1, c2;

    while(*a != '\0' && *b != '\0')
    {
        c1 = *a;
        c2 = *b;

        if(c1 >= 'A' && c1 <= 'Z')
            c1 = c1 + 32;

        if(c2 >= 'A' && c2 <= 'Z')
            c2 = c2 + 32;

        if(c1 != c2)
            return c1 - c2;

        a++;
        b++;
    }

    return (unsigned char)*a - (unsigned char)*b;
}

// Read integer
int read_int(void)
{
    int n;
    char line[100], extra;

    while(1)
    {
        if(fgets(line, sizeof(line), stdin) == NULL)
            return 0;

        if(sscanf(line, " %d %c", &n, &extra) == 1)
            return n;

        printf("Invalid input! Enter a number: ");
    }
}

// Read percentage
float read_float(void)
{
    float n;
    char line[100], extra;

    while(1)
    {
        if(fgets(line, sizeof(line), stdin) == NULL)
            return -1;

        if(sscanf(line, " %f %c", &n, &extra) == 1)
            return n;

        printf("Invalid input! Enter a number: ");
    }
}

// Read student name (spaces are allowed)
void read_name(char *name)
{
    char line[200];
    int start, end, i, length;

    while(1)
    {
        if(fgets(line, sizeof(line), stdin) == NULL)
        {
            name[0] = '\0';
            return;
        }

        // Remove remaining characters if input is longer than the buffer
        if(strchr(line, '\n') == NULL && !feof(stdin))
        {
            int ch;
            while((ch = getchar()) != '\n' && ch != EOF);
            printf("Name is too long! Enter maximum 49 characters: ");
            continue;
        }

        line[strcspn(line, "\r\n")] = '\0';

        // Remove spaces and tabs from the beginning and end
        start = 0;
        while(line[start] == ' ' || line[start] == '\t')
            start++;

        end = (int)strlen(line) - 1;
        while(end >= start && (line[end] == ' ' || line[end] == '\t'))
            end--;

        length = end - start + 1;

        if(length > 0 && length <= 49)
        {
            for(i = 0; i < length; i++)
                name[i] = line[start + i];

            name[length] = '\0';
            return;
        }

        printf("Invalid name! Enter a name (maximum 49 characters): ");
    }
}

// Pause screen
void pause_screen(void)
{
    printf("\nPress Enter to continue...");
    getchar();
}

// Add student record
void add_studentRecord(ST **ptr)
{
    ST *temp, *last;
    char ch;
    int roll = 101;

    do
    {
        temp = malloc(sizeof(ST));

        if(temp == NULL)
        {
            printf("Memory Allocation Failed!\n");
            return;
        }

        if(*ptr == NULL)
            temp->Roll_no = 101;
        else
        {
            last = *ptr;

            while(last != NULL)
            {
                if(last->Roll_no >= roll)
                    roll = last->Roll_no + 1;

                last = last->next;
            }

            temp->Roll_no = roll;
        }

        printf("\nRoll Number: %d\n", temp->Roll_no);

        printf("Enter Student Name: ");
        read_name(temp->name);

        while(1)
        {
            printf("Enter Percentage: ");
            temp->percentage = read_float();

            if(temp->percentage >= 0 && temp->percentage <= 100)
                break;

            printf("Invalid Percentage! Enter between 0 and 100.\n");
        }

        temp->next = NULL;

        if(*ptr == NULL)
            *ptr = temp;
        else
        {
            last = *ptr;

            while(last->next != NULL)
                last = last->next;

            last->next = temp;
        }

        printf("\nRecord Added Successfully!\n");

        printf("Do you want to add more (y/n)? ");
        ch = read_choice();

    }while(ch == 'Y');

}

// Delete menu
void delete_studentRecord(ST **ptr)
{
    int n;
    char name[50], ch;

    if(*ptr == NULL)
    {
        printf("\nStudent List is Empty!\n");
        return;
    }

    while(1)
    {
        printf("\n----- DELETE MENU -----\n");
        printf("[R] Delete by Roll Number\n");
        printf("[N] Delete by Student Name\n");
        printf("[B] Back\n");

        printf("\nEnter Choice: ");
        ch = read_choice();

        switch(ch)
        {
            case 'R':
                printf("Enter Roll Number: ");
                n = read_int();
                delete_by_roll(ptr, n);
                break;

            case 'N':
                printf("Enter Student Name: ");
                read_name(name);
                delete_by_name(ptr, name);
                break;

            case 'B':
                return;

            default:
                printf("Invalid Choice!\n");
        }
    }
}

// Delete by roll number
void delete_by_roll(ST **ptr, int n)
{
    ST *temp = *ptr, *prv = NULL;
    char ch;

    while(temp != NULL)
    {
        if(n == temp->Roll_no)
        {
            printf("\nRoll No: %d", temp->Roll_no);
            printf("\nName: %s", temp->name);
            printf("\nPercentage: %.2f\n", temp->percentage);

            printf("Delete this record? (Y/N): ");
            ch = read_choice();

            if(ch == 'Y')
            {
                if(temp == *ptr)
                    *ptr = temp->next;
                else
                    prv->next = temp->next;

                free(temp);
                printf("\nRecord deleted successfully!\n");
            }
            else
                printf("\nDeletion Cancelled!\n");

            return;
        }

        prv = temp;
        temp = temp->next;
    }

    printf("\nRoll Number not found!\n");
}

// Delete by name
void delete_by_name(ST **ptr, char *n)
{
    ST *temp = *ptr, *prv = NULL;
    char ch;

    while(temp != NULL)
    {
        if(compare_name(n, temp->name) == 0)
        {
            printf("\nRoll No: %d", temp->Roll_no);
            printf("\nName: %s", temp->name);
            printf("\nPercentage: %.2f\n", temp->percentage);

            printf("Delete this record? (Y/N): ");
            ch = read_choice();

            if(ch == 'Y')
            {
                if(temp == *ptr)
                    *ptr = temp->next;
                else
                    prv->next = temp->next;

                free(temp);
                printf("\nRecord deleted successfully!\n");
            }
            else
                printf("\nDeletion Cancelled!\n");

            return;
        }

        prv = temp;
        temp = temp->next;
    }

    printf("\nStudent Name not found!\n");
}

// Modify menu
void modify_studentRecord(ST **ptr)
{
    ST *temp = *ptr;
    int n;
    char ch, name[50];

    if(*ptr == NULL)
    {
        printf("\nNo Records Available!\n");
        return;
    }

    printf("\n----- MODIFY STUDENT RECORD -----\n");
    printf("[R] Search by Roll Number\n");
    printf("[N] Search by Student Name\n");
    printf("[B] Back\n");

    printf("\nEnter Choice: ");
    ch = read_choice();

    if(ch == 'B')
        return;

    if(ch == 'R')
    {
        printf("Enter Roll Number: ");
        n = read_int();

        while(temp != NULL && temp->Roll_no != n)
            temp = temp->next;
    }
    else if(ch == 'N')
    {
        printf("Enter Student Name: ");
        read_name(name);

        while(temp != NULL &&
              compare_name(temp->name, name) != 0)
            temp = temp->next;
    }
    else
    {
        printf("Invalid Choice!\n");
        return;
    }

    if(temp == NULL)
    {
        printf("\nStudent Record Not Found!\n");
        return;
    }

    printf("\nRoll No: %d", temp->Roll_no);
    printf("\nName: %s", temp->name);
    printf("\nPercentage: %.2f\n", temp->percentage);

    modify_name(temp);
}

// Modify name or percentage
void modify_name(ST *temp)
{
    char ch;

    printf("\n----- MODIFY STUDENT RECORD OPTIONS -----\n");
    printf("[N] Modify Student Name\n");
    printf("[P] Modify Percentage\n");
    printf("[B] Back\n");

    printf("\nEnter Choice: ");
    ch = read_choice();

    switch(ch)
    {
        case 'N':
        {
            char name[50];

            printf("Enter New Name: ");
            read_name(name);

            printf("Save Changes? (Y/N): ");
            ch = read_choice();

            if(ch == 'Y')
            {
                strcpy(temp->name, name);
                printf("Name Updated Successfully!\n");
            }
            else
                printf("Changes Cancelled!\n");

            break;
        }

        case 'P':
            modify_percentage(temp);
            break;

        case 'B':
            return;

        default:
            printf("Invalid Choice!\n");
    }
}

// Modify percentage
void modify_percentage(ST *temp)
{
    float percentage;
    char ch;

    while(1)
    {
        printf("Enter New Percentage: ");
        percentage = read_float();

        if(percentage >= 0 && percentage <= 100)
            break;

        printf("Invalid Percentage! Enter between 0 and 100.\n");
    }

    printf("Save Changes? (Y/N): ");
    ch = read_choice();

    if(ch == 'Y')
    {
        temp->percentage = percentage;
        printf("Percentage Updated Successfully!\n");
    }
    else
        printf("Changes Cancelled!\n");
}

// Display records
void display_Records(ST **ptr)
{
    ST *temp = *ptr;
    int count = 0;

    if(temp == NULL)
    {
        printf("\nNo Records Available!\n");
        return;
    }

    printf("\n============================================================\n");
    printf("| %-8s | %-20s | %-12s |\n",
           "Roll No", "Student Name", "Percentage");
    printf("============================================================\n");

    while(temp != NULL)
    {
        printf("| %-8d | %-20s | %10.2f%% |\n",
               temp->Roll_no, temp->name, temp->percentage);

        count++;
        temp = temp->next;
    }

    printf("============================================================\n");
    printf("Total Records : %d\n", count);
}

// Sort records
void sorted_Records(ST **ptr)
{
    ST *temp, *t, **arr, *swap;
    int count, i, j;
    char ch;

    if(*ptr == NULL)
    {
        printf("\nNo Records Available!\n");
        return;
    }

    while(1)
    {
        printf("\n----- SORT MENU -----\n");
        printf("[N] Sort by Student Name\n");
        printf("[P] Sort by Percentage\n");
        printf("[B] Back\n");

        printf("\nEnter Choice: ");
        ch = read_choice();

        if(ch == 'B')
            return;

        if(ch != 'N' && ch != 'P')
        {
            printf("Invalid Choice!\n");
            continue;
        }

        count = 0;
        temp = *ptr;

        while(temp != NULL)
        {
            count++;
            temp = temp->next;
        }

        arr = malloc(count * sizeof(ST *));

        if(arr == NULL)
        {
            printf("Memory Allocation Failed!\n");
            return;
        }

        temp = *ptr;

        for(i = 0; i < count; i++)
        {
            arr[i] = temp;
            temp = temp->next;
        }

        for(i = 0; i < count - 1; i++)
        {
            for(j = 0; j < count - i - 1; j++)
            {
                if((ch == 'N' &&
                    compare_name(arr[j]->name, arr[j+1]->name) > 0) ||
                   (ch == 'P' &&
                    arr[j]->percentage < arr[j+1]->percentage))
                {
                    swap = arr[j];
                    arr[j] = arr[j+1];
                    arr[j+1] = swap;
                }
            }
        }

        printf("\n============================================================\n");
        printf("| %-8s | %-20s | %-12s |\n",
               "Roll No", "Student Name", "Percentage");
        printf("============================================================\n");

        for(i = 0; i < count; i++)
        {
            t = arr[i];

            printf("| %-8d | %-20s | %10.2f%% |\n",
                   t->Roll_no, t->name, t->percentage);
        }

        printf("============================================================\n");
        printf("Total Records : %d\n", count);

        free(arr);
    }
}

// Reverse records
void reverse_Records(ST **ptr)
{
    ST *temp;
    int count = 0, i, j;

    temp = *ptr;

    if(temp == NULL)
    {
        printf("\nNo Records Available!\n");
        return;
    }

    while(temp != NULL)
    {
        count++;
        temp = temp->next;
    }

    printf("\n============================================================\n");
    printf("| %-8s | %-20s | %-12s |\n",
           "Roll No", "Student Name", "Percentage");
    printf("============================================================\n");

    for(i = count - 1; i >= 0; i--)
    {
        temp = *ptr;

        for(j = 0; j < i; j++)
            temp = temp->next;

        printf("| %-8d | %-20s | %10.2f%% |\n",
               temp->Roll_no, temp->name, temp->percentage);
    }

    printf("============================================================\n");
    printf("Total Records : %d\n", count);
}

// Save records
void save_Records(ST **ptr)
{
    ST *temp = *ptr;
    FILE *fp;

    fp = fopen("student.txt", "w");

    if(fp == NULL)
    {
        printf("\nFile Open Failed!\n");
        return;
    }

    while(temp != NULL)
    {
        // Store roll number, percentage and full name (including spaces)
        fprintf(fp, "%d|%.2f|%s\n",
                temp->Roll_no,
                temp->percentage,
                temp->name);

        temp = temp->next;
    }

    fclose(fp);

    printf("\nRecords saved successfully!\n");
}

// Load records
void load_Records(ST **ptr)
{
    FILE *fp;
    ST *temp, *last;
    int roll;
    float percentage;
    char name[50], line[200];

    fp = fopen("student.txt", "r");

    if(fp == NULL)
    {
        printf("\nNew database will be created after saving.\n");
        return;
    }

    while(fgets(line, sizeof(line), fp) != NULL)
    {
        // New format supports full names with spaces.
        if(sscanf(line, "%d|%f|%49[^\r\n]", &roll,
                  &percentage, name) != 3)
        {
            // Also accept records saved by the older version (one-word names).
            if(sscanf(line, "%d %49s %f", &roll, name,
                      &percentage) != 3)
                continue;
        }

        if(percentage < 0 || percentage > 100)
            continue;

        temp = malloc(sizeof(ST));

        if(temp == NULL)
            break;

        temp->Roll_no = roll;
        strcpy(temp->name, name);
        temp->percentage = percentage;
        temp->next = NULL;

        if(*ptr == NULL)
            *ptr = temp;
        else
        {
            last = *ptr;

            while(last->next != NULL)
                last = last->next;

            last->next = temp;
        }
    }

    fclose(fp);

    printf("\nPrevious Records Loaded Successfully!\n");
}

// Exit program
void exit_Program(ST **ptr)
{
    char ch;

    printf("\n----- EXIT CONFIRMATION -----\n");
    printf("[S] Save Changes and Exit\n");
    printf("[E] Exit Without Saving\n");
    printf("[C] Cancel\n");

    printf("\nEnter Choice: ");
    ch = read_choice();

    switch(ch)
    {
        case 'S':
            save_Records(ptr);
            printf("\nThank you for using Student Record Management System!\n");
            exit(0);

        case 'E':
            exit(0);

        case 'C':
            return;

        default:
            printf("Invalid Choice!\n");
    }
}