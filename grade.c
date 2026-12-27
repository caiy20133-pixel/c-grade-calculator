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
    int count, score, highest = 0;
    int grades[5] = {0};
    long long sum = 0;
    setup_console();
    printf("請輸入學生人數：");
    for (;;) {
        int result = read_integer(&count);
        if (result == 0) return 1;
        if (result == 1 && count > 0) break;
        printf("人數必須是正整數，請重新輸入：");
    }
    for (int i = 0; i < count; ++i) {
        char grade;
        printf("請輸入第 %d 位學生的分數：", i + 1);
        if (!read_score(&score)) return 1;
        grade = get_grade(score);
        printf("第 %d 位學生的等第是 %c\n", i + 1, grade);
        sum += score;
        if (score > highest) highest = score;
        switch (grade) {
            case 'A': ++grades[0]; break;
            case 'B': ++grades[1]; break;
            case 'C': ++grades[2]; break;
            case 'D': ++grades[3]; break;
            default: ++grades[4]; break;
        }
    }
    printf("-----------------------\n");
    printf("平均分數：%.2f\n", (double)sum / count);
    printf("最高分：%d\n", highest);
    printf("A:%d 人  B:%d 人  C:%d 人  D:%d 人  F:%d 人\n",
           grades[0], grades[1], grades[2], grades[3], grades[4]);
    return 0;
}
