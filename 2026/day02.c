#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int ch_to_val(char ch)
{
	switch (ch) {
		case 'r': return 0;
		case 'o': return 1;
		case 'y': return 2;
		case 'g': return 3;
		case 'b': return 4;
		case 'v': return 5;
		default:
			fprintf(stderr, "Invalid char: '%c'\n", ch);
	}
}

char val_to_ch(int val)
{
	switch (val) {
		case 0: return 'r';
		case 1: return 'o';
		case 2: return 'y';
		case 3: return 'g';
		case 4: return 'b';
		case 5: return 'v';
		default:
			fprintf(stderr, "Invalid value: %d\n", val);
	}
}

int steps(char from, char to)
{
	return (ch_to_val(to) - ch_to_val(from) + 5) % 6 + 1;	
}

int total_steps(char *s)
{
	char ch = 'r'; // we always start at r
	int d = 0;
	while (*s) {
		d += steps(ch, *s);
		ch = *s;
		++s;		
	}

	return d;
}

char* fetch_input(void)
{
	FILE *fp = fopen("data/day02.txt", "rb");
	fseek(fp, 0, SEEK_END);
	long length = ftell(fp);
	rewind(fp);

	char *buffer = malloc(length + 1);
	if (!buffer) {
		fprintf(stderr, "Error: could not allocate %ld bytes for input\n", length + 1);
		fclose(fp);
		exit(EXIT_FAILURE);
	}

	fread(buffer, 1, length, fp);
	buffer[length] = '\0';

	long last_letter = length - 1;
	while (isspace(buffer[last_letter]) && last_letter >= 0)
		--last_letter;
	fclose(fp);

	char *s = malloc(last_letter + 2);
	memcpy(s, buffer, last_letter + 1);
	s[last_letter + 1] = '\0';

	free(buffer);

	return s;
}

char move(char curr, int *arr, int arr_size)
{
	int longest = 0;
	char ch = '\0';
	for (int j = 0; j < arr_size; j++) {
		if (arr[j] == 0)
			continue;

		char letter = val_to_ch(j);
		int d = steps(curr, letter);
		if (d > longest)
		{
			ch = letter;
			longest = d;
		}
	}
	
	//printf("%c %d\n", ch, longest);

	return ch;
}

int part2(char *input)
{
	int counts[6] = { 0 };

	char *c = input;
	while (*c) {
		counts[ch_to_val(*c)] += 1;
		++c;
	}

	int total = 0;
	char curr = 'r';
	do 	
	{
		char next = move(curr, counts, 6);
		int n = ch_to_val(next);
		while (counts[n] > 0) {
			total += steps(curr, next);
			counts[n] -= 1;
		}
		next = move(curr, counts, 6);
		if (next == '\0')
			break;		
		total += steps(curr, next);
		counts[ch_to_val(next)] -= 1;
		curr = next;		
	}
	while (true);

	return total;
}

int main(void)
{
	char *input = fetch_input();
	
	printf("P1: %d\n", total_steps(input));
	printf("P2: %d\n", part2(input));

	if (input)
		free(input);

	return 0;
}
