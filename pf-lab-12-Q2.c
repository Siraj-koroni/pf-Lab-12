#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    int n;
    printf("Enter number of feedback entries: ");
    scanf("%d", &n);
    getchar();  
    char **feedback = (char **)malloc(n * sizeof(char *));
    if (feedback == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    int totalChars = 0;
    int longestIndex = 0;

    for (int i = 0; i < n; i++) {
        char temp[500];

        printf("Enter feedback %d: ", i + 1);
        fgets(temp, sizeof(temp), stdin);
        temp[strcspn(temp, "\n")] = '\0';

       
        feedback[i] = (char *)malloc(strlen(temp) + 1);
        if (feedback[i] == NULL) {
            printf("Memory allocation failed.\n");
            return 1;
        }

        strcpy(feedback[i], temp);

        totalChars += strlen(feedback[i]);

        if (strlen(feedback[i]) > strlen(feedback[longestIndex])) {
            longestIndex = i;
        }
    }

    printf("\n--- All Feedback Entries ---\n");
    for (int i = 0; i < n; i++) {
        printf("Feedback %d: %s\n", i + 1, feedback[i]);
    }

    printf("\nTotal characters across all feedback: %d\n", totalChars);
    printf("Longest feedback: %s\n", feedback[longestIndex]);

    for (int i = 0; i < n; i++) {
        free(feedback[i]);
    }
    free(feedback);

    return 0;
}
