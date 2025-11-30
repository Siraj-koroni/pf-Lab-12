#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int containsDigit(char *str) {
    while (*str) {
        if (isdigit(*str)) {
            return 1; 
        }
        str++;
    }
    return 0; 
}

int main() {
    int n;
    printf("Enter the number of usernames: ");
    scanf("%d", &n);
    getchar();

    char **usernames = (char **)malloc(n * sizeof(char *));
    if (usernames == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    char temp[100]; 
    int validCount = 0;

    for (int i = 0; i < n; i++) {
        printf("Enter username %d: ", i + 1);
        fgets(temp, sizeof(temp), stdin);
        temp[strcspn(temp, "\n")] = '\0'; 

        usernames[i] = (char *)malloc(strlen(temp) + 1);
        if (usernames[i] == NULL) {
            printf("Memory allocation failed.\n");
            for (int j = 0; j < i; j++) free(usernames[j]);
            free(usernames);
            return 1;
        }

        strcpy(usernames[i], temp);
    }

    printf("\nValid usernames (no digits):\n");
    for (int i = 0; i < n; i++) {
        if (!containsDigit(usernames[i])) {
            printf("%s\n", usernames[i]);
        }
    }

    for (int i = 0; i < n; i++) {
        free(usernames[i]);
    }
    free(usernames);

    return 0;
}
