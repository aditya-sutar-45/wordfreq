#ifndef WORDLIST_H
#define WORDLIST_H

typedef struct WordFreq WordFreq;
typedef struct WordList WordList;

WordList *initWordList(int initialCapacity);
int addWord(WordList *wordlist, const char *word);
void printWordList(WordList *wordlist);
void printSize(WordList *wordlist);
void freeWordList(WordList *wordlist);

#endif
