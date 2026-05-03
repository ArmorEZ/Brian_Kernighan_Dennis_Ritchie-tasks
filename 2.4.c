#include <stdio.h>
#include <string.h>
#define size 100


static void squeeze(char s1[], char s2[])
{
	if (s1 == NULL || s2 == NULL) {
		printf("An empty line has been entered");
		return;
	}
	int i, j, k;
	int found;

	for (i = 0, j = 0; s1[i] != '\0'; i++) {
		found = 0;
		for (k = 0; s2[k] != '\0'; k++) {
			if (s1[i] == s2[k]) {
				found = 1;
				break;
			}
		}
		if (found == 0) {
			s1[j] = s1[i];
			j++;
		}
	}
	s1[j] = '\0';
}


int main(void)
{
	
	char s1[size];
	char s2[size];

	printf("Enter s1: ");
	
	if (fgets(s1, size, stdin) == NULL) {
		return 1;
	}
	printf("Enter s2: ");
	
	if (fgets(s2, size, stdin) == NULL) {
		return 1;
	}

	s1[strcspn(s1, "\n")] = '\0';
	s2[strcspn(s2, "\n")] = '\0';
	
	squeeze(s1, s2);
	
	printf("Result: %s\n", s1);

	return 0;
}