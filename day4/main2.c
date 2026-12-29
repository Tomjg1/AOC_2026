#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdalign.h>
#include <stddef.h>
#include <assert.h>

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


int isPattern(int stride, char *data, char *restrict pattern)
{
	int len = strlen(data);
	for (int i=0; i<len/stride+len%stride; i++) {
		for (int j=0; j<stride; j++) {
			int offset = stride*i+j;
			if (offset >= len) {
				return 1;
			}
			int res = fitPattern(pattern[j], data[offset]);
			if (res == -1) {
				return 0;
			}
			pattern[j] = res;
		}
	}

	return 1;
}

int findSmallestPattern(char *data, char *restrict pattern)
{
	unsigned len = data ? strlen(data) : 0;
	if (!len){
		return -1;
	}
	colour init = data[0];
	for (int i=1; i<len; i++) {
		if (init == data[i] || data[i] == COLW || init == COLW) {
			memcpy(pattern, data, i);
			pattern[i+1] = '\0';
			printf("%s\n", pattern);
			if (isPattern(i, data, pattern)) {
				return i;
			}
		}
	}
	return len;
}

int main(void)
{
	fseek(stdin, 0, SEEK_END);
	size_t in_len = ftell(stdin);
	colour *data = malloc(in_len+1);
	colour *pattern = calloc(in_len+1,sizeof(*pattern));
	rewind(stdin);
	fread(data, 1, in_len, stdin);
	data[in_len] = '\0';
	colour *d=data;
	while(*d != '\0' && isValidColour(*d)) d++;
	if (*d != '\0'){
		return EXIT_FAILURE;
	}
	int len = findSmallestPattern(data, pattern);
	data[len] = '\0';
	printf("Amount: %lu\n\n", strlen(data));
	free(data);
	return EXIT_SUCCESS;
}
