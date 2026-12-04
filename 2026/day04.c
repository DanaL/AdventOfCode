#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <limits.h>

#define BUFF_LEN 1024

typedef struct
{
  char *chars;
  size_t length;
} DStr;

static const char letters[6] = {'r', 'o', 'y', 'g', 'b', 'v'};

DStr *ds_init(size_t length)
{
  DStr *str = malloc(sizeof(DStr));
  str->length = length;
  str->chars = malloc(length);

  return str;
}

void ds_free(DStr *str)
{
  free(str->chars);
  free(str);
}

void ds_print(const DStr *str)
{
  for (size_t j = 0; j < str->length; j++)
    printf("%c", str->chars[j]);
  printf("\n");
}

DStr *ds_copy_slice(const DStr *str, size_t start, size_t num_chars)
{
  if (start + num_chars > str->length)
  {
    fprintf(stderr, "Error: attempt to slice past the end of DStr\n");
    exit(EXIT_FAILURE);
  }

  DStr *slice = ds_init(num_chars);
  size_t c = 0, curr = start;
  while (c < num_chars)
  {
    slice->chars[c++] = str->chars[curr++];
  }

  return slice;
}

bool matches(const DStr *str, DStr *pattern)
{
  size_t c = 0;

  while (c < str->length)
  {
    for (size_t j = 0; j < pattern->length && c < str->length; j++)
    {
      char ch = str->chars[c];
      if (ch != '?' && ch != pattern->chars[j])
        return false;
      ++c;
    }
  }

  return true;
}

int find_barcode(const DStr *str)
{
  int len = 1;

  do
  {
    DStr *slice = ds_copy_slice(str, 0, len);
    if (matches(str, slice))
    {
      //ds_print(slice);
      ds_free(slice);
      return len;
    }

    ++len;

    ds_free(slice);
  } while (true);
}

int test_string(const DStr *str)
{  
  for (size_t j = 0; j < str->length; j++) {
    if (str->chars[j] == '?') {
      int shortest = INT_MAX;
      for (size_t k = 0; k < 6; k++) {
        DStr *s = ds_copy_slice(str, 0, str->length);
        s->chars[j] = letters[k];
        int instr = test_string(s);
        if (instr < shortest)
          shortest = instr;
        ds_free(s);
      }

      return shortest;
    }
  }

  return find_barcode(str);
}

void p1(void)
{
  char buffer[BUFF_LEN];
  FILE *fp = fopen("data/day04.txt", "r");

  int total_instructions = 0;
  while (fgets(buffer, BUFF_LEN, fp) != NULL)
  {
    int unique_letters = 0;
    bool table[26] = { 0 };

    buffer[strlen(buffer) - 1] = '\0';
    size_t buff_len = strlen(buffer);
    for (size_t j = 0; j < buff_len; j++)
    {
      if (buffer[j] == '?')
        continue;
      
      if (!table[buffer[j] - 'a']) {
        table[buffer[j] - 'a'] = true;
        ++unique_letters;
      }
    }

    if (unique_letters == 0 || unique_letters == 1) {
      total_instructions += 1;
      continue;
    }

    DStr *str = ds_init(buff_len);
    for (size_t j = 0; j < buff_len; j++) {
      str->chars[j] = buffer[j];
    }
    total_instructions += test_string(str);
    ds_free(str);    
  }

  fclose(fp);

  printf("P1: %d", total_instructions);
}

int main(void)
{
  // char *s = "??bg?v??";

  // DStr *str = ds_init(strlen(s));
  // for (size_t j = 0; j < strlen(s); j++) {
  //   str->chars[j] = s[j];
  // }

  // printf("%d\n", test_string(str));

  // ds_free(str);
  
  p1();

  return 0;
}