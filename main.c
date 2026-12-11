#include <stdio.h>

#define SIZE 15

int board[SIZE][SIZE] = {0};

// 오목판 출력 함수
void printBoard(void)
{
    int i, j;

    printf("   ");

    for (i = 0; i < SIZE; i++)
        printf("%3d", i + 1);

    printf("\n");

    for (i = 0; i < SIZE; i++)
    {
        printf("%3d", i + 1);

        for (j = 0; j < SIZE; j++)
        {
            if (board[i][j] == 0)
                printf("  .");
            else if (board[i][j] == 1)
                printf("  X");
            else
                printf("  O");
        }

        printf("\n");
    }
}

int main(void)
{
    printf("===== GOMOKU GAME =====\n");

    printBoard();

    return 0;
}