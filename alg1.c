#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

//задаем массивы
#define MAX_FLOAT 128
#define MAXIDLEN 64

// функции для цвета
void set_color_cyan() { printf("\033[36m"); }
void reset_color() { printf("\033[0m"); }

// проверяем может ли символ быть началом идентификатора (буква или _)
int is_ident_start(int c) { return isalpha(c) || c == '_'; }
// может ли символ быть частью идентификатора(буква _ и цифра)
int is_ident_char(int c) { return isalnum(c) || c == '_'; }

int main(int argc, char *argv[]) 
{
    // проверка наличия файла
    if (argc < 2) {
        fprintf(stderr, "Usage: %s file.c\n", argv[0]);
        return 1;
    }
    // открытие файла либо ошибка
    FILE *f = fopen(argv[1], "r");
    if (!f) 
    {
        perror("fopen");
        return 1;
    }

    int state = 0; // 0=код, 1= //комм, 2 = *комм*, 3="стр", 4='симв'
    int c;

    char float_vars[MAX_FLOAT][MAXIDLEN]; // массив для всех float
    int float_count = 0; // колво найденных переменных

    char buffer[MAXIDLEN];
    char last_word[MAXIDLEN] = "";

    while ((c = fgetc(f)) != EOF) {
        if (state == 0) { 
            // коммы
            if (c == '/') {
                int next = fgetc(f);
                if (next == '/') { state = 1; putchar(c); putchar(next); continue; }
                else if (next == '*') { state = 2; putchar(c); putchar(next); continue; }
                else { ungetc(next, f); putchar(c); continue; }
            }
            // стр и символы
            else if (c == '"') { state = 3; putchar(c); continue; }
            else if (c == '\'') { state = 4; putchar(c); continue; }

            // идентификатор
            else if (is_ident_start(c)) {
                int i = 0;
                buffer[i++] = c;
                while ((c = fgetc(f)) != EOF && is_ident_char(c)) {
                    if (i < MAXIDLEN-1) buffer[i++] = c;
                }
                buffer[i] = '\0';

                // float
                if (strcmp(last_word, "float") == 0 && float_count < MAX_FLOAT) {
                    strcpy(float_vars[float_count++], buffer);
                }

                // нужно ли светьить
                int light = 0;
                for (int j = 0; j < float_count; j++) {
                    if (strcmp(buffer, float_vars[j]) == 0) 
                    {
                        set_color_cyan();
                        light = 1;
                        break;
                    }
                }

                printf("%s", buffer);
                if (light) reset_color();

                // запоминаем текущее слово для проверки float
                strcpy(last_word, buffer);

                if (c != EOF) putchar(c);
                continue;
            }
            else {
                putchar(c);
                last_word[0] = '\0';
            }
        }
        else if (state == 1) { // одностр комм
            putchar(c);
            if (c == '\n') state = 0;
        }
        else if (state == 2) { // многостр комм
            putchar(c);
            if (c == '*') {
                int next = fgetc(f);
                if (next == '/') { putchar(next); state = 0; continue; }
                else ungetc(next, f);
            }
        }
        else if (state == 3) { // строка
            putchar(c);
            if (c == '"') state = 0;
        }
        else if (state == 4) { // символ
            putchar(c);
            if (c == '\'') state = 0;
        }
    }

    fclose(f);
    return 0;
}
