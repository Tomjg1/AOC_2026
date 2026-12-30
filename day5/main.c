// my cat: 3..?bo??r

#include <string.h>



/*

grammer:

command_list = command command_list

command = "[" statment "]"

statemant = number |
	    (["*"|"/"] , number) |
	    (number , "->" , number) |
	    ("oct") |
	    ("bksp")

*/

enum token {
	LBRACK,
	RBRACK,
	MULTIP,
	DIVIDE,
	ARROW,
	OCT,
	BKSP,
};

struct symbolNode {
	enum token tok;
	struct symbolNode *next;
};

struct symbolList {
	struct symbolNode *next;
	struct symbolNode *last;
};

#define getNext(x) ((x) ? (x)->next : NULL)

#define getLast(x) ((x) ? (x)->last : NULL)

#define append(x, n) (getLast(x) ? ((x)->last = (n), (x)->next = (x)->next = (n)) : ((x)->last->next = (n), (x)->last = (n)))


struct parseState {
	const char *data;
	struct symbolList *list;
	const int data_len;
	int current_pos;
};

#define boundsCheck(x, n) ((x)->data_len <= n || (x)->current_pos < 0) 

void consumeSymbol(struct parseState *state)
{
	
}
