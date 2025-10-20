#!/usr/local/bin/tcc -run

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

typedef struct File {
    unsigned char* data;
    long int len;
} File;

int file_exist(const char* filename) {
    return access(filename, F_OK) == 0;
}

File read_entire_file(const char* filename)
{
    FILE *f = fopen(filename, "r");
    fseek(f, 0, SEEK_END);
    long fsize = ftell(f);
    fseek(f, 0, SEEK_SET);

    unsigned char *string = malloc(fsize);
    fread(string, fsize, 1, f);
    fclose(f);

    return (File) {
        .len = fsize,
        .data = string,
    };
}

void file_free(File file)
{
    free(file.data);
}

void write_entire_file(File file, const char* filename)
{
    FILE *f = fopen(filename, "w");
    fwrite(file.data, file.len, 1, f);
    fclose(f);
}

// TODO: faire file append / appendf pour autre projet
int file_append(File file, int at, const char* str)
{
    int len = strlen(str);
    memcpy(&file.data[at], str, len);
    return len;
}

// TODO: str -> format, ... | vsnprintf
int file_appendf(File file, int at, const char* format, ...)
{
    int len = strlen(format);
    memcpy(&file.data[at], format, len);
    return len;
}

// int cmp(const char *s1, const char *s2, int n)
// {
//     for (int i = 0; i < n; i++) {
//         if (s1[i] == 0 || s2[i] == 0 || s1[i] != s2[i]) {
//             return s1[i] - s2[i];
//         }
//     }
//     return 0;
// }

int cmp(const char *_l, const char *_r, size_t n)
{
	const unsigned char *l=(void *)_l, *r=(void *)_r;
	if (!n--) return 0;
	for (; *l && *r && n && *l == *r ; l++, r++, n--);
	return *l - *r;
}

typedef struct Parser {
    const char *filename;
    int line, offset;
    File file;
} Parser;

Parser parse_html_file(const char *filename)
{
    Parser parser = {0};
    parser.filename = filename;
    parser.file = read_entire_file(filename);
    parser.line = 0;
    parser.offset = 0;
    return parser;
}

int main()
{
    Parser p = parse_html_file("DOC.md");
    while (p.token != TOKEN_ENDFILE) {
        switch(p.token) {
        case TOKEN_SET:
            next_token(&p);
            if (p.token != TOKEN_SYMBOL) printerr(&p, "je veut un symbole");
            char *name = p.symbole;
            next_token(&p);
            if (p.token != TOKEN_EQUAL) printerr(&p, "je veut un symbole");
            next_token(&p);
            if (p.token != TOKEN_STR) printerr(&p, "zmdbuv");
            char *value = p.symbole;
            add_variable(name, value);
            break;
        case TOKEN_GET:
            break;
        }
    }
    for (int i = 0; i < file.len; i++) {
        if (file.data[i] == '<') {
            i++;
            if (cmp(&file.data[i], "set", 3) == 0) {

            }
            // "set"
            // "get"
            // "if"
            // "for"
            // "while"
        }
    }
}
