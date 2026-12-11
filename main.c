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
    int row, col;
    int turn = 1;
    int ch;

    printf("===== GOMOKU GAME =====\n");

    while (1)
    {
        printBoard();

        if (turn == 1)
            printf("Black(X) : ");
        else
            printf("White(O) : ");

        if (scanf("%d %d", &row, &col) != 2)
        {
            if (feof(stdin))
                break;

            while ((ch = getchar()) != '\n' && ch != EOF)
                ;

            printf("Enter two numbers.\n");
            continue;
        }

        // 0 0 입력 시 게임 종료
        if (row == 0 && col == 0)
            break;

        // 좌표 범위 검사
        if (row < 1 || row > SIZE ||
            col < 1 || col > SIZE)
        {
            printf("Invalid position!\n");
            continue;
        }

        // 배열 인덱스로 변환
        row--;
        col--;

        // 이미 돌이 놓여 있는지 검사
        if (board[row][col] != 0)
        {
            printf("Already occupied!\n");
            continue;
        }

        // 오목돌 놓기
        board[row][col] = turn;

        // 흑돌과 백돌 순서 변경
        if (turn == 1)
            turn = 2;
        else
            turn = 1;
    }

    printf("Game Over!\n");

    return 0;
}