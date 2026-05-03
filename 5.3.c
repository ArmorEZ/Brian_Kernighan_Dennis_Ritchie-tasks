#include <stdio.h>
#include <string.h>

static void my_strcat(char* s, const char* t)
{
	if (s == NULL || t == NULL) {
		return;
	}

	while (*s != '\0') {
		s++;
	}

	for (; *t != '\0'; s++, t++) {
		*s = *t;
	}
	*s = '\0';

}

int main(void) {
    char str1[100];
    char str2[50];

    printf("Enter first string: ");
    if (fgets(str1, sizeof(str1), stdin)) {
        str1[strcspn(str1, "\n")] = '\0';
    }

    printf("Enter second string: ");
    if (fgets(str2, sizeof(str2), stdin)) {
        str2[strcspn(str2, "\n")] = '\0';
    }

    my_strcat(str1, str2);

    printf("Result: %s\n", str1);

    return 0;
}