#ifndef WORDLIST_H
#define WORDLIST_H

typedef struct WordFreq WordFreq;
typedef struct WordList WordList;

WordList *initWordList(int initialCapacity);
int addWord(WordList *wordlist, const char *word);
void sortWordList(WordList *wordlist);
void printWordList(WordList *wordlist);
void printTopN(WordList *wordlist, const int N);
void printSize(WordList *wordlist);
void freeWordList(WordList *wordlist);

#endif
