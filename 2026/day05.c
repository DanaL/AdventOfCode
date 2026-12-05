#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define NUM_OPS 9
#define TABLE_SIZE 10000

#define TIMES_NINE 0
#define BKSP 1
#define ONE_TO_NINE 2
#define NINE 3
#define ZERO_TO_SIX 4
#define TIMES_EIGHT 5
#define TWO 6
#define DIV_THREE 7
#define OCTAL 8

static bool table[TABLE_SIZE];

int swap(int n, char a, char b)
{
  char s[12];
  
  snprintf(s, sizeof(s), "%d", n);
  for (int j = 0; j < 12; j++) {
    if (s[j] == a)
      s[j] = b;  
  }

  return atoi(s);    
}

int octal(int n)
{
  char s[12];
  
  snprintf(s, sizeof(s), "%o", n);
  int r = 0;
  for (int j = 0; j < strlen(s); j++) {
    r = r * 10 + (s[j] - '0');  
  }
  
  return r;
}

int op(int val, int opcode)
{
  switch (opcode) {
    case TIMES_NINE:
      val *= 9;
      break;
     case BKSP:
      val /= 10;
      break;
     case ONE_TO_NINE:
      val = swap(val, '1', '9');
      break;
     case NINE:
      val = val * 10 + 9;
      break;
     case ZERO_TO_SIX:
      val = swap(val, '0', '6');
      break;
     case TIMES_EIGHT:
      val *= 8;
      break;
     case TWO:
      val = val * 10 + 2;
      break;
     case DIV_THREE:
      val /= 3;
      break;
     case OCTAL:
      val = octal(val);
      break;
  }
  
  return val;
}

void dfsearch(const int *ops, int place) {
  if (place == 3) {
    int val = 0;
    for (int j = 0; j < 3; j++)
      val = op(val, ops[j]);
    if (val >= TABLE_SIZE)
      printf("%d is bigger than %d!!!!", val, TABLE_SIZE);
    else
      table[val] = true;

    return;
  }
  
  for (int op = 0; op < NUM_OPS; op++) {
    int nops[3];
    for (int k = 0; k < place; k++)
      nops[k] = ops[k];
    nops[place] = op;
    dfsearch(nops, place + 1);
  }
}

void p1(void)
{
  for (size_t j = 0; j < TABLE_SIZE; j++)
    table[j] = false;
  
  int ops[3] = { 0, 0, 0 };
  dfsearch(ops, 0);
  
  int sum = 0;
  for (size_t j = 0; j < TABLE_SIZE; j++) {
    if (table[j])
      sum += j;
  }
  
  printf("P1: %d\n", sum);
}

void bfsearch(int val)
{
    if (val > TABLE_SIZE || table[val])
        return;

    table[val] = true;

    for (int j = 0; j < NUM_OPS; j++) {
        bfsearch(op(val, j));
    }
}

void p2(void)
{
  for (size_t j = 0; j < TABLE_SIZE; j++)
    table[j] = false;
  table[0] = true;

  bfsearch(2);
  bfsearch(9);

  int sum = 0;
  for (size_t j = 0; j < TABLE_SIZE; j++) {
    if (table[j])
      sum += j;
  }

  printf("P2: %d\n", sum);
}

int main(void)
{
  p1(); 
  p2();

  return 0;
}
