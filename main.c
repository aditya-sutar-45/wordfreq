#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_WORD_BUFFER_SIZE 100
#define INITIAL_FREQ_SIZE 100

typedef struct {
  char *word;
  int freq;
} WordFreq;

int validateN(char *num) {
  char *end;
  errno = 0;
  if (*num == 0) {
    return -1;
  }

  long lval = strtol(num, &end, 10);
  if (end == num || *end != '\0' || errno == ERANGE || lval > INT_MAX) {
    return -1;
  }
  int n = (int)lval;

  if (n <= 0) {
    return -1;
  }

  return n;
}

void addWord(WordFreq *wordfreq, int *index, char *word) {
  for (int i = 0; i < *index; i++) {
    if (wordfreq[i].word != NULL && strcmp(wordfreq[i].word, word) == 0) {
      wordfreq[i].freq++;
      return;
    }
  }

  wordfreq[*index].word = calloc(strlen(word) + 1, sizeof(char));
  if (wordfreq[*index].word == NULL) {
    printf("could not allocate memory for the word");
    exit(EXIT_FAILURE);
  }

  strcpy(wordfreq[*index].word, word);

  wordfreq[*index].freq = 1;

  (*index)++;
}

void readFile(FILE *fp, WordFreq *wordfreq, int *index) {
  char *currentWord = malloc(INITIAL_WORD_BUFFER_SIZE);
  if (currentWord == NULL) {
    printf("could not allocate memeory for currentWord");
    exit(EXIT_FAILURE);
  }

  int currentWordLenght = 0;

  int ch;

  while ((ch = fgetc(fp)) != EOF) {
    if (isalnum((unsigned char)ch)) {

      if (currentWordLenght >= INITIAL_WORD_BUFFER_SIZE - 1) {
        printf("current word exceeded the buffer size");
        exit(EXIT_FAILURE);
      }

      currentWord[currentWordLenght] = (char)ch;
      currentWordLenght++;

    } else {
      if (currentWordLenght > 0) {
        currentWord[currentWordLenght] = '\0';
        // printf("%s ", currentWord);
        addWord(wordfreq, index, currentWord);
      }

      currentWordLenght = 0;
    }
  }

  if (currentWordLenght > 0) {
    printf("%s", currentWord);
  }

  free(currentWord);
}

int main(int argc, char **argv) {
  printf("number of arguments: %d\n", argc);

  if (argc != 3) {
    printf("invalid number of arguments\n");
    exit(EXIT_FAILURE);
  }

  const char *path = argv[1];
  const int N = validateN(argv[2]);
  if (N <= 0) {
    printf("invalid argument for N");
    exit(EXIT_FAILURE);
  }

  printf("path to file: %s\n", path);
  printf("N: %d\n", N);

  FILE *fp = fopen(path, "r");

  WordFreq *wordfreq = calloc(INITIAL_FREQ_SIZE, sizeof(WordFreq));
  if (wordfreq == NULL) {
    printf("could not allocate memory");
    exit(EXIT_FAILURE);
  }
  int index = 0;

  if (fp == NULL) {
    printf("unable to open file; path: %s\n", path);
    exit(EXIT_FAILURE);
  }

  readFile(fp, wordfreq, &index);

  printf("\n\n");
  for (int i = 0; i <= index; i++) {
    printf("%s -> %d\n", wordfreq[i].word, wordfreq[i].freq);
  }

  free(wordfreq);
  fclose(fp);

  return 0;
}
