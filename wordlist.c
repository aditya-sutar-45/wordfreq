#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "wordlist.h"

struct WordFreq {
  char *word;
  int freq;
};

struct WordList {
  WordFreq *freq;
  int capacity;
  int size;
};

static int compareWordFreq(const void *a, const void *b) {
  const WordFreq *left = a;
  const WordFreq *right = b;

  if (left->freq > right->freq)
    return -1;
  if (left->freq < right->freq)
    return 1;
  return strcmp(left->word, right->word);
}

WordList *initWordList(int initialCapacity) {
  if (initialCapacity <= 0) {
    return NULL;
  }

  WordList *wordlist = malloc(sizeof *wordlist);
  if (wordlist == NULL) {
    return NULL;
  }

  wordlist->freq = calloc(initialCapacity, sizeof(*wordlist->freq));
  if (wordlist->freq == NULL) {
    free(wordlist);
    return NULL;
  }

  wordlist->size = 0;
  wordlist->capacity = initialCapacity;

  return wordlist;
}

int addWord(WordList *wordlist, const char *word) {
  int currentSize = wordlist->size;

  for (int i = 0; i < currentSize; i++) {
    if (wordlist->freq[i].word != NULL &&
        strcmp(wordlist->freq[i].word, word) == 0) {
      wordlist->freq[i].freq++;
      return 0;
    }
  }

  if (currentSize == wordlist->capacity) {
    size_t newCapacity = wordlist->capacity == 0 ? 4 : wordlist->capacity * 2;
    WordFreq *temp =
        realloc(wordlist->freq, newCapacity * sizeof *wordlist->freq);
    if (temp == NULL) {
      return 1;
    }
    wordlist->freq = temp;
    wordlist->capacity = newCapacity;
  }

  size_t wordlen = strlen(word) + 1;

  wordlist->freq[currentSize].word = malloc(wordlen);
  if (wordlist->freq[currentSize].word == NULL) {
    return 1;
  }

  strcpy(wordlist->freq[currentSize].word, word);
  wordlist->freq[currentSize].freq = 1;

  wordlist->size++;

  return 0;
}

void sortWordList(WordList *wordlist) {
  qsort(wordlist->freq, wordlist->size, sizeof *wordlist->freq,
        compareWordFreq);
}

void printWordList(WordList *wordlist) {
  for (int i = 0; i < wordlist->size; i++) {
    printf("%s -> %d\n", wordlist->freq[i].word, wordlist->freq[i].freq);
  }
}

void printTopN(WordList *wordlist, const int N) {
  for (int i = 0; i < N && i < wordlist->size; i++) {
    printf("%s -> %d\n", wordlist->freq[i].word, wordlist->freq[i].freq);
  }
}

void printSize(WordList *wordlist) {
  printf("worlist contains %d unique words.\n", wordlist->size);
}

void freeWordList(WordList *wordlist) {
  for (int i = 0; i < wordlist->size; i++) {
    free(wordlist->freq[i].word);
  }

  free(wordlist->freq);
  wordlist->freq = NULL;
  wordlist->size = 0;
  wordlist->capacity = 0;

  free(wordlist);
}
