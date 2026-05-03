#include <stdio.h>
#include <string.h>
void reverse_helper(char* s, int left, int right)
{
	if (left >= right) {
		return;
	}

	char temp;
	temp = s[left];
	s[left] = s[right];
	s[right] = temp;

	reverse_helper(s, left + 1, right - 1);
}

void reverse(char* s) 
{
	if (s == NULL || *s == '\0') {
		return;
	}

	int len = strlen(s);
	reverse_helper(s, 0, len - 1);
}

int main(void) {
	char str[100];
	printf("Enter string to reverse :");
	fgets(str, sizeof(str), stdin);
	str[strcspn(str, "\n")] = '\0';
	reverse(str);
	printf("Result: %s\n", str);
	return 0;
}