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
	errx(EXIT_FAILURE, "usage: breakcaesar");
}

char *
decrypt_caesar(char *encrypted_text, int key, size_t size)
{

	int c = 0;
	char *decrypted_text = malloc(size + 1);

	if (decrypted_text == NULL) {
		err(EXIT_FAILURE, "malloc failed!");
	}

	while (encrypted_text[c] != '\0') {
		if (encrypted_text[c] >= 'A' && encrypted_text[c] <= 'Z') {
			decrypted_text[c] =
			    ((encrypted_text[c] - 'A' - key + 26) % 26) + 'A';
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
	float count = 0;
	float total = 0;
	float char_frequency;
	float distance;

	while (decrypted_text[i] != '\0') {
		if (decrypted_text[i] >= 'A' && decrypted_text[i] <= 'Z') {
			if (decrypted_text[i] == c) {
				count++;
			}

			total++;
		}
		i++;
	}

	char_frequency = count / total;

	return distance = sqrt(pow(frequency - char_frequency, 2));

}

int
count_bigrams(char *decrypted_text)
{
	int i = 0, j, count = 0;

	char *bigrams[28] =
	    { "TH", "HE", "IN", "EN", "NT", "RE", "ER", "AN", "TI", "ES", "ON",
		"AT", "SE", "ND", "OR", "AR", "AL", "TE", "CO", "DE", "TO",
		"RA", "ET",
		"ED", "IT", "SA", "EM", "RO"
	};

	while (decrypted_text[i] != '\0' && decrypted_text[i + 1] != '\0') {
		for (j = 0; j < 28; j++) {
			if (decrypted_text[i] == bigrams[j][0]
			    && decrypted_text[i + 1] == bigrams[j][1]) {
				count++;
				break;
			}
		}
		i++;

	}

	return count;
}

int
count_trigrams(char *decrypted_text)
{
	int i = 0, j, count = 0;

	char *trigrams[16] =
	    { "THE", "AND", "THA", "ENT", "ING", "ION", "TIO", "FOR", "NDE",
		"HAS", "NCE", "EDT", "TIS", "OFT", "STH", "MEN"
	};

	while (decrypted_text[i] != '\0' && decrypted_text[i + 1] != '\0'
	       && decrypted_text[i + 2] != '\0') {
		for (j = 0; j < 16; j++) {
			if (decrypted_text[i] == trigrams[j][0] &&
			    decrypted_text[i + 1] == trigrams[j][1] &&
			    decrypted_text[i + 2] == trigrams[j][2]) {
				count++;
				break;
			}
		}
		i++;
	}

	return count;
}

char *
readstdin(size_t *size)
{
	char c;
	char *temp;
	size_t Bufsize = 8 * 1024;
	size_t i = 0;
	char *buf;

	buf = malloc(Bufsize);
	if (buf == NULL) {
		err(EXIT_FAILURE, "error: malloc failed!");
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

void
find_winner(struct Candidate *candidates[26])
{
	int key, i, j;
	int bigrams = 0;
	int trigrams = 0;
	float distance = 999999;
	int distance_key, bigrams_key, trigrams_key;
	float totaldistance = 0;

	for (key = 0; key < 26; key++) {
		totaldistance = 0;

		for (j = 0; j < 26; j++) {
			totaldistance += candidates[key]->distance[j];
		}

		if (totaldistance < distance) {
			distance = totaldistance;
			distance_key = key;
		}

		if (candidates[key]->bigrams > bigrams) {
			bigrams = candidates[key]->bigrams;
			bigrams_key = key;
		}

		if (candidates[key]->trigrams > trigrams) {
			trigrams = candidates[key]->trigrams;
			trigrams_key = key;
		}
	}

	int selected[26] = { 0 };

	if (distance_key == bigrams_key && bigrams_key == trigrams_key) {
		selected[distance_key] = 1;
	} else if (distance_key == bigrams_key) {
		selected[distance_key] = 1;
		selected[trigrams_key] = 2;
	} else if (distance_key == trigrams_key) {
		selected[distance_key] = 1;
		selected[bigrams_key] = 2;
	} else if (bigrams_key == trigrams_key) {
		selected[bigrams_key] = 1;
		selected[distance_key] = 2;
	} else {
		selected[bigrams_key] = 1;
		selected[trigrams_key] = 2;
		selected[distance_key] = 3;
	}

	for (i = 1; i <= 3; i++) {
		for (key = 0; key < 26; key++) {
			if (selected[key] == i) {
				float totaldist = 0.0f;

				for (j = 0; j < 26; j++) {
					totaldist +=
					    candidates[key]->distance[j];
				}

				printf("%d: %f, %d, %d\n", key, totaldist,
				       candidates[key]->bigrams,
				       candidates[key]->trigrams);

				char filename[20];

				snprintf(filename, sizeof(filename),
					 "key-%d.txt", key);
				FILE *f = fopen(filename, "w");

				if (f != NULL) {
					fprintf(f, "%s\n",
						candidates[key]->text);
					fclose(f);
				}
			}
		}
	}
}

int
main(int argc, char *argv[])
{

	size_t size;
	int i;
	int key;
	struct Candidate *candidates[26];
	char *buf;

	float frequency[] =
	    { 0.08167f, 0.01492f, 0.02782f, 0.04253f, 0.12702f, 0.02228f,
		0.02015f, 0.06094f, 0.06966f, 0.00153f, 0.00772f, 0.04025f,
		0.02406f,
		0.06749f, 0.07507f, 0.01929f, 0.00095f, 0.05987f, 0.06327f,
		0.09056f,
		0.02758f, 0.00978f, 0.02360f, 0.00150f, 0.01974f, 0.00074f
	};

	if (argc != 1) {
		usage();
	}

	buf = readstdin(&size);

	for (key = 0; key <= 25; key++) {
		candidates[key] = malloc(sizeof(struct Candidate));

		candidates[key]->key = key;
		candidates[key]->encryptedsize = size;
		candidates[key]->text = decrypt_caesar(buf, key, size);

		for (i = 0; i <= 25; i++) {
			candidates[key]->distance[i] =
			    euclidean_distance(frequency[i], i + 'A',
					       candidates[key]->text);
		}

		candidates[key]->bigrams = count_bigrams(candidates[key]->text);
		candidates[key]->trigrams =
		    count_trigrams(candidates[key]->text);

	}

	find_winner(candidates);

	free(buf);

	for (key = 0; key <= 25; key++) {
		free(candidates[key]->text);
		free(candidates[key]);
	}

	exit(EXIT_SUCCESS);
}
