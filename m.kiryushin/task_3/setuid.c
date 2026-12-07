#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <sys/types.h>

static void california_time(void)
{
    setenv("TZ", "America/Los_Angeles", 1);
    tzset();

    time_t current_time;
    struct tm *sp;

    time(&current_time);
    sp = localtime(&current_time);

    printf("%02d/%02d/%04d %02d:%02d %s\n",
           sp->tm_mday,
           sp->tm_mon + 1,
           sp->tm_year + 1900,
           sp->tm_hour,
           sp->tm_min,
           tzname[sp->tm_isdst]);
}

static void print_uid(void)
{
    printf("Real UID: %d\n", getuid());
    printf("Effective UID: %d\n", geteuid());
}

static int check_file(void)
{
    FILE *file = fopen("data.txt", "r");

    if (file == NULL) {
        perror("fopen");
        return 0;
    }

    printf("successfully\n");
    fclose(file);
    return 1;
}

static void setuid_demo(void)
{
    print_uid();

 
    if (check_file()) {
        california_time();
    }

    if (setuid(getuid()) == -1) {
        perror("setuid");
        return;
    }

    print_uid();
    check_file();
}

int main(void)
{
    setuid_demo();
    return 0;
}
