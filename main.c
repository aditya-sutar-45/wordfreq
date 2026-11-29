#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "wordlist.h"

#define INITIAL_WORD_BUFFER_SIZE 100
#define INITAL_LIST_SIZE 10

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

int readFile(FILE *fp, WordList *wordlist) {
  char *currentWord = malloc(INITIAL_WORD_BUFFER_SIZE);
  if (currentWord == NULL) {
    printf("could not allocate memeory for currentWord");
    return 1;
  }

  int currentWordLenght = 0;

  int ch;

  while ((ch = fgetc(fp)) != EOF) {
    if (isalnum((unsigned char)ch)) {

      if (currentWordLenght >= INITIAL_WORD_BUFFER_SIZE - 1) {
        printf("current word exceeded the buffer size");
        free(currentWord);
        return 1;
      }

      currentWord[currentWordLenght] = (char)tolower((unsigned char)ch);
      currentWordLenght++;

    } else {
      if (currentWordLenght > 0) {
        currentWord[currentWordLenght] = '\0';
        // printf("%s ", currentWord);
        if (addWord(wordlist, currentWord) != 0) {
          printf("could not add: %s into the list\n", currentWord);
          free(currentWord);
          return 1;
        }
      }

      currentWordLenght = 0;
    }
  }

  if (currentWordLenght > 0) {
    currentWord[currentWordLenght] = '\0';
    if (addWord(wordlist, currentWord) != 0) {
      printf("could not add: %s into the list\n", currentWord);
      free(currentWord);
      return 1;
    }
  }

  free(currentWord);
  return 0;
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
  if (fp == NULL) {
    printf("unable to open file; path: %s\n", path);
    exit(EXIT_FAILURE);
  }

  WordList *wordlist = initWordList(INITAL_LIST_SIZE);
  if (wordlist == NULL) {
    printf("failed to initialize the wordlist");
    fclose(fp);
    exit(EXIT_FAILURE);
  }

  if (readFile(fp, wordlist) != 0) {
    printf("something went wrong while reading file\n");
    freeWordList(wordlist);
    fclose(fp);
    exit(EXIT_FAILURE);
  }

  printWordList(wordlist);
  printf("\n");
  printSize(wordlist);

  freeWordList(wordlist);
  fclose(fp);

  return 0;
}
