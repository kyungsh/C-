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

// 오목 승리 판정 함수
int checkWin(int row, int col, int turn)
{
    int dr[4] = {0, 1, 1, 1};
    int dc[4] = {1, 0, 1, -1};

    int i, r, c, count;

    for (i = 0; i < 4; i++)
    {
        count = 1;

        // 정방향 탐색
        r = row + dr[i];
        c = col + dc[i];

        while (r >= 0 && r < SIZE &&
               c >= 0 && c < SIZE &&
               board[r][c] == turn)
        {
            count++;

            r += dr[i];
            c += dc[i];
        }

        // 반대 방향 탐색
        r = row - dr[i];
        c = col - dc[i];

        while (r >= 0 && r < SIZE &&
               c >= 0 && c < SIZE &&
               board[r][c] == turn)
        {
            count++;

            r -= dr[i];
            c -= dc[i];
        }

        if (count >= 5)
            return 1;
    }

    return 0;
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

        // 게임 종료
        if (row == 0 && col == 0)
            break;

        // 좌표 범위 검사
        if (row < 1 || row > SIZE ||
            col < 1 || col > SIZE)
        {
            printf("Invalid position!\n");
            continue;
        }

        row--;
        col--;

        // 중복 착수 검사
        if (board[row][col] != 0)
        {
            printf("Already occupied!\n");
            continue;
        }

        // 오목돌 놓기
        board[row][col] = turn;

        // 승리 판정
        if (checkWin(row, col, turn))
        {
            printBoard();

            if (turn == 1)
                printf("Black(X) Wins!\n");
            else
                printf("White(O) Wins!\n");

            break;
        }

        // 차례 변경
        if (turn == 1)
            turn = 2;
        else
            turn = 1;
    }

    printf("Game Over!\n");

    return 0;
}