#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define BUFF_LEN 1024

size_t shortest_substring(const char *s, size_t len)
{
  size_t width = 1;
  
  do 
  {    
    for (size_t col = 0; col < width; col++) {
      char seen = '?';
      for (size_t j = col; j < len; j += width) {
        if (s[j] == '?')
          continue;
        if (seen == '?')
          seen = s[j];
        else if (s[j] != seen)
          goto bad_pattern;
      }
    }

    return width;
bad_pattern:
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

  printf("P1: %zu\n", total_instructions);
}

void p2(void)
{
  char *s = nullptr;
  char buffer[BUFF_LEN];
  FILE *fp = fopen("data/day04.txt", "r");
  size_t size = 0;
  size_t curr = 0;

  while (fgets(buffer, BUFF_LEN, fp) != nullptr) {
	   buffer[strlen(buffer) - 1] = '\0';	   
	   size += strlen(buffer);
	   s = realloc(s, size);

      for (size_t j = 0; j < strlen(buffer); j++) {
        s[curr++] = buffer[j];
      }
	}
  
  fclose(fp);
  
  if (s) {
    printf("P2: %zu\n", shortest_substring(s, strlen(s)));
    free(s);
  }
}

int main(void)
{
  p1();
  p2();

  return 0;
}
