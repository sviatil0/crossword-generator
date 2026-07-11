#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "crossfunc.h"
#include <ctype.h>
#include <string.h>



// void DisplayShuffled(char shuffledWords[][MAX_WORD_LENGTH + 1], int wordCount)
// {
//     printf("------------------------\n");
//     for (int i = 0; i < wordCount; ++i)
//     {
//         printf("%s\n", shuffledWords[i]);
//     }
//     printf("------------------------\n");
// }
void ShuffleWordsAndDisplayToFile(Word words[], int wordCount, FILE* openedFile){
    char *tempWord;
    for (int i = 0; i < wordCount; ++i)
    {
        if (words[i].isPlaced)
        {
            tempWord = strfry(words[i].word);
            strcpy(words[i].shuffledWord, tempWord);
        }
    }

    for (int i = 0; i < wordCount; ++i)
    {
        if (words[i].isPlaced)
        {
            if (words[i].isVertical)
            {
                fprintf(openedFile,"row %2d, column %2d Down    %s\n", words[i].location[0][0], words[i].location[1][0], words[i].shuffledWord);
            }
            else
            {

                fprintf(openedFile,"row %2d, column %2d Across  %s\n", words[i].location[0][0], words[i].location[1][0], words[i].shuffledWord);
            }
        }
    }
}





void ShuffleWordsAndDisplay(Word words[], int wordCount)
{
    char *tempWord;
    for (int i = 0; i < wordCount; ++i)
    {
        if (words[i].isPlaced)
        {
            tempWord = strfry(words[i].word);
            strcpy(words[i].shuffledWord, tempWord);
        }
    }

    for (int i = 0; i < wordCount; ++i)
    {
        if (words[i].isPlaced)
        {
            if (words[i].isVertical)
            {
                printf("row %2d, column %2d Down    %s\n", words[i].location[0][0], words[i].location[1][0], words[i].shuffledWord);
            }
            else
            {

                printf("row %2d, column %2d Across  %s\n", words[i].location[0][0], words[i].location[1][0], words[i].shuffledWord);
            }
        }
    }
}

// void PutWordsOnTheBoard(Word words[], int wordCount, char board[][BOARD_SIDE_SIZE + 1])
// {
//     for (int i = 0; i < wordCount; ++i)
//     {
//         if (words[i].isPlaced)
//         {
//             for (int j = 0; i < words[i].length; ++j)
//             {
//                 int row = words[i].location[0][j];
//                 int col = words[i].location[1][j];
//                 board[row][col] = words[i].word[j];
//             }
//         }
//     }
// }
void PlaceWords(Word words[], int length, char board[][BOARD_SIDE_SIZE + 1])
{
    int firstWordFirstIndexRow = (BOARD_SIDE_SIZE / 2 + BOARD_SIDE_SIZE % 2) - 1;
    int firstWordFirstIndexCol = ((BOARD_SIDE_SIZE - words[0].length) / 2) - 1;
    int structLoopIndex = 0;
    for (int i = firstWordFirstIndexCol; i < firstWordFirstIndexCol + words[0].length; ++i)
    {

        words[0].location[0][structLoopIndex] = firstWordFirstIndexRow;
        words[0].location[1][structLoopIndex] = i;

        // board[firstWordFirstIndexRow][i] = words[0].word[structLoopIndex];
        structLoopIndex++;
    }
    words[0].isPlaced = true;
    words[0].isVertical = false;
    // updateTheBoard(board, words,length);
    // Placing the words starting from number 2
    updateTheBoard(board,words,length);
    int indexesOfSameLetters[2][MAX_WORD_LENGTH]; // 1 row index in the word itsefl, 2 row index in the word to intersect
    int numberOfSameLetters;
    bool isPlaced;
    bool atLeastOnePlaced;
    do
    {
        atLeastOnePlaced = false;
        for (int i = 1; i < length; ++i) // i is words to place
        {                                // goes through all the words trying to place them
            updateTheBoard(board, words, length);
            isPlaced = false;
            if (!words[i].isPlaced)
            {
                for (int j = length - 1; j >= 0; --j) // j are the words to intersect, going from the last word placed maximizes the chances to place the most possible words
                {
                    // goes through already placed words
                    if (!words[j].isPlaced)
                        continue;
                    numberOfSameLetters = FindIdexesOfSameLetters(indexesOfSameLetters, words[i], words[j]);

                    if (numberOfSameLetters == 0)
                        continue;

                    if (!words[j].isVertical)
                    {

                        for (int l = 0; l < numberOfSameLetters; ++l)
                        {

                            if (PlaceVertically(&words[i], words[j], indexesOfSameLetters[1][l], indexesOfSameLetters[0][l], board))
                            {
                                atLeastOnePlaced = true;
                                isPlaced = true;
                                break;
                            }
                            else
                            {
                                printf("Cannot place word '%s' with any letters at the moment. If possible, I will place it later.\n", words[i].word);
                            }
                        }
                    }
                    else
                    {
                        for (int l = 0; l < numberOfSameLetters; ++l)
                        {
                            if (PlaceHorizontally(&words[i], words[j], indexesOfSameLetters[1][l], indexesOfSameLetters[0][l], board))
                            {
                                atLeastOnePlaced = true;
                                isPlaced = true;
                                break;
                            }
                            else
                            {
                                printf("Cannot place word '%s' with any letters at the moment. If possible, I will place it later.\n", words[i].word);
                            }
                        }
                    }
                    if (isPlaced)
                        break;
                }

                isPlaced = false;
            }
        }
    } while (atLeastOnePlaced);
}

