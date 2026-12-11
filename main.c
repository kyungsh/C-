#include <stdio.h>
#include <stdlib.h>

#define SIZE 15

int board[SIZE][SIZE] = {0};

// 오목판 출력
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

// 오목 승리 판정
int checkWin(int row, int col, int turn)
{
    int dr[4] = {0, 1, 1, 1};
    int dc[4] = {1, 0, 1, -1};

    int i, r, c, count;

    for (i = 0; i < 4; i++)
    {
        count = 1;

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

// 무승부 판정
int isFull(void)
{
    int i, j;

    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            if (board[i][j] == 0)
                return 0;
        }
    }

    return 1;
}

// AI 착수 위치 점수 계산
int evaluateMove(int row, int col)
{
    int i, j;
    int r, c;
    int score;

    // 중앙에 가까운 위치 선호
    score = 30 - abs(row - 7) - abs(col - 7);

    // 주변 오목돌 탐색
    for (i = -1; i <= 1; i++)
    {
        for (j = -1; j <= 1; j++)
        {
            if (i == 0 && j == 0)
                continue;

            r = row + i;
            c = col + j;

            if (r >= 0 && r < SIZE &&
                c >= 0 && c < SIZE)
            {
                if (board[r][c] == 2)
                    score += 15;
                else if (board[r][c] == 1)
                    score += 10;
            }
        }
    }

    return score;
}

// 컴퓨터 AI 착수
void computerMove(int *row, int *col)
{
    int i, j;
    int score;
    int bestScore = -1;

    *row = -1;
    *col = -1;

    // 1. 컴퓨터가 승리할 수 있는 위치 탐색
    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            if (board[i][j] == 0)
            {
                board[i][j] = 2;

                if (checkWin(i, j, 2))
                {
                    board[i][j] = 0;
                    *row = i;
                    *col = j;
                    return;
                }

                board[i][j] = 0;
            }
        }
    }

    // 2. 상대방의 승리 위치 방어
    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            if (board[i][j] == 0)
            {
                board[i][j] = 1;

                if (checkWin(i, j, 1))
                {
                    board[i][j] = 0;
                    *row = i;
                    *col = j;
                    return;
                }

                board[i][j] = 0;
            }
        }
    }

    // 3. 가장 높은 점수의 위치 선택
    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            if (board[i][j] == 0)
            {
                score = evaluateMove(i, j);

                if (score > bestScore)
                {
                    bestScore = score;
                    *row = i;
                    *col = j;
                }
            }
        }
    }
}

int main(void)
{
    int row, col;
    int turn = 1;
    int mode;
    int ch;

    printf("========================\n");
    printf("     AI GOMOKU GAME\n");
    printf("========================\n");
    printf("1. Player vs Player\n");
    printf("2. Player vs Computer\n");
    printf("3. Exit\n");
    printf("========================\n");
    printf("Select Mode : ");

    if (scanf("%d", &mode) != 1)
    {
        printf("Invalid input!\n");
        return 0;
    }

    if (mode == 3)
        return 0;

    if (mode != 1 && mode != 2)
    {
        printf("Invalid mode!\n");
        return 0;
    }

    while (1)
    {
        printBoard();

        // 컴퓨터 차례
        if (mode == 2 && turn == 2)
        {
            computerMove(&row, &col);

            if (row == -1 || col == -1)
            {
                printf("Draw!\n");
                break;
            }

            printf("Computer(O) : %d %d\n",
                   row + 1, col + 1);
        }

        // 사용자 차례
        else
        {
            if (turn == 1)
                printf("Black(X) : ");
            else
                printf("White(O) : ");

            if (scanf("%d %d", &row, &col) != 2)
            {
                if (feof(stdin))
                    break;

                while ((ch = getchar()) != '\n'
                       && ch != EOF)
                    ;

                printf("Enter two numbers.\n");
                continue;
            }

            if (row == 0 && col == 0)
                break;

            if (row < 1 || row > SIZE ||
                col < 1 || col > SIZE)
            {
                printf("Invalid position!\n");
                continue;
            }

            row--;
            col--;

            if (board[row][col] != 0)
            {
                printf("Already occupied!\n");
                continue;
            }
        }

        // 오목돌 놓기
        board[row][col] = turn;

        // 승리 판정
        if (checkWin(row, col, turn))
        {
            printBoard();

            if (turn == 1)
                printf("Black(X) Wins!\n");
            else if (mode == 2)
                printf("Computer(O) Wins!\n");
            else
                printf("White(O) Wins!\n");

            break;
        }

        // 무승부 판정
        if (isFull())
        {
            printBoard();
            printf("Draw!\n");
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