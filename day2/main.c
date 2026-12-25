#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

int getOffset(char a)
{
	int off = 0;
	switch (a) {
	case 'r': 
		off = 0;
		break;
	case 'o': 
		off = 1;
		break;
	case 'y': 
		off = 2;
		break;
	case 'g': 
		off = 3;
		break;
	case 'b': 
		off = 4;
		break;
	case 'v': 
		off = 5;
		break;
	default:
		exit(EXIT_FAILURE);
	}
	return off;
}

int getDistance(char a, char b)
{
	int a_off = getOffset(a);
	int b_off = getOffset(b);
	int dist = 0;
	if (b_off <= a_off) {
		int a_dist = 6-a_off;
		int b_dist = b_off;
		dist = a_dist + b_dist;
	} else {
		dist = b_off - a_off;
	}
	return dist;
}

int main(void)
{
	char prev = 'r';
	char next = '\0';
	int tot_dist = 0;
	while ((next = getchar()) != EOF) {
		if (isspace(next)) {
			continue;
		}
		tot_dist += getDistance(prev, next);
		prev = next;
	}
	printf("The Answer is: %d\n", tot_dist);
	return EXIT_SUCCESS;
}
