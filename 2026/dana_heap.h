#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#ifndef DANA_HEAP_H
#define DANA_HEAP_H

typedef struct {
  void **table;
  size_t table_size;
  size_t num_of_elts;
} DHeap ;

DHeap *d_heap_new(void);
void d_heap_push(DHeap *h, void *item, int64_t (*priority)(const void *));
void *d_heap_pop(DHeap *h, int64_t (*priority)(const void *));

// Note, if items on heap were malloc'd we'll want to free them on
// their own. d_heap_free() won't 
void d_heap_free(DHeap *h);

#endif // DANA_HEAP_H

#ifdef DANA_HEAP_IMPLEMENTATION

#define HT_SIZE 1000
#define HEAP_PARENT(i) (((i) - 1) / 2)

DHeap *d_heap_new(void)
{
  DHeap *h = malloc(sizeof(DHeap));
  h->num_of_elts = 0;
  h->table_size = HT_SIZE;
  h->table = calloc(HT_SIZE, sizeof(void*));

  return h;
}

void d_heap_push(DHeap *h, void *item, int64_t (*priority)(const void *))
{
  if (h->num_of_elts == h->table_size) {
    // need to expand the table
    h->table_size += HT_SIZE;
    h->table = realloc(h->table, h->table_size * sizeof(void*));
  }

  size_t i = h->num_of_elts;
  h->table[i] = item;
  int64_t p = (*priority)(item);
  
  while (i > 0 && p < (*priority)(h->table[HEAP_PARENT(i)])) {
    size_t parent = HEAP_PARENT(i);
    void *tmp = h->table[parent];
    h->table[parent] = item;
    h->table[i] = tmp;
    i = parent;
  }

  ++h->num_of_elts;
}

void d_heapify(DHeap *h, size_t i, int64_t (*priority)(const void *))
{
  int64_t left_child_priority = INT64_MAX;
  size_t left_child_i = 2 * i + 1;
  if (left_child_i < h->num_of_elts) {
    left_child_priority = (*priority)(h->table[left_child_i]);
  }
  int64_t right_child_priority = INT64_MAX;
  size_t right_child_i = 2 * i + 2;
  if (right_child_i < h->num_of_elts) {
    right_child_priority = (*priority)(h->table[right_child_i]);
  }

  int64_t p = (*priority)(h->table[i]);
  if (p > left_child_priority || p > right_child_priority) {
    if (left_child_priority < right_child_priority) {
      // swap i and left and reheapify left branch
      void *tmp = h->table[left_child_i];
      h->table[left_child_i] = h->table[i];
      h->table[i] = tmp;
      d_heapify(h, left_child_i, priority);
    }
    else {
      // swap i and right and reheapify right branch
      void *tmp = h->table[right_child_i];
      h->table[right_child_i] = h->table[i];
      h->table[i] = tmp;
      d_heapify(h, right_child_i, priority);
    }
  }
}

void *d_heap_pop(DHeap *h, int64_t (*priority)(const void *))
{
  if (h->num_of_elts == 0)
    return NULL;

  void *result = h->table[0];
  --h->num_of_elts;

  h->table[0] = h->table[h->num_of_elts];
  h->table[h->num_of_elts] = NULL;

  if (h->num_of_elts > 0)
    d_heapify(h, 0, priority);

  return result;
}

void d_heap_free(DHeap *h)
{
  if (!h)
    return;
  free(h->table);
  free(h);
}

#undef DANA_HEAP_IMPLEMENTATION
#endif // DANA_HEAP_IMPLEMENTATION