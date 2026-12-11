#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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
// HARD 난이도 연속된 돌 분석
int patternScore(int row, int col, int player)
{
    int dr[4] = {0, 1, 1, 1};
    int dc[4] = {1, 0, 1, -1};

    int i, r, c;
    int count, open;
    int score = 0;

    for (i = 0; i < 4; i++)
    {
        count = 1;
        open = 0;

        r = row + dr[i];
        c = col + dc[i];

        while (r >= 0 && r < SIZE &&
               c >= 0 && c < SIZE &&
               board[r][c] == player)
        {
            count++;
            r += dr[i];
            c += dc[i];
        }

        if (r >= 0 && r < SIZE &&
            c >= 0 && c < SIZE &&
            board[r][c] == 0)
            open++;

        r = row - dr[i];
        c = col - dc[i];

        while (r >= 0 && r < SIZE &&
               c >= 0 && c < SIZE &&
               board[r][c] == player)
        {
            count++;
            r -= dr[i];
            c -= dc[i];
        }

        if (r >= 0 && r < SIZE &&
            c >= 0 && c < SIZE &&
            board[r][c] == 0)
            open++;

        if (count >= 5)
            score += 100000;
        else if (count == 4 && open == 2)
            score += 10000;
        else if (count == 4 && open == 1)
            score += 1000;
        else if (count == 3 && open == 2)
            score += 500;
        else if (count == 3 && open == 1)
            score += 100;
        else if (count == 2 && open == 2)
            score += 50;
        else if (count == 2 && open == 1)
            score += 10;
    }

    return score;
}
// 컴퓨터 AI 착수
// 난이도별 컴퓨터 착수
void computerMove(int *row, int *col, int difficulty)
{
    int i, j;
    int score;
    int bestScore = -1;
    int empty = 0;

    *row = -1;
    *col = -1;

    // EASY: 무작위 위치 선택
    if (difficulty == 1)
    {
        for (i = 0; i < SIZE; i++)
        {
            for (j = 0; j < SIZE; j++)
            {
                if (board[i][j] == 0)
                {
                    empty++;

                    if (rand() % empty == 0)
                    {
                        *row = i;
                        *col = j;
                    }
                }
            }
        }

        return;
    }

    // 컴퓨터가 즉시 승리할 위치 탐색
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

    // 상대방의 승리 방어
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

    // 난이도별 점수 계산
    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            if (board[i][j] == 0)
            {
                // NORMAL
                score = evaluateMove(i, j);

                // HARD
                if (difficulty == 3)
                {
                    score += patternScore(i, j, 2);
                    score += patternScore(i, j, 1) * 2;
                }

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
// 게임 결과 저장 함수
void saveResult(int mode, int difficulty, int winner)
{
    FILE *fp;

    fp = fopen("results.txt", "a");

    if (fp == NULL)
    {
        printf("Failed to save result!\n");
        return;
    }

    if (mode == 1)
        fprintf(fp, "Player vs Player | ");
    else
    {
        fprintf(fp, "Player vs Computer | ");

        if (difficulty == 1)
            fprintf(fp, "EASY | ");
        else if (difficulty == 2)
            fprintf(fp, "NORMAL | ");
        else
            fprintf(fp, "HARD | ");
    }

    if (winner == 0)
        fprintf(fp, "Draw\n");
    else if (winner == 1)
        fprintf(fp, "Black(X) Wins\n");
    else if (mode == 2)
        fprintf(fp, "Computer(O) Wins\n");
    else
        fprintf(fp, "White(O) Wins\n");

    fclose(fp);

    printf("Game result saved!\n");
}

// 게임 전적 조회 함수
void showResults(void)
{
    FILE *fp;
    char line[200];

    fp = fopen("results.txt", "r");

    printf("\n===== GAME HISTORY =====\n");

    if (fp == NULL)
    {
        printf("No game history available.\n");
        return;
    }

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        printf("%s", line);
    }

    fclose(fp);

    printf("========================\n");
}
int main(void)
{
  int row, col;
int turn = 1;
int mode;
int ch;
int difficulty = 2;
// 착수 기록 저장 배열
int historyRow[SIZE * SIZE];
int historyCol[SIZE * SIZE];
int moveCount = 0;
int undoCount;

srand((unsigned int)time(NULL));

    printf("========================\n");
    printf("     AI GOMOKU GAME\n");
    printf("========================\n");
    printf("1. Player vs Player\n");
    printf("2. Player vs Computer\n");
    printf("3. Exit\n");
    printf("4. Game History\n");
    printf("========================\n");
    printf("Select Mode : ");

    if (scanf("%d", &mode) != 1)
    {
        printf("Invalid input!\n");
        return 0;
    }

    if (mode == 3)
        return 0;
if (mode == 4)
{
    showResults();
    return 0;
}
    if (mode != 1 && mode != 2)
    {
        printf("Invalid mode!\n");
        return 0;
    }

    // AI 난이도 선택
if (mode == 2)
{
    printf("\n========================\n");
    printf("Select AI Difficulty\n");
    printf("1. EASY\n");
    printf("2. NORMAL\n");
    printf("3. HARD\n");
    printf("========================\n");
    printf("Difficulty : ");

    if (scanf("%d", &difficulty) != 1 ||
        difficulty < 1 || difficulty > 3)
    {
        printf("Invalid difficulty!\n");
        return 0;
    }
}
printf("\n===== GAME CONTROLS =====\n");
printf("1~15 : Place a stone\n");
printf("-1 -1 : Undo\n");
printf("0 0 : Exit\n");
printf("=========================\n");
    while (1)
    {
        printBoard();

        // 컴퓨터 차례
        if (mode == 2 && turn == 2)
        {
            computerMove(&row, &col, difficulty);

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
            // 무르기 기능
if (row == -1 && col == -1)
{
    if (mode == 2)
        undoCount = 2;
    else
        undoCount = 1;

    if (moveCount < undoCount)
    {
        printf("Cannot undo!\n");
        continue;
    }

    while (undoCount > 0)
    {
        moveCount--;

        board[historyRow[moveCount]]
             [historyCol[moveCount]] = 0;

        undoCount--;
    }

    // 2인 대전에서는 이전 플레이어 차례로 변경
    if (mode == 1)
        turn = 3 - turn;

    printf("Undo successful!\n");

    continue;
}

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
// 착수한 좌표를 기록
historyRow[moveCount] = row;
historyCol[moveCount] = col;

moveCount++;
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

    saveResult(mode, difficulty, turn);

    break;
}

        // 무승부 판정
       // 무승부 판정
if (isFull())
{
    printBoard();

    printf("Draw!\n");

    saveResult(mode, difficulty, 0);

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