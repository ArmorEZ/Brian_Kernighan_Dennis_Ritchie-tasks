#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct line_node {
    int line_number;          // Само число — номер строки, где мы нашли слово
    struct line_node *next;   // Адрес следующего такого же слова
};

struct tree_node {
    char *word;               // Адрес в памяти, где по буквам записано само слово.
    struct line_node *lines;  // Указатель на начало списка номеров строк.
    struct tree_node *left;   // Указатель на слово, которое стоит раньше по алфавиту. 
    struct tree_node *right;  // Указатель на слово, которое стоит позже по алфавиту. 
};

struct line_node *add_line(struct line_node *head, int line_num)
{
    struct line_node *newNode = malloc(sizeof(struct line_node));
    if (newNode == NULL) {
        printf(stderr, "Error: Failed to allocate memory for the line number!\n");
        exit(1);
    }
    newNode->line_number = line_num; //Записываем номер строки в поле line_number нового узла
    newNode->next = head;
    return newNode;
}

/* Функция добавляет слово в дерево.
   Если слова нет — создает узел.
   Если есть — просто добавляет новый номер строки в список.
*/
struct tree_node* add_word(struct tree_node *p, char *w, int line_num)
{
    int cond;
    if (p == NULL) {
        p = malloc(sizeof(struct tree_node));
        if (p == NULL) {
            printf(stderr, "Error: Failed to allocate memory for the tree node!\n");
            exit(1);
        }
        p->word = _strdup(w);
        if (p->word == NULL) {
            printf(stderr, "Error: Could not allocate memory for the word!\n");
            free(p);
            exit(1);
        }
        p->lines = NULL;
        p->lines = add_line(p->lines, line_num);
        p->left = p->right = NULL;
    }
    else if ((cond = strcmp(w, p->word)) == 0) {
        if (p->lines->line_number != line_num) {
            p->lines = add_line(p->lines, line_num); // проверка на совпадение номера строки
        }
    }
    else if (cond < 0) {
        p->left = add_word(p->left, w, line_num);
    }
    else {
        p->right = add_word(p->right, w, line_num);
    }
    return p;
}

int is_noise(char *word)
{
    char *noise_words[] = { "и", "или", "но", "а", "в", "на", "с", "же", "бы", "то", NULL };
    for (int i = 0; noise_words[i] != NULL; ++i) {
        if (strcmp(word, noise_words[i]) == 0) { //сравнение строк
            return 1;
        }
    }
    return 0;
}

/* Функция извлекает следующее слово из текста.
   w - куда сохранить, limit - макс. длина, line_num - адрес счетчика строк. */

int get_word(char *w, int limit, int *line_num)
{
    int c;
    char *w_ptr = w;

    while ((c = getchar()) != EOF && !isalpha(c)) {
        if (c == '\n') {
            (*line_num)++;
        }
    }

    if (c == EOF) return EOF;

    *w_ptr++ = tolower(c); // Записываем букву в массив w и сдвигаем указатель на следующую ячейку
    for (; --limit > 1; w_ptr++) {
        c = getchar();
        if (!isalpha(c)) {
            ungetc(c, stdin);
            break;
        }
        *w_ptr = tolower(c);
    }
    *w_ptr = '\0';
    return w[0];
}

void print_tree(struct tree_node *p)
{
    if (p != NULL) {
        print_tree(p->left);
        printf("%-20s: ", p->word);
        //Печатаем все номера строк, привязанные к этому слову
        struct line_node *curr = p->lines;
        while (curr != NULL) {
            printf("%d ", curr->line_number);
            curr = curr->next;
        }
        printf("\n");
        print_tree(p->right);
    }
}

int main()
{
    struct tree_node *root = NULL;
    char word[100];
    int current_line = 1;

    printf("Enter text:\n");

    while (get_word(word, 100, &current_line) != EOF) {
        if (word[0] != '\0' && !is_noise(word)) {
            root = add_word(root, word, current_line);
        }
    }
    
    printf("\nThe cross-reference table:\n");
    print_tree(root);

    return 0;
}