#include <stdio.h>

enum {
	NORMAL,
	BLOCK_COMMENT,
	LINE_COMMENT,
	STRING,
	CHARACTER,
	SLASH_HINT,
	STAR_HINT,
	STRING_ESCAPE,
	CHARACTER_ESCAPE,
};


int main(void) 
{
	int sym;
	int state = NORMAL;

	while ((sym = getchar()) != EOF) {
		switch (state) {
			
			case NORMAL:
				if (sym == '/') {
					state = SLASH_HINT;
				}
				else if (sym == '"') {
					state = STRING;
					putchar(sym);
				}
				else if (sym == '\'') {
					state = CHARACTER;
					putchar(sym);
				}
				else {
					putchar(sym);
				}
				break;
			
			case SLASH_HINT:
				if (sym == '*') {
					state = BLOCK_COMMENT;
				}
				else if (sym == '/') {
					state = LINE_COMMENT;
				}
				else {
					putchar('/');
					ungetc(sym, stdin);
					state = NORMAL;
				}
				break;
			
			case BLOCK_COMMENT:
				if (sym == '*') {
					state = STAR_HINT; 
				}
				break;
			
			case STAR_HINT:
				if (sym == '/') {
					putchar(' ');
					state = NORMAL;
				}
				
				else if (sym == '*');

				else {
					state = BLOCK_COMMENT;
				}
				break;
			
			case LINE_COMMENT:
				if (sym == '\n') {
					putchar(sym);
					state = NORMAL;
				}
				break;

			case STRING:
				putchar(sym);
				if (sym == '"') {
					state = NORMAL;
				}
				else if (sym == '\\') {
					state = STRING_ESCAPE;
				}
				break;
			
			case STRING_ESCAPE:
				putchar(sym);
				state = STRING;
				break;

			case CHARACTER:
				putchar(sym);
				if (sym == '\'') {
					state = NORMAL;
				}
				else if (sym == '\\') {
					state = CHARACTER_ESCAPE;
				}
				break;
			
			case CHARACTER_ESCAPE:
				putchar(sym);
				state = CHARACTER;
				break;

		}
	}

	if (state == BLOCK_COMMENT || state == STAR_HINT) {
		fprintf(stderr, "Error: The file ended inside a block comment (/*...)\n");
	}
	else if (state == STRING || state == STRING_ESCAPE) {
		fprintf(stderr, "Error: the file ended inside a string constant (\"...)\n");
	}

	return 0;

}