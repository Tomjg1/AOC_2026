#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define fixedArrLen(x) \
	(sizeof((x))/sizeof((x)[0]))

int main(void)
{
	int16_t count[1000] = { 0 };
	int16_t minList[3] = { 
		INT16_MAX,
		INT16_MAX,
		INT16_MAX,
	};
	int16_t minId[3] = { 0 };
	char data[5] = {0};
	while (fgets(data, fixedArrLen(data), stdin) != NULL) {
		int16_t in = atoi(data);
		count[in]++;
	}
	for (int i=0; i<fixedArrLen(count); i++) {
		int16_t in = count[i];
		if (!in) continue;
		if (in < minList[0]) {
			minList[2] = minList[1];
			minList[1] = minList[0];
			minList[0] = in;
			minId[2] = minId[1];
			minId[1] = minId[0];
			minId[0] = i;
		} else if (in < minList[1]) {
			minList[2] = minList[1];
			minList[1] = in;
			minId[2] = minId[1];
			minId[1] = i;
		} else if (in < minList[2]) {
			minList[2] = in;
			minId[2] = i;
		}

	}
	int answer = minId[0]*minId[1]*minId[2];
	printf("The answer is: %d\n", answer);
	return EXIT_SUCCESS;
}
