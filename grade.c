#include <stdio.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#endif

static void setup_console(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

#include <stdlib.h>
#include <errno.h>
#include <limits.h>
#include <ctype.h>

/* Read a whole line so invalid input can be discarded safely. */
static int read_integer(int *value)
{
    char line[128], *end;
    long number;
    if (fgets(line, sizeof line, stdin) == NULL) return 0;
    if (line[0] != '\0' && line[strlen(line) - 1] != '\n') {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {}
        return -1;
    }
    errno = 0;
    number = strtol(line, &end, 10);
    if (end == line || errno == ERANGE || number < INT_MIN || number > INT_MAX)
        return -1;
    while (isspace((unsigned char)*end)) ++end;
    if (*end != '\0') return -1;
    *value = (int)number;
    return 1;
}

/* Return zero on end of input. */
static int read_score(int *score)
{
    for (;;) {
        int result = read_integer(score);
        if (result == 0) return 0;
        if (result == 1 && *score >= 0 && *score <= 100) return 1;
        printf("分數必須介於 0 到 100，請重新輸入：");
    }
}

static char get_grade(int score)
{
    switch (score / 10) {
        case 10:
        case 9: return 'A';
        case 8: return 'B';
        case 7: return 'C';
        case 6: return 'D';
        default: return 'F';
    }
}

int main(void)
{
    int score;
    setup_console();
    printf("請輸入分數：");
    if (!read_score(&score)) return 1;
    printf("你的等第是 %c\n", get_grade(score));
    return 0;
}
