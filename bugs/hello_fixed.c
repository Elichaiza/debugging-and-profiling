#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
    char *string_so_far = NULL; /* was used before it had a value */
    size_t length = 0;
    for (int i = 0; i < argc; i++) {
        length += strlen(argv[i]) + 1;
        char *string = malloc(length + 1);
        if (string == NULL) {
            free(string_so_far);
            return 1;
        }

        strcpy(string, string_so_far != NULL ? string_so_far : "");
        strcat(string, argv[i]);
        if (i < argc - 1) strcat(string, " ");
        free(string_so_far); /* the previous copy was never freed */
        string_so_far = string;
    }
    printf("You entered: %s\n", string_so_far != NULL ? string_so_far : "");
    free(string_so_far); /* the last copy was never freed either */
    return 0;
}
