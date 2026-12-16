#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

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

#define T(N) (((N) * ((N) + 1)) / 2)

int64_t tn_guess(int64_t n)
{
    int64_t tn_guess = (int64_t) sqrt(2.0 * n);
    for (; T(tn_guess) <= n; tn_guess++) ;

    return tn_guess;
}

char find_letter(int64_t n, int64_t seed_len, char *seed)
{
    int64_t guess = tn_guess(n - seed_len);
    int64_t block = seed_len + T(guess - 1);
    int64_t j = n - block;
    int64_t pos = 2 * guess - 2 - j;

    if (pos < seed_len)
        return seed[pos];
    else 
        return find_letter(pos, seed_len, seed);    
}

void p2(void)
{
    char *seed = "cwnfmhvt";    
    int64_t pwd_start = 1347;
    int64_t pwd_len = 16;
    int64_t ch_pos = 100000000000000 + pwd_start - 1;
    
    printf("P2: ");
    for (int j = 0; j < pwd_len; j++)
        putchar(find_letter(ch_pos++, strlen(seed), seed));
    putchar('\n');    
}

int main(void)
{
    p1();
    p2();

    return 0;
}
