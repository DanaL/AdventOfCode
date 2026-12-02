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

int main(void)
{
	char *input = fetch_input();
	int p1 = total_steps(input);
	printf("P1: %d\n", p1);

	if (input)
		free(input);

	return 0;
}
