#include <linux/limits.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>
#include <stdlib.h>
#include <wchar.h>
#include <locale.h>

/* type 1: "abcdefghijklmnopqrstuvwxyzæøåABCDEFGHIJKLMNOPQRSTUVWXYZÆØÅ1234567890 !#%&/()[]{}:;-_" */
#define type 1

void getEncodedChar(char** encoded, char* letter_set, char c) {
    int i = 0;
    for (; i < strlen(letter_set); i++) {
        if (letter_set[i] == c) break;
    }
    char str[16];

    if (i < 10)
        sprintf(str, "%02d", i);
    else
        sprintf(str, "%d", i);

    *encoded = malloc(strlen(str) + 1);
    if (*encoded == NULL) return;
    
    printf("%s, ", str);

    strcpy(*encoded, str);
}

void getDecodedChars(char* encoded, char* letter_set, char* num) {
    int i = atoi(num);
    
    char str = '0';
    str = letter_set[i];

    *encoded = str;
}


int main(int argc, char** argv) {
    setlocale(LC_ALL, "");

    if (argc < 2) { 
        printf("usage: %s decode/encode <file>\n", argv[0]);
        return 0;
    }


    char letter_set[512];
    if (type == 1) {
        sprintf(letter_set, "%s", "abcdefghijklmnopqrstuvwxyzæøåABCDEFGHIJKLMNOPQRSTUVWXYZÆØÅ1234567890 !#%&/()[]{}:;-_\r\n\t");
    }

    if (strcmp(argv[1], "decode") == 0) {
        if (strcmp(&argv[2][-3], ".nm") == 0) {
            printf("Expected input file that ends with '.nm'\n");
            return 0;
        }

        FILE* readfile, *writefile;

        char new_name[PATH_MAX];
        sprintf(new_name, "%.*s", (int)strlen(argv[2]) - 3, argv[2]);
    
        printf("new name: %s\n", new_name);

        readfile = fopen(argv[2], "r");
        writefile = fopen(new_name, "w");

        if (readfile == NULL) {
            printf("Not able to open the file.\n");
            return 1;
        }
        if (writefile == NULL) {
            printf("Not able to write to the decoded file.\n");
            return 1;
        }

        char buf[PATH_MAX];
        char temp[100];

        while(fgets(temp, 100, readfile)) {
            sprintf(buf, "%s", temp);
        }

        for (int i = 0; i < strlen(buf)/2; i++) {
            if (buf[i] != '\0' && buf[i+1] != '\0') {
                char combined[3];
                sprintf(combined, "%c%c", buf[i], buf[i+1]);

                char decoded;
                getDecodedChars(&decoded, letter_set, combined);

                fprintf(writefile, "%c", decoded); 
            }
        }
        
        fclose(readfile);
        fclose(writefile);  
    } else if (strcmp(argv[1], "encode") == 0) {
        FILE* readfile, *writefile;

        char new_name[PATH_MAX];
        sprintf(new_name, "%s.nm", argv[2]);

        readfile = fopen(argv[2], "r");
        writefile = fopen(new_name, "w");

        if (readfile == NULL) {
            printf("Not able to open the file.");
            return 1;
        }
        if (writefile == NULL) {
            printf("Not able to write to the encoded file.");
            return 1;
        }

        char buf[100];

        while(fgets(buf, 100, readfile)) {
            for (int i = 0; i < 100; i++) {
                if (buf[i] != '\0') {
                    char* encoded;
                    getEncodedChar(&encoded, letter_set, buf[i]);
                    if (encoded == NULL) {
                        return -1;
                    }
                    // printf("%s", encoded);

                    fprintf(writefile, "%s", encoded);
                    
                    free(encoded);
                }
            }
        
        }

        printf("\n");
        
        fclose(readfile);
        fclose(writefile);  

    } else {
        printf("provide either \"decode <file>.nm\" or \"encode <file>\"\n");
    }


    return 0;
}
