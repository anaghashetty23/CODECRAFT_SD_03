#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILENAME "contacts.dat"
#define MAX 100

typedef struct {
    char name[50];
    char phone[15];
    char email[50];
} Contact;

// Function declarations
void addContact();
void viewContacts();
void editContact();
void deleteContact();

int main() {
    int choice;

    while (1) {
        printf("\n=== Contact Management System ===\n");
        printf("1. Add Contact\n");
        printf("2. View Contacts\n");
        printf("3. Edit Contact\n");
        printf("4. Delete Contact\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // consume newline

        switch (choice) {
            case 1: addContact(); break;
            case 2: viewContacts(); break;
            case 3: editContact(); break;
            case 4: deleteContact(); break;
            case 5: exit(0);
            default: printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}

// Add a new contact
void addContact() {
    Contact c;
    FILE *fp = fopen(FILENAME, "ab");
    if (!fp) {
        printf("Unable to open file!\n");
        return;
    }

    printf("Enter Name: ");
    fgets(c.name, sizeof(c.name), stdin);
    c.name[strcspn(c.name, "\n")] = 0; // remove newline

    printf("Enter Phone: ");
    fgets(c.phone, sizeof(c.phone), stdin);
    c.phone[strcspn(c.phone, "\n")] = 0;

    printf("Enter Email: ");
    fgets(c.email, sizeof(c.email), stdin);
    c.email[strcspn(c.email, "\n")] = 0;

    fwrite(&c, sizeof(Contact), 1, fp);
    fclose(fp);
    printf("Contact added successfully!\n");
}

// View all contacts
void viewContacts() {
    Contact c;
    FILE *fp = fopen(FILENAME, "rb");
    if (!fp) {
        printf("No contacts found.\n");
        return;
    }

    printf("\n--- Contact List ---\n");
    int i = 1;
    while (fread(&c, sizeof(Contact), 1, fp)) {
        printf("%d. Name: %s | Phone: %s | Email: %s\n", i++, c.name, c.phone, c.email);
    }
    fclose(fp);
}

// Edit a contact
void editContact() {
    FILE *fp = fopen(FILENAME, "r+b");
    if (!fp) {
        printf("No contacts found.\n");
        return;
    }

    Contact c;
    char name[50];
    printf("Enter the name of the contact to edit: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0;

    int found = 0;
    while (fread(&c, sizeof(Contact), 1, fp)) {
        if (strcmp(c.name, name) == 0) {
            printf("Editing contact %s\n", c.name);

            printf("Enter new Name: ");
            fgets(c.name, sizeof(c.name), stdin);
            c.name[strcspn(c.name, "\n")] = 0;

            printf("Enter new Phone: ");
            fgets(c.phone, sizeof(c.phone), stdin);
            c.phone[strcspn(c.phone, "\n")] = 0;

            printf("Enter new Email: ");
            fgets(c.email, sizeof(c.email), stdin);
            c.email[strcspn(c.email, "\n")] = 0;

            fseek(fp, -sizeof(Contact), SEEK_CUR);
            fwrite(&c, sizeof(Contact), 1, fp);
            found = 1;
            printf("Contact updated successfully!\n");
            break;
        }
    }
    if (!found) printf("Contact not found.\n");
    fclose(fp);
}

// Delete a contact
void deleteContact() {
    FILE *fp = fopen(FILENAME, "rb");
    if (!fp) {
        printf("No contacts found.\n");
        return;
    }

    FILE *temp = fopen("temp.dat", "wb");
    if (!temp) {
        printf("Unable to create temp file!\n");
        fclose(fp);
        return;
    }

    Contact c;
    char name[50];
    printf("Enter the name of the contact to delete: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0;

    int found = 0;
    while (fread(&c, sizeof(Contact), 1, fp)) {
        if (strcmp(c.name, name) != 0) {
            fwrite(&c, sizeof(Contact), 1, temp);
        } else {
            found = 1;
        }
    }

    fclose(fp);
    fclose(temp);

    remove(FILENAME);
    rename("temp.dat", FILENAME);

    if (found)
        printf("Contact deleted successfully!\n");
    else
        printf("Contact not found.\n");
}