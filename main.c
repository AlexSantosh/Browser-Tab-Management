
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_HISTORY 100
#define URL_SIZE 100

// Stack implementation
struct Stack {
    char urls[MAX_HISTORY][URL_SIZE];
    int top;
};

// Doubly Linked List Node
struct Tab {
    int id;
    char url[URL_SIZE];

    struct Stack backStack;
    struct Stack forwardStack;

    struct Tab *prev;
    struct Tab *next;
};

struct Tab *head = NULL;
struct Tab *current = NULL;

int tabCount = 0;

// Initialize Stack
void initializeStack(struct Stack *s) {
    s->top = -1;
}

// Push operation
int push(struct Stack *s, char url[]) {
    if (s->top == MAX_HISTORY - 1) {
        printf("History is full!\n");
        return 0;
    }

    strcpy(s->urls[++s->top], url);
    return 1;
}

// Pop operation
int pop(struct Stack *s, char url[]) {
    if (s->top == -1) {
        return 0;
    }

    strcpy(url, s->urls[s->top--]);
    return 1;
}

// Clear Stack
void clearStack(struct Stack *s) {
    s->top = -1;
}

// Open New Tab
void openTab() {
    struct Tab *newTab;

    newTab = (struct Tab *)malloc(sizeof(struct Tab));

    if (newTab == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    newTab->id = ++tabCount;

    printf("Enter website URL: ");

    if (scanf("%99s", newTab->url) != 1) {
        free(newTab);
        printf("Invalid URL input!\n");
        return;
    }

    initializeStack(&newTab->backStack);
    initializeStack(&newTab->forwardStack);

    newTab->prev = NULL;
    newTab->next = NULL;

    if (head == NULL) {
        head = newTab;
        current = newTab;
    }
    else {
        struct Tab *temp = head;

        while (temp->next != NULL) {
            temp = temp->next;
        }

        temp->next = newTab;
        newTab->prev = temp;
        current = newTab;
    }

    printf("Tab opened successfully!\n");
}

// Display All Tabs
void displayTabs() {
    struct Tab *temp = head;

    if (head == NULL) {
        printf("No tabs open!\n");
        return;
    }

    printf("\n===== OPEN BROWSER TABS =====\n");

    while (temp != NULL) {
        printf("Tab ID: %d | Website: %s",
               temp->id, temp->url);

        if (temp == current) {
            printf(" <-- CURRENT TAB");
        }

        printf("\n");
        temp = temp->next;
    }
}

// Switch Between Tabs
void switchTab() {
    int id;
    struct Tab *temp = head;

    if (head == NULL) {
        printf("No tabs available!\n");
        return;
    }

    printf("Enter Tab ID: ");

    if (scanf("%d", &id) != 1) {
        printf("Invalid Tab ID!\n");
        return;
    }

    while (temp != NULL) {
        if (temp->id == id) {
            current = temp;
            printf("Switched to: %s\n", current->url);
            return;
        }

        temp = temp->next;
    }

    printf("Tab not found!\n");
}

// Visit New Website
void visitWebsite() {
    char newURL[URL_SIZE];

    if (current == NULL) {
        printf("Open a tab first!\n");
        return;
    }

    printf("Enter new website URL: ");

    if (scanf("%99s", newURL) != 1) {
        printf("Invalid URL input!\n");
        return;
    }

    if (!push(&current->backStack, current->url)) {
        return;
    }

    strcpy(current->url, newURL);

    clearStack(&current->forwardStack);

    printf("Website visited: %s\n", current->url);
}

// Go Back
void goBack() {
    char previousURL[URL_SIZE];

    if (current == NULL) {
        printf("No active tab!\n");
        return;
    }

    if (current->backStack.top == -1) {
        printf("No previous page!\n");
        return;
    }

    if (!push(&current->forwardStack, current->url)) {
        return;
    }

    pop(&current->backStack, previousURL);

    strcpy(current->url, previousURL);

    printf("Back to: %s\n", current->url);
}

// Go Forward
void goForward() {
    char nextURL[URL_SIZE];

    if (current == NULL) {
        printf("No active tab!\n");
        return;
    }

    if (current->forwardStack.top == -1) {
        printf("No next page!\n");
        return;
    }

    if (!push(&current->backStack, current->url)) {
        return;
    }

    pop(&current->forwardStack, nextURL);

    strcpy(current->url, nextURL);

    printf("Forward to: %s\n", current->url);
}

// Close Current Tab
void closeTab() {
    struct Tab *temp;

    if (current == NULL) {
        printf("No tab to close!\n");
        return;
    }

    temp = current;

    if (temp->prev != NULL) {
        temp->prev->next = temp->next;
    }
    else {
        head = temp->next;
    }

    if (temp->next != NULL) {
        temp->next->prev = temp->prev;
        current = temp->next;
    }
    else {
        current = temp->prev;
    }

    free(temp);

    printf("Tab closed successfully!\n");
}

// Free All Tabs
void freeTabs() {
    struct Tab *temp;

    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }

    current = NULL;
}

// Main Function
int main() {
    int choice;

    while (1) {
        printf("\n================================\n");
        printf(" BROWSER TAB MANAGEMENT SYSTEM\n");
        printf("================================\n");

        printf("1. Open New Tab\n");
        printf("2. Display All Tabs\n");
        printf("3. Switch Tab\n");
        printf("4. Visit New Website\n");
        printf("5. Go Back\n");
        printf("6. Go Forward\n");
        printf("7. Close Current Tab\n");
        printf("8. Exit\n");

        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
            printf("Invalid input! Enter a number.\n");
            continue;
        }

        switch (choice) {
            case 1:
                openTab();
                break;

            case 2:
                displayTabs();
                break;

            case 3:
                switchTab();
                break;

            case 4:
                visitWebsite();
                break;

            case 5:
                goBack();
                break;

            case 6:
                goForward();
                break;

            case 7:
                closeTab();
                break;

            case 8:
                freeTabs();
                printf("Browser closed successfully!\n");
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}