void updateTheBoard(char board[][BOARD_SIDE_SIZE + 1], Word words[], int length)
{
    for (int i = 0; i < length; ++i)
    {
        if (words[i].isPlaced)
        {
            for (int j = 0; j < words[i].length; ++j)
            {
                board[words[i].location[0][j]][words[i].location[1][j]] = words[i].word[j];
            }
        }
    }
}

bool PlaceHorizontally(Word *wordToPlace, Word wordToIntersect, int indexLetterToIntersect, int indexLetterInThePlacingWord, char board[][BOARD_SIDE_SIZE + 1])
{
    int letterRow = wordToIntersect.location[0][indexLetterToIntersect];
    int letterCol = wordToIntersect.location[1][indexLetterToIntersect];

    int leftColLimit = letterCol - indexLetterInThePlacingWord;
    int rightColLimit = leftColLimit + (wordToPlace->length - 1);

    int topRowLimit = letterRow - 1;
    int bottomRowLimit = letterRow + 1;

    for (int i = leftColLimit - 1; i <= rightColLimit + 1; ++i)
    {
        for (int j = topRowLimit; j <= bottomRowLimit; ++j)
        {
            if (!isAValidIndex(j, i))
                return false;
            if (board[j][i] != '.' && i != letterCol)
                return false;
        }
    }

    for (int i = leftColLimit, j = 0; i <= rightColLimit; ++i, ++j)
    {
        wordToPlace->location[0][j] = letterRow;
        wordToPlace->location[1][j] = i;
    }
    wordToPlace->isPlaced = true;
    wordToPlace->isVertical = false;
    return true;
}
bool isAValidIndex(int row, int col)
{
    if (row > BOARD_SIDE_SIZE - 1 || row < 0 || col > BOARD_SIDE_SIZE - 1 || col < 0)
        return false;
    else
        return true;
}
bool PlaceVertically(Word *wordToPlace, Word wordToIntersect, int indexLetterToIntersect, int indexLetterInThePlacingWord, char board[][BOARD_SIDE_SIZE + 1]) // index to intersects means indesx in the word to intersect
{
    int letterRow = wordToIntersect.location[0][indexLetterToIntersect];
    int letterCol = wordToIntersect.location[1][indexLetterToIntersect];

    int leftColLimit = letterCol - 1;
    int rightColLimit = letterCol + 1;

    int topRowLimit = letterRow - indexLetterInThePlacingWord;
    int bottomRowLimit = topRowLimit + (wordToPlace->length - 1);

    for (int i = leftColLimit; i <= rightColLimit; ++i)
    {
        for (int j = topRowLimit - 1; j <= bottomRowLimit + 1; ++j)
        {
            if (!isAValidIndex(j, i))
                return false;
            if (board[j][i] != '.' && j != letterRow)
                return false;
        }
    }

    for (int i = topRowLimit, j = 0; i <= bottomRowLimit; ++i, ++j)
    {
        wordToPlace->location[0][j] = i;
        wordToPlace->location[1][j] = letterCol;
    }
    wordToPlace->isPlaced = true;
    wordToPlace->isVertical = true;
    return true;
}

