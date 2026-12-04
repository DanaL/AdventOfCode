#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <limits.h>

#define BUFF_LEN 1024

size_t shortest_substring(const char *s, size_t len)
{
  size_t width = 1;
  
  do 
  {
    char *letter = malloc(width);
    for (size_t j = 0; j < width; j++) {
      letter[j] = '?';
    }

    for (size_t col = 0; col < width; col++) {
      for (size_t pos = 0; pos + col < len; pos += width) {
        char ch = s[pos+col];
        size_t n = (pos + col) % width;
        if (ch == '?') 
          continue;

        if (letter[n] == '?') {
          letter[n] = ch;
        } 
        else if (letter[n] != ch) {
          goto bad_pattern;
        }
      }
    }

    return width;

bad_pattern:
    free(letter);
    ++width;
  }
  while (true);
}

void p1(void)
{
  char buffer[BUFF_LEN];
  FILE *fp = fopen("data/day04.txt", "r");

  size_t total_instructions = 0;
  while (fgets(buffer, BUFF_LEN, fp) != NULL)
  {
    buffer[strlen(buffer) - 1] = '\0';
    total_instructions += shortest_substring(buffer, strlen(buffer));
  }

  fclose(fp);

  printf("P1: %d", total_instructions);
}

int main(void)
{
  p1();

  return 0;
}