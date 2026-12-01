#include <stdio.h>

#define BUFF_LEN 50

int main(void)
{
	char buffer[BUFF_LEN];
	FILE *fp = fopen("data/day01.txt", "r");
	while (fgets(buffer, BUFF_LEN, fp)) {
		printf("%s", buffer);
	}

	return 0;
}
