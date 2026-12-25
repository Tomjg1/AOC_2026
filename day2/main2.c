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

int main(void)
{
	char next = '\0';
	int counts[6] = { 0 };
	while ((next = getchar()) != EOF) {
		if (isspace(next)) {
			continue;
		}
		counts[getOffset(next)] += 6;
	}
	int tot_dist = counts[getOffset('r')];
	int last = getOffset('r');
	int i=5;
	for (; i>0; i--) {
		if (counts[i] > 0) {
			tot_dist += i;
			tot_dist += counts[i]-6;
			last = i;
			i--;
			break;
		}
	}
	for (; i>0; i--) {
		if (counts[i] > 0) {
			tot_dist += 6-last+i;
			last = i;
			tot_dist += counts[i]-6;
		}
	}

	printf("The Answer is: %d\n", tot_dist);
	return EXIT_SUCCESS;
}
