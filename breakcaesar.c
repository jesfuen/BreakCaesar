#include <ctype.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <err.h>
#include <unistd.h>
#include <math.h>


struct Candidate {
    float distance[26];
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
    char *decrypted_text = malloc(size + 1);

    while (encrypted_text[c] != '\0') {
        if (encrypted_text[c] >= 'A' && encrypted_text[c] <= 'Z') {
            decrypted_text[c] = ((encrypted_text[c] - 'A' - key + 26) % 26) + 'A';
        } else {
            decrypted_text[c] = encrypted_text[c];
        }

        c++;

    }

    decrypted_text[c] = '\0';

    return decrypted_text;
}

float
euclidean_distance(float frequency, int c, char *decrypted_text)
{
    int i = 0;
    float count = 0.0f;
    float total = 0.0f;
    float char_frequency;
    float distance;
    // Recibo un caracter a analizar y su frecuencia dada, recorro todo el texto descifrado
    // para obtener la frecuencia de ese caracter en mi texto descifrado y ya se calcularia la
    // distancia euclidea
    while (decrypted_text[i] != '\0') {
        if (decrypted_text[i] >= 'A' && decrypted_text[i] <= 'Z') {
            if (decrypted_text[i] == c) {
                count++;
            }

            total++;
        }
        i++;
    }

    char_frequency = count/total;

    return distance = sqrt(pow(frequency - char_frequency, 2));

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
    int i;
    int key;
    struct Candidate *candidates[26];
    char *buf;
    float frequency[] = {0.08167f,  // a
                         0.01492f,  // b
                         0.02782f,  // c
                         0.04253f,  // d
                         0.12702f,  // e
                         0.02228f,  // f
                         0.02015f,  // g
                         0.06094f,  // h
                         0.06966f,  // i
                         0.00153f,  // j
                        0.00772f,  // k
                        0.04025f,  // l
                        0.02406f,  // m
                        0.06749f,  // n
                        0.07507f,  // o
                        0.01929f,  // p
                        0.00095f,  // q
                        0.05987f,  // r
                        0.06327f,  // s
                        0.09056f,  // t
                        0.02758f,  // u
                        0.00978f,  // v
                        0.02360f,  // w
                        0.00150f,  // x
                        0.01974f,  // y
                        0.00074f   // z};
                        };


    if (argc != 1) {
        usage();
    }

    buf = readstdin(&size);

    // Por cada candidato se crea un struct -> 25 malloc de struct Candidato -> Array de structs Candidato
    for (key = 0; key <= 25; key++) {
        candidates[key] = malloc(sizeof(struct Candidate));

        candidates[key]->key = key;
        candidates[key]->encryptedsize = size;
        candidates[key]->text = decrypt_caesar(buf, key, size);

        // Analisis de cada candidato
        for (i = 0; i <= 25; i++) {
            candidates[key]->distance[i] = euclidean_distance(frequency[i], i + 'A', candidates[key]->text);
        }
        
    }

    free(buf);

    for (key = 0; key <= 25; key++) {
        free(candidates[key]->text);
        free(candidates[key]);
    }
    
    exit(EXIT_SUCCESS);
}