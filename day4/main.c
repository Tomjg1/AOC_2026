#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdalign.h>
#include <stddef.h>
#include <assert.h>

#define LARGEST_BARCODE (8+3)

typedef char colour;
enum colour_types {
	COLR = 'r',
	COLO = 'o',
	COLY = 'y',
	COLG = 'g',
	COLB = 'b',
	COLV = 'v',
	COLW = '?',
};

int isValidColour(colour c)
{
	switch (c) {
	case COLR:
	case COLO:
	case COLY:
	case COLG:
	case COLB:
	case COLV:
	case COLW:
		return 1;
	default:
		return 0;
	}
}

int fitPattern(colour pattern, colour data) {
	if (pattern == data || data == COLW) {
		return pattern;
	} else if (pattern == COLW) {
		return data;
	}
	return -1;
}


int isPattern(char *pattern, int stride, const char *restrict data)
{
	int len = strlen(data);
	for (int i=0; i<len/stride+len%stride; i++) {
		for (int j=0; j<stride; j++) {
			int offset = stride*i+j;
			if (offset >= len) {
				return 1;
			}
			int res = fitPattern(pattern[j], data[offset]);
			pattern[j] = res;
			if (res == -1) {
				return 0;
			}
		}
	}

	return 1;
}

int findSmallestPattern(char *pattern, const char *restrict data)
{
	colour temp_pattern[LARGEST_BARCODE] = { 0 };
	unsigned len = data ? strlen(data) : 0;
	if (!len){
		return -1;
	}
	colour init = data[0];
	for (int i=1; i<len; i++) {
		if (init == data[i] || data[i] == COLW || init == COLW) {
			memcpy(temp_pattern, data, i);
			pattern[i+1] = '\0';
			if (isPattern(temp_pattern, i, data)) {
				strcpy(pattern, temp_pattern);
				return 0;
			}
		}
	}
	strcpy(pattern, data);
	return 0;
}

int main(void)
{
	colour data[LARGEST_BARCODE] = { 0 };
	int acc = 0;
	while (fgets(data, LARGEST_BARCODE, stdin) != NULL) {
		int len = strlen(data);
		data[len-1] = '\0'; // replace trailing newline
		colour *d=data;
		while(*d != '\0' && isValidColour(*d)) d++;
		if (*d != '\0'){
			return EXIT_FAILURE;
		}
		len = len-1;
		colour pattern[LARGEST_BARCODE] = { 0 };
		findSmallestPattern(pattern, data);
		acc += strlen(pattern);
		printf("%s\n", pattern);
	}
	printf("Amount: %d\n\n", acc);
	return EXIT_SUCCESS;
}
