#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define PASSWORD_MAX_LEN 2048

void p1(void)
{
    char password[PASSWORD_MAX_LEN] = {0};
    char *seed = "cwnfmhvt";
    memcpy(password, seed, strlen(seed));

    size_t step = 1;
    size_t pwd_start = 1347, pwd_len = 16;
    
    while (strlen(password) < pwd_start + pwd_len) {
        int c = strlen(password) + step - 1;
        int copy_from = step - 1;

        for (int steps = step; steps > 0; steps--) {
            password[c--] = password[copy_from++];
        }
        ++step;
    }

    char *p1 = malloc(pwd_len + 1);
    strncpy(p1, password + pwd_start - 1, pwd_len);
    printf("P1: %s\n", p1);
}

int main(void)
{
    p1();

    return 0;
}