int FindIdexesOfSameLetters(int indexes[][MAX_WORD_LENGTH], Word word1, Word word2)
// word1 words to place, word2 words to intersect
{
    char *tempChar;
    int tempIndex;
    int count = 0;
    int indexInWord1 = 0;
    for (char *i = word1.word; *i != '\0'; ++i)
    {
        tempChar = strchr(word2.word, *i);
        while (tempChar != NULL)
        {
            tempIndex = FindLetterIndex(tempChar, word2.word);

            indexes[0][count] = indexInWord1;
            indexes[1][count] = tempIndex;
            count++;
            // printf("1\n");
            if (*tempChar == word2.word[word2.length - 1])
                break;
            tempChar++;
            tempChar = strchr(tempChar, *i);
            // printf("2\n") ;
        }
        indexInWord1++;
    }
    // printf("3\n");
    return count;
}
int FindLetterIndex(char *chr, char word[])
{
    int index = 0;
    while (*word != *chr && *word != '\0')
    {
        index++;
        word++;
    }

    if (*word == '\0')
        return -1; // did not find this same word
    else
        return index;
}
void DisplayWords(Word words[], int length)
{
    printf("-----------------\n");
    for (int i = 0; i < length; ++i)
    {
        printf("%s\n", words[i].word);
    }
    printf("-----------------\n");
}
void SortWords(Word words[], int length)
{
    bool sorted = false;
    while (!sorted)
    {
        sorted = true;
        for (int i = 0; i < length - 1; ++i)
        {
            if (words[i].length < words[i + 1].length)
            {
                swap(&words[i], &words[i + 1]);
                sorted = false;
            }
        }
    }
}
void swap(Word *word1, Word *word2)
{
    Word tempWord = *word1;
    *word1 = *word2;
    *word2 = tempWord;
}
void Reset(char board[][BOARD_SIDE_SIZE + 1])
{
    for (int i = 0; i < BOARD_SIDE_SIZE; ++i)
        for (int j = 0; j < BOARD_SIDE_SIZE; ++j)
            board[i][j] = '.';
}
void ResetPuzzleBoard(char puzzleBoard[][BOARD_SIDE_SIZE + 1], char board[][BOARD_SIDE_SIZE + 1])
{
    for (int i = 0; i < BOARD_SIDE_SIZE; ++i)
        for (int j = 0; j < BOARD_SIDE_SIZE; ++j)
        {
            if (board[i][j] == '.')
                puzzleBoard[i][j] = '#';
            else
                puzzleBoard[i][j] = ' ';
        }
}

