#include <ctype.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <err.h>
#include <unistd.h>

struct Candidate {
    float distance;
    int bigrams;
    int trigrams;
    int key;
    size_t encryptedsize;
    char *text;
};

void
usage()
{
    errx(EXIT_FAILURE,"usage: breakcaesar");
}

char *
decrypt_caesar(char *encrypted_text, int key, size_t size)
{

    int c = 0;
    char *decrypted_text = malloc(size);

    while (encrypted_text[c] != '\0') {
        if (encrypted_text[c] >= 'A' && encrypted_text[c] <= 'Z') {
            decrypted_text[c] = ((encrypted_text[c] - 'A' - key + 26) % 26) + 'A';
        } else {
            decrypted_text[c] = encrypted_text[c];
        }

        c++;

    }

    return decrypted_text;
}

char*
readstdin(size_t *size)
{
    char c;
    char *temp;
    size_t Bufsize = 8*1024;
    size_t i = 0;
    char *buf;

    buf = malloc(Bufsize);
    if (buf == NULL) {
        err(EXIT_FAILURE,"error: malloc failed!");
    }

    while ((c = getchar()) != EOF) {

        c = toupper(c);
        
        if (i > Bufsize - 1) {
            Bufsize += Bufsize;
            temp = realloc(buf, Bufsize);
            if (temp == NULL) {
                free(buf);
                err(EXIT_FAILURE, "error: realloc failed!");
            }
            buf = temp;

        }

        buf[i++] = c;
    }

    buf[i] = '\0';

    *size = i;

    return buf;
}


int
main(int argc, char *argv[])
{

    size_t size; // Tamaño en bytes 
    int i; // Clave
    struct Candidate *candidates[26];
    char *buf;


    if (argc != 1) {
        usage();
    }

    buf = readstdin(&size);

    // Por cada candidato se crea un struct -> 25 malloc de struct Candidato -> Array de structs Candidato
    for (i = 0; i <= 25; i++) {
        candidates[i] = malloc(sizeof(struct Candidate));

        candidates[i]->key = i;
        candidates[i]->encryptedsize = size;
        candidates[i]->text = decrypt_caesar(buf, i, size);

        // Analisis de cada candidato
        
    }

    free(buf);

    for (i = 0; i <= 25; i++) {
        free(candidates[i]->text);
        free(candidates[i]);
    }
    
    exit(EXIT_SUCCESS);
}