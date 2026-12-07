// ELEC2645 Unit 2 Project Template
// Reusable validated terminal input.

#include <stdio.h>
#include <string.h>
#include "input.h"

int read_integer(const char *prompt, int *value)
{
    char line[64];
    char extra;

    printf("%s", prompt);

    // Read one complete line of input. Blank lines left behind by an earlier
    // scanf() are skipped so the two input styles can be mixed safely.
    do
    {
        if (fgets(line, sizeof(line), stdin) == NULL)
        {
            return 0;
        }
    } while (strspn(line, " \t\r\n") == strlen(line));

    // Attempt to read one integer followed by one extra character.
    // A return value of 1 means that one integer was read and there
    // was no additional non-whitespace text in the input line.
    if (sscanf(line, "%d %c", value, &extra) != 1)
    {
        return 0;
    }

    return 1;
}
