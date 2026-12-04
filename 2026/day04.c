#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

typedef struct {
  char *chars;
  size_t length;
} DStr;

DStr* ds_init(int length)
{
  DStr* str = malloc(sizeof(DStr));
  str->length = length;
  str->chars= malloc(length);
  
  return str;
}

void ds_free(DStr *str) 
{
  free(str->chars);
  free(str);
}

void ds_print(DStr *str)
{
  for (int j = 0; j < str->length; j++)
    printf("%c", str->chars[j]);
   printf("\n");
}

DStr* ds_copy_slice(DStr* str, size_t start, size_t num_chars)
{
  if (start + num_chars > str->length) {
    fprintf(stderr, "Error: attempt to slice past the end of DStr\n");
    exit(EXIT_FAILURE);  
  }
  
  DStr *slice = ds_init(num_chars);  
  size_t c = 0, curr = start;
  while (curr < num_chars) {
    slice->chars[c++] = str->chars[curr++];  
  }
  
  return slice;
}

bool matches(DStr *ds, DStr *pattern)
{
  int c = 0;
  
  while (c < ds->length) {
    for (int j = 0; j < pattern->length && c < ds->length; j++) {
      printf("%c %c\n", ds->chars[c], pattern->chars[j]);
      char ch = ds->chars[c];
      if (ch != '?' && ch != pattern->chars[j])
        return false;
      ++c;
    } 
  }
  
  return true;
}

int main(void)
{
  char *s = "rgbrgbrgbr";
  
  DStr *ds = ds_init(strlen(s));
  for (int j = 0; j < strlen(s); j++) {
    ds->chars[j] = s[j];
  }
  ds_print(ds);
  
  DStr *pattern = ds_copy_slice(ds, 0, 3);
  pattern->chars[0] = 'r';  
  pattern->chars[1] = 'g';
  pattern->chars[2] = 'b';
  
  printf("%d\n", matches(ds, pattern));
  
  DStr *foo = ds_copy_slice(ds, 1, 4);
  ds_print(foo);
  ds_free(foo);
  
  ds_free(ds);
  ds_free(pattern);
  
  return 0;
}