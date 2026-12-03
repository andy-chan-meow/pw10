// ENCODING: KOI8-R 

#include <stdio.h>
#include "stringfunc.h"

#define MAX_TEXT 2000000

//сравняем строки
static int equals(const char *a, const char *b) {
    while (*a != '\0' && *a == *b) {
        a++;
        b++;
    }
    return *a == *b;
}

// Читает весь stdin (файл с текстом) в buf (до max-1 байтов) и дописывает '\0'
static int readText(char *buf, int max) {
    int c;
    int len = 0;
    while ((c = getchar()) != EOF) {
        if (len + 1 >= max) return -1;
        buf[len++] = (char)c;
    }
    buf[len] = '\0';
    return len;
}
//передает в stderr шаблонный вывод
static void printUsage() {
    fputs("Используйте: ./main <маршрут>  < input > output\n", stderr);
    fputs("Маршруты: 1, 2/10, 3/5, 4/8\n", stderr);
}

int main(int argc, char *argv[]) {
    static char text[MAX_TEXT];//масив для текста, берем размер с запасом
    //если передано только название без номера маршрута, то прерываем программу
    if (argc < 2) {
        printUsage();
        return 2;
    }
    //задаем константу с номером маршрута
    const char *route = argv[1];
    if (!(equals(route, "1") || equals(route, "2/10") || equals(route, "3/5") || equals(route, "4/8"))) {
        fputs("Не мой вариант задания\n", stderr);
        return 4;
    }

    //проверяем что передан только номер маршрута (argv[0] == ./main)
    if (argc > 2) {
        fputs("Параметры не нужны\n", stderr);
        printUsage();
        return 2;
    }
    //проверяем длину текста
    int len = readText(text, MAX_TEXT);
    if (len < 0) {
        fputs("Текст слишком большой\n", stderr);
        return 1;
    }
    if (len == 0) {                        
        fputs("Пустой ввод запрещен\n", stderr);
        return 1;
    }
    //выполняем программу номера маршрута
    if (equals(route, "1")) {
        count(text);                       
    } else if (equals(route, "2/10")) {
        printf("%d\n", evenWordLetterSum(text)); 
    } else if (equals(route, "3/5")) {
        textSort(text);                   
    } else {
        cutAllWords(text);                 
    }
    return 0;
}
