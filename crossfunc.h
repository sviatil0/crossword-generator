#include <stdbool.h>

#define MAX_WORD_LENGTH 15
#define MAX_WORD_NUM 20
#define BOARD_SIDE_SIZE 15

typedef struct{
    char word [MAX_WORD_LENGTH+1];
    int location[2][MAX_WORD_LENGTH];
    int length;
    bool isPlaced; 
    bool isVertical;
    char shuffledWord[MAX_WORD_LENGTH+1];
} Word;


void PlaceWordsToFile(Word words[], int length, char board[][BOARD_SIDE_SIZE + 1], FILE*openedFile);
void DisplayToFile(char board[][BOARD_SIDE_SIZE + 1], FILE * openedFile);
void ShuffleWordsAndDisplayToFile(Word woyyrds[], int wordCount, FILE* openedFile);
void ShuffleWordsAndDisplay(Word words[], int wordCount);
void updateTheBoard(char board[][BOARD_SIDE_SIZE +1], Word words[], int length);
bool isAValidIndex(int row, int col);
bool PlaceHorizontally(Word *wordToPlace, Word wordToIntersect, int indexLetterToIntersect,int indexLetterInThePlacingWord, char board[][BOARD_SIDE_SIZE + 1]);
bool PlaceVertically(Word *wordToPlace, Word wordToIntersect, int indexLetterToIntersect, int indexLetterInThePlacingWord, char board[][BOARD_SIDE_SIZE + 1]);
int FindLetterIndex(char *chr, char word[]);
int FindIdexesOfSameLetters(int indexes[][MAX_WORD_LENGTH], Word word1, Word word2);
void PutWordsOnTheBoard(Word words[], int wordCount, char board[][BOARD_SIDE_SIZE + 1]);
void DisplayShuffled(char shuffledWords[][MAX_WORD_LENGTH + 1], int wordCount);
void PlaceWords(Word words[], int length, char board[][BOARD_SIDE_SIZE+1]);
void DisplayWords(Word words[], int length);
void SortWords(Word words[], int length);
void swap(Word *word1, Word *word2);
void Reset(char board[][BOARD_SIDE_SIZE+1]);
int ReadWordsFromFile(char *fileName, Word words[]);
void Display(char board[][BOARD_SIDE_SIZE+1]);
void ResetPuzzleBoard(char puzzleBoard[][BOARD_SIDE_SIZE + 1], char board[][BOARD_SIDE_SIZE+1]);
void ConvertWordToUpper(char *word, int length);
bool ValidateTheWord(char *word, int length);
int ReadWordsFromCLI(Word words[]);
int DynamicStrLen(char *str);