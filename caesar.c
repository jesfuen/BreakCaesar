#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <err.h>
#include <limits.h>

void
usage()
{
    errx(EXIT_FAILURE,"usage: caesar int");
}

int
to_int(char *str)
{
    char *endptr;
    long number;

    number = strtol(str,&endptr,10);
    if (number < 0 ||  number > INT_MAX || *endptr != '\0') {
        errx(EXIT_FAILURE, "error: bad value %s", str);
    }

    return (int)number;
}


char
caesar_encrypt(char position, int key) {
    
    int eqkey;

    eqkey = (key % 25);

    if (position < 'A' || position > 'Z') {
        return position;
    } else if (position + eqkey > 'Z') {
        position = ((position + eqkey) - 'Z') + 'A' - 1;
        return position;
    } else {
        return position + eqkey;
    }
}


int
main(int argc, char *argv[])
{
    int key;
    char c;
    char upper;
    char encrypt;

    if (argc != 2) {
        usage();
    }

    key = to_int(argv[1]);


    while((c = fgetc(stdin)) != EOF) {
        upper = toupper(c);
        encrypt = caesar_encrypt(upper,key);
        printf("%c",encrypt);
    }

    exit(EXIT_SUCCESS);
}