#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Contact
{
    char name[50];
    char phone[15];
    struct Contact* next;
};

void addContact(struct Contact** head);
void displayContacts(struct Contact* head);
void searchContact(struct Contact* head);
void deleteContact(struct Contact** head);

int main()
{
    struct Contact* head=NULL;
    int choice;
    while (1)
    {
        printf("\nPhonebook Menu:\n");
        printf("1. Add Contact\n");
        printf("2. Display Contacts\n");
        printf("3. Search Contact\n");
        printf("4. Delete Contact\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d",&choice);
        getchar();

        switch (choice)
        {
        case 1:
            addContact(&head);
            break;
        case 2:
            displayContacts(head);
            break;
        case 3:
            searchContact(head);
            break;
        case 4:
            deleteContact(&head);
            break;
        case 5:
            printf("Exiting program.\n");
            exit(0);
        default:
            printf("Invalid choice.\n");
        }
    }
    return 0;
}

void addContact(struct Contact** head)
{
    struct Contact* newContact=(struct Contact*)malloc(sizeof(struct Contact));
    if (newContact==NULL)
    {
        printf("Memory allocation failed.\n");
        return;
    }
    printf("Enter name: ");
    fgets(newContact->name,50,stdin);
    newContact->name[strcspn(newContact->name, "\n")]=0;
    printf("Enter phone number: ");
    fgets(newContact->phone,15, stdin);
    newContact->phone[strcspn(newContact->phone, "\n")]=0;
    newContact->next = *head;
    *head = newContact;
    printf("Contact added successfully!\n");
}
void displayContacts(struct Contact* head)
{
    if (head==NULL)
    {
        printf("No contacts to display.\n");
        return;
    }
    struct Contact* current=head;
    printf("\nPhonebook Contacts:\n");
    while (current != NULL)
    {
        printf("Name: %s, Phone: %s\n",current->name,current->phone);
        current = current->next;
    }
}
void searchContact(struct Contact* head)
{
    if (head == NULL)
    {
        printf("Phonebook is empty.\n");
        return;
    }
    char name[50];
    printf("Enter name to search: ");
    fgets(name, 50, stdin);
    name[strcspn(name, "\n")] = 0;
    struct Contact* current=head;
    while (current !=NULL)
    {
        if (strcmp(current->name,name)==0)
        {
            printf("Contact found - Name: %s, Phone: %s\n",current->name,current->phone);
            return;
        }
        current=current->next;
    }
    printf("Contact not found.\n");
}
void deleteContact(struct Contact** head)
{
    if (*head==NULL)
    {
        printf("Phonebook is empty.\n");
        return;
    }

    char name[50];
    printf("Enter name to delete: ");
    fgets(name,50,stdin);
    name[strcspn(name, "\n")]=0;
    struct Contact* current = *head;
    struct Contact* prev = NULL;

    while (current != NULL && strcmp(current->name, name) != 0)
    {
        prev=current;
        current=current->next;
    }
    if (current == NULL)
    {
        printf("Contact not found.\n");
        return;
    }
    if (prev == NULL)
    {
        *head = current->next;
    }
    else
    {
        prev->next = current->next;
    }
    free(current);
    printf("Contact deleted successfully!\n");
}
