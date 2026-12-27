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

int main(void)
{
    int score;
    setup_console();
    printf("請輸入分數：");
    if (scanf("%d", &score) != 1) {
        fprintf(stderr, "請輸入整數。\n");
        return 1;
    }
    printf("你輸入的分數是 %d\n", score);
    return 0;
}
