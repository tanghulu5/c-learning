#include <stdio.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#define SLEEP_MS(ms) Sleep(ms)
#else
#include <unistd.h>
#define SLEEP_MS(ms) usleep((ms) * 1000)
#endif

void countdown(int total_seconds)
{
    time_t start_time = time(NULL);
    time_t end_time = start_time + total_seconds;
    int last_remaining = -1;

    while (1) {
        time_t now = time(NULL);
        int remaining = (int)(end_time - now);

        if (remaining < 0) {
            break;
        }

        if (remaining != last_remaining) {
            int minutes = remaining / 60;
            int seconds = remaining % 60;
            printf("\r剩余时间: %02d:%02d ", minutes, seconds);
            fflush(stdout);
            last_remaining = remaining;
        }

        if (remaining == 0) {
            break;
        }

        SLEEP_MS(100);
    }

    printf("\n倒计时结束!\n");
}

int main(void)
{
    countdown(10);
    return 0;
}