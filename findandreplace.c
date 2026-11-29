#include <stdio.h>
#include <string.h>

#define MAX_SIZE 1024

/**
 * Finds all occurrences of 'find' in 'source' and replaces them with 'replace'.
 * Stores the modified string in 'result'.
 * Returns the number of replacements made.
 */
int findAndReplace(const char *source, const char *find, const char *replace, char *result) {
    int i = 0, j = 0;
    int findLen = strlen(find);
    int replaceLen = strlen(replace);
    int count = 0;

    if (findLen == 0) {
        strcpy(result, source);
        return 0;
    }

    while (source[i] != '\0') {
        // Compare substring of length findLen with the target string
        if (strncmp(&source[i], find, findLen) == 0) {
            // Copy replacement word into result
            strcpy(&result[j], replace);
            j += replaceLen;
            i += findLen;
            count++;
        } else {
            // Copy original character as is
            result[j++] = source[i++];
        }
    }
    result[j] = '\0';
    return count;
}

// Helper function to remove trailing newline character left by fgets
void stripNewline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

int main() {
    char source[MAX_SIZE];
    char find[MAX_SIZE];
    char replace[MAX_SIZE];
    char result[MAX_SIZE * 2];

    printf("===========================================\n");
    printf("   TEXT EDITOR: FIND AND REPLACE UTILITY   \n");
    printf("===========================================\n");

    printf("Enter the original text:\n");
    if (fgets(source, sizeof(source), stdin) == NULL) {
        return 1;
    }
    stripNewline(source);

    printf("\nEnter the word/phrase to find: ");
    if (fgets(find, sizeof(find), stdin) == NULL) {
        return 1;
    }
    stripNewline(find);

    printf("Enter the replacement word/phrase: ");
    if (fgets(replace, sizeof(replace), stdin) == NULL) {
        return 1;
    }
    stripNewline(replace);

    int replacements = findAndReplace(source, find, replace, result);

    printf("\n------------------ OUTPUT ------------------\n");
    if (replacements > 0) {
        printf("Replacements made : %d\n", replacements);
        printf("Modified Text     : %s\n", result);
    } else {
        printf("Search string \"%s\" was not found in the given text.\n", find);
        printf("Original Text Remains Unchanged: %s\n", source);
    }
    printf("--------------------------------------------\n");

    return 0;
}
