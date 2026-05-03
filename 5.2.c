#include <stdio.h>
#include <ctype.h>
#define SIZE 100


char buf[SIZE]; 
int bufp = 0;     

int getch(void) {
	if (bufp > 0) {
		return buf[--bufp];
	}
	else {
		return getchar();
	}
}

void ungetch(int c) {
	if (bufp >= SIZE) {
		printf("ungetch: too many characters\n");
	}
	else {
		buf[bufp++] = c;
	}
}

static int getfloat(float *pn) {
	int c, sign;
	float power = 1.0;

	while (isspace(c = getch()));

	if (!isdigit(c) && c != EOF && c != '+' && c != '-' && c != '.') {
		ungetch(c);
		return 0;
	}

	sign = (c == '-') ? -1 : 1;

	if (c == '+' || c == '-') {
		int next;
		next = getch();

		if (!isdigit(next) && next != '.') {
			ungetch(next);
			ungetch(c);
			return 0;
		}
		c = next;

	}
	
	for (*pn = 0.0; isdigit(c); c = getch()) {
		*pn = 10.0 * (*pn) + (c - '0');
	}
	
	if (c == '.') {
		while (isdigit(c = getch())) {
			*pn = 10.0 * (*pn) + (c - '0');
			power *= 10.0;
		}
	}

	*pn = (sign * (*pn)) / power;

	if (c != EOF) {
		ungetch(c);
	}

	return c;

}


int main(void) 
{
	float val;
	printf("Enter number: ");

	int result = getfloat(&val);

	if (result > 0) {
		printf("A number has been read: %g\n", val);
	}
	else if (result == 0) {
		printf("Error: Wrong number entered.\n");
	}
	else {
		printf("The end of the input has been reached (EOF).\n");
	}

	return 0;
}