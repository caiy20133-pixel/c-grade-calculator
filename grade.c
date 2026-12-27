#include <stdio.h>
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
    if (scanf("%d", &score) != 1) {
        fprintf(stderr, "請輸入整數。\n");
        return 1;
    }
    printf("你的等第是 %c\n", get_grade(score));
    return 0;
}
