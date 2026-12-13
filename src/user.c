
#include<stdio.h>
#include "user.h"

void registerUser(void)
{
    printf("User registration coming soon.\n");
}

int loginUser(void)
{
    printf("User login coming soon.\n");
    return 0;
}

void displayUserDetails(void)
{
    printf("User details coming soon.\n");
}

#include <stdio.h>
#include <string.h>
#include "user.h"

#define USER_FILE "data/users.txt"

typedef struct
{
    int id;
    char name[50];
    char username[30];
    char password[30];
} User;

static int currentUserId = 0;

void registerUser(void)
{
    User u;
    User temp;

    FILE *fp = fopen(USER_FILE, "a+");

    if (fp == NULL)
    {
        printf("Unable to open user file.\n");
        return;
    }

    printf("\nEnter User ID: ");
    if (scanf("%d", &u.id) != 1 || u.id <= 0)
    {
        printf("Invalid User ID.\n");
        fclose(fp);
        return;
    }

    printf("Enter Full Name (no spaces): ");
    scanf("%49s", u.name);

    printf("Enter Username: ");
    scanf("%29s", u.username);

    printf("Enter Password: ");
    scanf("%29s", u.password);

    rewind(fp);

    while (fscanf(fp, "%d|%49[^|]|%29[^|]|%29[^\n]\n",
                  &temp.id, temp.name,
                  temp.username, temp.password) == 4)
    {
        if (temp.id == u.id ||
            strcmp(temp.username, u.username) == 0)
        {
            printf("User ID or username already exists.\n");
            fclose(fp);
            return;
        }
    }

    fprintf(fp, "%d|%s|%s|%s\n",
            u.id, u.name, u.username, u.password);

    fclose(fp);

    printf("Registration successful!\n");
}

int loginUser(void)
{
    User u;
    char username[30];
    char password[30];

    FILE *fp = fopen(USER_FILE, "r");

    if (fp == NULL)
    {
        printf("No registered users found.\n");
        return 0;
    }

    printf("\nEnter Username: ");
    scanf("%29s", username);

    printf("Enter Password: ");
    scanf("%29s", password);

    while (fscanf(fp, "%d|%49[^|]|%29[^|]|%29[^\n]\n",
                  &u.id, u.name,
                  u.username, u.password) == 4)
    {
        if (strcmp(username, u.username) == 0 &&
            strcmp(password, u.password) == 0)
        {
            currentUserId = u.id;
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

void displayUserDetails(void)
{
    User u;
    int found = 0;

    if (currentUserId == 0)
    {
        printf("Please login first.\n");
        return;
    }

    FILE *fp = fopen(USER_FILE, "r");

    if (fp == NULL)
    {
        printf("Unable to read user details.\n");
        return;
    }

    while (fscanf(fp, "%d|%49[^|]|%29[^|]|%29[^\n]\n",
                  &u.id, u.name,
                  u.username, u.password) == 4)
    {
        if (u.id == currentUserId)
        {
            printf("\n===== USER DETAILS =====\n");
            printf("User ID: %d\n", u.id);
            printf("Name: %s\n", u.name);
            printf("Username: %s\n", u.username);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("User details not found.\n");

    fclose(fp);
}
int getCurrentUserId(void)
{
    return currentUserId;
}