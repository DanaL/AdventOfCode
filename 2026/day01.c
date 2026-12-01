#include <stdio.h>
#include <stdlib.h>

#define BUFF_LEN 50
#define ARR_SIZE 1000

typedef struct {
	int number;
	int count;
} Item;

int cmp_items(const void *a, const void *b) {
	Item item1 = *(const Item*)a;
	Item item2 = *(const Item*)b;

	if (item1.count < item2.count) 
		return 1;
	if (item1.count > item2.count)
		return -1;
	return 0;
}

int main(void)
{	
	Item items[ARR_SIZE];
	
	int array[1000];
	for (int j = 0; j < ARR_SIZE; j++) {
		items[j].number = j;
		items[j].count = 0;
	}

	char buffer[BUFF_LEN];
	FILE *fp = fopen("data/day01.txt", "r");
	while (fgets(buffer, BUFF_LEN, fp)) {
		int n = atoi(buffer);
		items[n].count++;
	}

	qsort(items, ARR_SIZE, sizeof(Item), cmp_items);
	
	int p1 = items[0].number * items[1].number * items[2].number;
	printf("day 1 part 1: %d\n", p1);

	int j = ARR_SIZE - 1;
	while (j >= 0 && items[j].count == 0)
		--j;

	int p2 = items[j].number * items[j-1].number * items[j-2].number;
	printf("day 1 part 2: %d\n", p2);

	return 0;
}
