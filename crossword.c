
#define _GNU_SOURCE 
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "crossfunc.h"
#include <stdbool.h>
int main(int argc,char **argv){
    char board[BOARD_SIDE_SIZE][BOARD_SIDE_SIZE+1];
    char boardPuzzle[BOARD_SIDE_SIZE][BOARD_SIDE_SIZE+1];
    Word words[MAX_WORD_NUM];
    char shuffledWords[MAX_WORD_NUM][MAX_WORD_LENGTH+1]; 
    int wordCount;
    FILE* outputFile = NULL;
    Reset(board);
    ResetPuzzleBoard(boardPuzzle, board);

    switch (argc)
    {
    case 1: 
        wordCount = ReadWordsFromCLI(words);
        if(wordCount ==0){
            printf("Error, please enter valid words!\n");
            return -1;
        }
        break;
    case 2:
        wordCount = ReadWordsFromFile(argv[1],words); 
        if(wordCount<=0){
            printf("Error while reading the file. Either file name is invalid or the file doesn't cotain valid words.\n");
            return -1;
        }
        break;
    case 3:
        outputFile = fopen(argv[2],"w+");
        if (outputFile == NULL) {
            printf("Unable to create a file for the output.\n");
            return -1;
        }
        wordCount = ReadWordsFromFile(argv[1],words); 
        if(wordCount<=0){
            printf("Error while reading the file.\n");
            return -1;
        }
        break;
    default:
        printf("Error regarding number of arguments in the terminal."); 
        return -1;
        break;
    }

        SortWords(words, wordCount); 
        // DisplayWords(words,wordCount);

        PlaceWords(words,wordCount,board);
        ResetPuzzleBoard(boardPuzzle,board);
        //Display
        if(outputFile != NULL){

        fprintf(outputFile,"Solution: \n\n");
        
        DisplayToFile(board,outputFile);

        fprintf(outputFile,"Crossword Puzzle:\n\n");
        DisplayToFile(boardPuzzle,outputFile);

        fprintf(outputFile,"Clues: \n\n");
        ShuffleWordsAndDisplayToFile(words,wordCount,outputFile); 
        fclose(outputFile);
        outputFile = NULL;
        }
        else {
        printf("Solution: \n\n");
        
        Display(board);

        printf("Crossword Puzzle:\n\n");
        Display(boardPuzzle);

        printf("Clues: \n\n");
        ShuffleWordsAndDisplay(words,wordCount); }

    return 0;
}