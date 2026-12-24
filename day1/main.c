#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define fixedArrLen(x) \
	(sizeof((x))/sizeof((x)[0]))

int main(void)
{
	int16_t count[1000] = { 0 };
	int16_t maxList[3] = { 0 };
	int16_t maxId[3] = { 0 };
	char data[5] = {0};
	while (fgets(data, fixedArrLen(data), stdin) != NULL) {
		int16_t in = atoi(data);
		count[in]++;
	}
	for (int i=0; i<fixedArrLen(count); i++) {
		int16_t in = count[i];
		if (in > maxList[0]) {
			maxList[2] = maxList[1];
			maxList[1] = maxList[0];
			maxList[0] = in;
			maxId[2] = maxId[1];
			maxId[1] = maxId[0];
			maxId[0] = i;
		} else if (in > maxList[1]) {
			maxList[2] = maxList[1];
			maxList[1] = in;
			maxId[2] = maxId[1];
			maxId[1] = i;
		} else if (in > maxList[2]) {
			maxList[2] = in;
			maxId[2] = i;
		}

	}
	int answer = maxId[0]*maxId[1]*maxId[2];
	printf("The answer is: %d\n", answer);
	return EXIT_SUCCESS;
}
