#ifndef WORDLIST_H
#define WORDLIST_H

typedef struct WordFreq WordFreq;
typedef struct WordList WordList;

int initWordList(WordList *wordlist, int initialCapacity);
int addWord(WordList *wordlist, const char *word);
void freeWordList(WordList *wordlist);

#endif
