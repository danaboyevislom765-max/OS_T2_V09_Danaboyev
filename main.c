/*
 * OS, 2-topshiriq, 9-variant: kiritilgan satrni so'zlarga ajratib,
 * har bir so'zni alohida ajratilgan xotirada char ** massivga saqlash.
 * Talaba: Danaboyev Islom, 312-24 guruh.
 *
 * Kompilyatsiya: gcc -Wall -Wextra -o main main.c
 * Tekshirish:    valgrind --leak-check=full ./main
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* So'z ajratuvchi belgi: bo'shliq, tab, qator oxiri belgilari. */
static int is_sep(char c)
{
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

/*
 * Standart kiritishdan istalgan uzunlikdagi qatorni o'qiydi.
 * Bufer realloc bilan o'sadi; '\n' olib tashlanadi.
 * Xotira yetmasa yoki hech narsa o'qilmasa NULL qaytaradi.
 * Qaytgan satrni chaqiruvchi free() qiladi.
 */
static char *read_line(void)
{
    size_t cap = 16, len = 0;
    char *buf = malloc(cap);

    if (buf == NULL)
        return NULL;
    buf[0] = '\0';

    while (fgets(buf + len, (int)(cap - len), stdin) != NULL) {
        len += strlen(buf + len);
        if (len > 0 && buf[len - 1] == '\n') {
            buf[len - 1] = '\0';
            return buf;
        }
        if (len + 1 >= cap) {                 /* bufer to'ldi, kengaytiramiz */
            char *tmp = realloc(buf, cap * 2);
            if (tmp == NULL) {
                free(buf);
                return NULL;
            }
            buf = tmp;
            cap *= 2;
        }
    }
    if (len == 0) {                           /* EOF, hech narsa o'qilmadi */
        free(buf);
        return NULL;
    }
    return buf;                               /* oxirida '\n' bo'lmagan qator */
}

/* Bitta so'zni (uzunligi len) yangi ajratilgan xotiraga nusxalaydi. */
static char *copy_word(const char *start, size_t len)
{
    char *w = malloc(len + 1);

    if (w == NULL)
        return NULL;
    memcpy(w, start, len);
    w[len] = '\0';
    return w;
}

/* words[0..count-1] ni va words massivining o'zini bo'shatadi. */
static void free_words(char **words, int count)
{
    for (int i = 0; i < count; i++)
        free(words[i]);
    free(words);
}

/*
 * s satrini so'zlarga ajratadi.
 * Natija pointer orqali qaytariladi: *out - yangi char ** massiv,
 * *count - so'zlar soni. Muvaffaqiyatli bo'lsa 0, xotira yetmasa -1.
 * So'z topilmasa *out = NULL, *count = 0 va 0 qaytariladi.
 */
static int split_words(const char *s, char ***out, int *count)
{
    int n = 0;
    const char *p;

    *out = NULL;
    *count = 0;

    /* 1-o'tish: so'zlar sonini hisoblaymiz (massiv aniq o'lchamda ajratiladi) */
    for (p = s; *p != '\0'; ) {
        while (*p != '\0' && is_sep(*p))
            p++;
        if (*p == '\0')
            break;
        n++;
        while (*p != '\0' && !is_sep(*p))
            p++;
    }
    if (n == 0)
        return 0;

    char **words = malloc((size_t)n * sizeof *words);
    if (words == NULL)
        return -1;

    /* 2-o'tish: har bir so'z uchun alohida xotira ajratamiz */
    int i = 0;
    p = s;
    while (i < n) {
        while (is_sep(*p))
            p++;
        const char *start = p;
        while (*p != '\0' && !is_sep(*p))
            p++;
        words[i] = copy_word(start, (size_t)(p - start));
        if (words[i] == NULL) {
            free_words(words, i);             /* hozirgacha ajratilganlarni bo'shatamiz */
            return -1;
        }
        i++;
    }
    *out = words;
    *count = n;
    return 0;
}

int main(void)
{
    char **words = NULL;
    int count = 0;

    printf("Satr kiriting: ");
    char *line = read_line();
    if (line == NULL) {
        printf("Xato: satr o'qilmadi yoki xotira yetarli emas.\n");
        return 1;
    }

    if (split_words(line, &words, &count) != 0) {
        printf("Xato: xotira ajratib bo'lmadi.\n");
        free(line);
        return 1;
    }
    if (count == 0) {
        printf("Xato: satrda birorta ham so'z yo'q.\n");
        free(line);
        return 1;
    }

    printf("So'zlar soni: %d\n", count);
    for (int i = 0; i < count; i++)
        printf("  words[%d] = \"%s\" (uzunligi %zu, manzil %p)\n",
               i, words[i], strlen(words[i]), (void *)words[i]);

    free_words(words, count);
    words = NULL;                             /* dangling pointer bo'lmasligi uchun */
    free(line);
    return 0;
}