void DisplayToFile(char board[][BOARD_SIDE_SIZE + 1], FILE * openedFile){

    for (int i = 0; i <= BOARD_SIDE_SIZE + 1; ++i)
    {
        fprintf(openedFile,"-");
    }
    fprintf(openedFile,"\n");
    for (int i = 0; i < BOARD_SIDE_SIZE; ++i)
    {
        fprintf(openedFile,"|");
        for (int j = 0; j < BOARD_SIDE_SIZE; ++j)
        {
            fprintf(openedFile,"%c", board[i][j]);
        }
        fprintf(openedFile,"|");
        fprintf(openedFile,"\n");
    }

    for (int i = 0; i <= BOARD_SIDE_SIZE + 1; ++i)
    {
        fprintf(openedFile,"-");
    }
    fprintf(openedFile,"\n");

}


void Display(char board[][BOARD_SIDE_SIZE + 1])
{
    for (int i = 0; i <= BOARD_SIDE_SIZE + 1; ++i)
    {
        printf("-");
    }
    printf("\n");
    for (int i = 0; i < BOARD_SIDE_SIZE; ++i)
    {
        printf("|");
        for (int j = 0; j < BOARD_SIDE_SIZE; ++j)
        {
            printf("%c", board[i][j]);
        }
        printf("|");
        printf("\n");
    }

    for (int i = 0; i <= BOARD_SIDE_SIZE + 1; ++i)
    {
        printf("-");
    }
    printf("\n");
}
int ReadWordsFromCLI(Word words[])
{
    bool foundPeriod = false;
    char *temp_word = (char *)malloc((MAX_WORD_LENGTH * 5 + 1) * sizeof(char)); // acccount for the possible over the limits words
    int temp_length;
    int wordCount = 0;

    for (int i = 0; i < MAX_WORD_NUM; ++i)
    {
        scanf("%s", temp_word);

        temp_length = DynamicStrLen(temp_word);
        if (temp_word[0] == '.')
            break;
        else if (!ValidateTheWord(temp_word, temp_length))
        {
            i--;
            continue;
        }

        ConvertWordToUpper(temp_word, temp_length);
        strcpy(words[i].word, temp_word);
        words[i].length = temp_length;
        words[i].isPlaced = false;
        wordCount++;
    }
    free(temp_word);
    return wordCount;
}
int DynamicStrLen(char *str)
{
    int countLenght = 0;
    for (int i = 0; str[i] != '\0'; ++i)
        countLenght++;

    return countLenght;
}
bool ValidateTheWord(char *word, int length)
{
    if (length == 1)
    {
        printf("Ingoring the word '%s', the length is too small.\n", word);
        return false;
    }
    else if (length > MAX_WORD_LENGTH)
    {
        printf("Ingoring the word '%s', the length is too large.\n", word);
        return false;
    }
    else
    {
        for (int i = 0; i < length; ++i)
        {
            if (!isalpha(word[i]))
            {
                printf("Ingoring the word '%s', as it doesn't only contain letters.\n", word);
                return false;
            }
        }
    }
    return true;
}
int ReadWordsFromFile(char *fileName, Word words[])
{
    FILE *openedFile;
    bool foundPeriod = false;
    char *temp_word = (char *)malloc((MAX_WORD_LENGTH * 5 + 1) * sizeof(char)); // account for the possible over the limit words
    int temp_length;
    int wordCount = 0;

    openedFile = fopen(fileName, "r");
    if (openedFile == NULL)
    {
        printf("Invalid file name!\n");
        return -1;
    }

    for (int i = 0; i < MAX_WORD_NUM; ++i)
    {
        fscanf(openedFile, "%s", temp_word);
        temp_length = DynamicStrLen(temp_word);
        if (temp_word[0] == '.')
            break;
        else if (!ValidateTheWord(temp_word, temp_length))
        {
            i--;
            continue;
        }

        ConvertWordToUpper(temp_word, temp_length);
        strcpy(words[i].word, temp_word);
        words[i].length = temp_length;
        words[i].isPlaced = false;
        wordCount++;
    }
    free(temp_word);
    fclose(openedFile);
    return wordCount;
}

void ConvertWordToUpper(char *word, int length)
{
    for (int i = 0; i < length; ++i)
    {
        word[i] = toupper(word[i]);
    }
}