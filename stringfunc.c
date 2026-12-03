// ENCODING: KOI8-R
#include <stdio.h>
#include "stringfunc.h"

#define MAX_CODE  256           //максимальное значение кода
#define MAX_WORDS 100000        //максимальное количество слов

//проверяем является ли символ буквой
static int isLetter(unsigned char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
           c >= 0xC0 || c == 0xA3 || c == 0xB3;//коды 192 - 255 выделены под кириллицу. 163 и 179 - коды буквы Ёё
}

//проверяем является ли символ цифрой
static int isDigit(unsigned char c) {
    return c >= '0' && c <= '9';
}

//проверка символа на то что буква или цифра, чтобы не писать isLetter || isDigit в цсловиях 
static int isDigLet(unsigned char c) {
    return isLetter(c) || isDigit(c);
}

//выводим слова
static void putBytes(const char *p, int n) {
    for (int i = 0; i < n; i++) {
        putchar(p[i]);
    }
}

//находим длину слова
static int wordLen(const char *p) {
    int i = 0;
    while (p[i] != '\0' && isDigLet((unsigned char)p[i])) {
        i++;
    }
    return i;
}

//разделяем строку на слова
static int split(const char *text, const char *words[]) {
    int cnt = 0; //количество слов
    int i = 0;
    while (text[i] != '\0' && cnt < MAX_WORDS) {
        if (!isDigLet((unsigned char)text[i])) {   //если в строке символ разделения то пропускаем 
            i++;
            continue;
        }
        words[cnt++] = text + i;   //записываем слово
        i += wordLen(text + i); //пропускаем символы записанного слова
    }
    return cnt;
}

//подсчет букв
static int countLetters(const char *p) {
    int i = 0, letters = 0;
    while (p[i] != '\0' && isDigLet((unsigned char)p[i])) {
        if (isLetter((unsigned char)p[i])) letters++;
        i++;
    }
    return letters;
}
// выводим символ и число его вхождений в тексте
void count(char *text) {
    static unsigned int counts[MAX_CODE];
    if (text == NULL) return;
    for (int c = 0; c < MAX_CODE; c++) counts[c] = 0;

    for (int i = 0; text[i] != '\0'; i++) {
        counts[(unsigned char)text[i]]++;
    }

    for (int c = 0; c < MAX_CODE; c++) {
        if (counts[c] == 0) continue;
        if (c == '\n')      fputs("\\n", stdout);
        else if (c == '\t') fputs("\\t", stdout);
        else if (c == '\r') fputs("\\r", stdout);
        else putchar(c);   //выводим символы 
        printf("\t%u\n", counts[c]);
    }
}

//считаем сумму букв в четных словах
int evenWordLetterSum(char *text) {
    static const char *words[MAX_WORDS];
    if (text == NULL) return -1;
    int cnt = split(text, words);

    int sum = 0;
    for (int i = 1; i < cnt; i += 2) {   //так как массив считает с 0, а мы с 1, то берем только нечетные индексы(четные слова)
        sum += countLetters(words[i]);
    }
    return sum;
}

//сортируем слова в тексте в порядке увеличения их длины 
void textSort(char *text) {
    static const char *words[MAX_WORDS];
    static int lens[MAX_WORDS];   //массив хранящий длины слов
    if (text == NULL) return;
    int cnt = split(text, words);

    for (int i = 0; i < cnt; i++) {
        lens[i] = (int)wordLen(words[i]);
    }

    for (int i = 0; i + 1 < cnt; i++) {
        int swapped = 0;
        for (int j = 0; j + 1 < cnt - i; j++) {
            if (lens[j] > lens[j + 1]) {
                const char *tmp_word = words[j];
                words[j] = words[j + 1];
                words[j + 1] = tmp_word;
                int tmp_len = lens[j];
                lens[j] = lens[j + 1];
                lens[j + 1] = tmp_len;
                swapped = 1;
            }
        }
        if (!swapped) break; //если нечего менять значит отсортировали текст полностью 
    }

    for (int i = 0; i < cnt; i++) {
        putBytes(words[i], wordLen(words[i]));
        putchar('\n');
    }
}

//обрезаем слова, оставляя первую половину слова(или чуть больше)
void cutAllWords(char *text) {
    if (text == NULL) return;
    int i = 0;
    while (text[i] != '\0') {
        if (!isDigLet((unsigned char)text[i])) {   //пропускаем не буквы и числа
            putchar(text[i]);
            i++;
            continue;
        }
        int n = wordLen(text + i);
        
        putBytes(text + i, (n + 1) / 2);   //выводим первую половину слова
        i += n;
    }
}
