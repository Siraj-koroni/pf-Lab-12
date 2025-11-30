#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 100

char* accept_password_simple(const char *prompt_msg) {
    char buffer[MAX_LEN];
    printf("%s", prompt_msg);
    if (fgets(buffer, MAX_LEN, stdin) == NULL) {
        return NULL;
    }
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
        len--;
    }
    char *final_string = (char *)malloc(len + 1);
    if (final_string == NULL) {
        return NULL;
    }
    strcpy(final_string, buffer);
    return final_string;
}

int get_category(char c) {
    if (isupper(c)) return 1;
    if (islower(c)) return 2;
    if (isdigit(c)) return 3;
    return 4;
}

double calculate_similarity(const char *pattern, const char *attempt) {
    int pattern_len = strlen(pattern);
    int attempt_len = strlen(attempt);
    
    if (pattern_len == 0) return 0.0;
    
    int match_count = 0;
    
    for (int i = 0; i < pattern_len; i++) {
        if (i >= attempt_len) break;

        if (get_category(pattern[i]) == get_category(attempt[i])) {
            match_count++;
        }
    }
    return ((double)match_count / pattern_len) * 100.0;
}

int main() {
    int N;
    char **participant_passwords = NULL;
    double *similarity_scores = NULL;
    char *pattern = NULL;
    int success = 0;

    printf("--- Password Pattern Strength Analyzer ---\n");
    
    printf("Enter the number of participants (N): ");
    if (scanf("%d", &N) != 1 || N <= 0) {
        fprintf(stderr, "Invalid number of participants.\n");
        return 1;
    }
    while (getchar() != '\n'); 

    participant_passwords = (char **)calloc(N, sizeof(char *));
    similarity_scores = (double *)calloc(N, sizeof(double));
    
    if (participant_passwords == NULL || similarity_scores == NULL) {
        fprintf(stderr, "Memory allocation failed for participant data.\n");
        goto cleanup;
    }

    pattern = accept_password_simple("Enter the Pattern String (e.g., Aa#91!): ");
    if (pattern == NULL) {
        fprintf(stderr, "Failed to read pattern.\n");
        goto cleanup;
    }
    printf("Pattern set: \"%s\" (Length: %zu)\n", pattern, strlen(pattern));
    
    double max_score = -1.0;
    int max_index = -1;

    for (int i = 0; i < N; i++) {
        printf("\n--- Participant %d ---\n", i + 1);
        
        char prompt[50];
        sprintf(prompt, "Enter password attempt for user %d: ", i + 1);
        participant_passwords[i] = accept_password_simple(prompt);
        
        if (participant_passwords[i] == NULL) {
            fprintf(stderr, "Failed to read attempt for participant %d.\n", i + 1);
            continue; 
        }

        double score = calculate_similarity(pattern, participant_passwords[i]);
        similarity_scores[i] = score;

        printf("Attempt: \"%s\" | Similarity Score: %.2f%%\n", participant_passwords[i], score);

        if (score > max_score) {
            max_score = score;
            max_index = i;
        }
    }
    
    success = 1;

    printf("\n============================================\n");
    if (success && max_index != -1) {
        printf("Password with Highest Similarity:\n");
        printf("  Participant: %d\n", max_index + 1);
        printf("  Attempt:     \"%s\"\n", participant_passwords[max_index]);
        printf("  Score:       %.2f%%\n", max_score);
    } else {
        printf("No valid passwords were successfully processed.\n");
    }
    printf("============================================\n");
    
cleanup:
    printf("\nReleasing dynamically allocated memory...\n");
    
    for (int i = 0; i < N; i++) {
        if (participant_passwords && participant_passwords[i] != NULL) {
            free(participant_passwords[i]);
        }
    }
    
    if (participant_passwords != NULL) free(participant_passwords);
    if (similarity_scores != NULL) free(similarity_scores);
    
    if (pattern != NULL) free(pattern);
    
    printf("Memory cleanup complete. Program exit.\n");
    
    return (success) ? 0 : 1;
}