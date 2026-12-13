
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define LEVELS 5
#define MAX_LENGTH 30
#define LIVES 3

char pattern[MAX_LENGTH];
int score = 0;
int lives = LIVES;
int highScore = 0;
int difficulty = 1;

void clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void delaySeconds(int seconds)
{
    time_t start = time(NULL);

    while (time(NULL) - start < seconds);
}

void loadHighScore()
{
    FILE *fp = fopen("highscore.txt", "r");

    if (fp != NULL)
    {
        fscanf(fp, "%d", &highScore);
        fclose(fp);
    }
}

void saveHighScore()
{
    if (score > highScore)
    {
        highScore = score;

        FILE *fp = fopen("highscore.txt", "w");

        if (fp != NULL)
        {
            fprintf(fp, "%d", highScore);
            fclose(fp);
        }

        printf("\nNew High Score!\n");
    }
}

void selectDifficulty()
{
    int choice;

    clearScreen();

    printf("===== SELECT DIFFICULTY =====\n");
    printf("1. Easy\n");
    printf("2. Medium\n");
    printf("3. Hard\n");
    printf("Enter choice: ");

    if (scanf("%d", &choice) != 1)
    {
        while (getchar() != '\n');
        difficulty = 1;
        return;
    }

    while (getchar() != '\n');

    if (choice >= 1 && choice <= 3)
        difficulty = choice;
    else
        difficulty = 1;
}

void generatePattern(int level)
{
    char mix[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

    int length = 3 + level + (difficulty - 1) * 2;

    int i;

    for (i = 0; i < length; i++)
    {
        pattern[i] = mix[rand() % 36];
    }

    pattern[length] = '\0';
}

void displayPattern(int level)
{
    int seconds;

    if (difficulty == 1)
        seconds = 5;
    else if (difficulty == 2)
        seconds = 4;
    else
        seconds = 3;

    clearScreen();

    printf("===== LEVEL %d =====\n\n", level);
    printf("Memorize this pattern:\n\n");
    printf("       %s\n\n", pattern);

    for (int i = seconds; i > 0; i--)
    {
        printf("Disappearing in %d seconds...\n", i);
        delaySeconds(1);
    }

    clearScreen();
    printf("Pattern disappeared!\n");
}

void getUserInput(char input[])
{
    printf("\nEnter the pattern: ");

    fgets(input, MAX_LENGTH, stdin);

    input[strcspn(input, "\n")] = '\0';

    for (int i = 0; input[i] != '\0'; i++)
    {
        input[i] = toupper((unsigned char)input[i]);
    }
}

int checkPattern(char input[])
{
    return strcmp(pattern, input) == 0;
}

void startGame()
{
    char userInput[MAX_LENGTH];

    score = 0;
    lives = LIVES;

    clearScreen();

    printf("===== MEMORY PATTERN GAME =====\n");
    printf("Remember the pattern before it disappears!\n");

    for (int level = 1; level <= LEVELS; level++)
    {
        generatePattern(level);
        displayPattern(level);

        printf("\nLevel: %d / %d\n", level, LEVELS);
        printf("Current Score: %d\n", score);
        printf("Lives Remaining: %d\n", lives);

        getUserInput(userInput);

        if (checkPattern(userInput))
        {
            int points = level * 10 * difficulty;
            score += points;

            printf("\nCorrect! Well Done!\n");
            printf("You earned %d points!\n", points);
        }
        else
        {
            lives--;

            printf("\nWrong Pattern!\n");
            printf("Correct Pattern: %s\n", pattern);
            printf("Lives Remaining: %d\n", lives);

            if (lives == 0)
            {
                printf("\nGAME OVER!\n");
                break;
            }
        }

        printf("\nPress Enter to continue...");
        getchar();
    }

    clearScreen();

    printf("===== GAME RESULT =====\n");
    printf("\nFinal Score: %d\n", score);

    saveHighScore();

    printf("High Score: %d\n", highScore);
    printf("\nPress Enter to return to menu...");
    getchar();
}

void instructions()
{
    clearScreen();

    printf("===== GAME INSTRUCTIONS =====\n\n");
    printf("1. Select your difficulty level.\n");
    printf("2. A random pattern will appear.\n");
    printf("3. Memorize the pattern before it disappears.\n");
    printf("4. Enter the exact pattern.\n");
    printf("5. Correct answers earn points.\n");
    printf("6. You have three lives.\n");
    printf("7. Complete five levels to finish the game.\n");
    printf("8. Your highest score is saved automatically.\n");

    printf("\nPress Enter to return...");
    getchar();
}

int main()
{
    int choice;

    srand((unsigned int)time(NULL));
    loadHighScore();

    while (1)
    {
        clearScreen();

        printf("================================\n");
        printf("      MEMORY PATTERN GAME\n");
        printf("================================\n");

        printf("\n1. Start Game");
        printf("\n2. Select Difficulty");
        printf("\n3. View High Score");
        printf("\n4. Instructions");
        printf("\n5. Exit");

        printf("\n\nEnter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            while (getchar() != '\n');
            printf("\nInvalid input!");
            delaySeconds(1);
            continue;
        }

        while (getchar() != '\n');

        switch (choice)
        {
            case 1:
                startGame();
                break;

            case 2:
                selectDifficulty();
                break;

            case 3:
                clearScreen();
                printf("===== HIGH SCORE =====\n");
                printf("\nBest Score: %d\n", highScore);
                printf("\nPress Enter to return...");
                getchar();
                break;

            case 4:
                instructions();
                break;

            case 5:
                printf("\nThank you for playing!\n");
                return 0;

            default:
                printf("\nInvalid choice!");
                delaySeconds(1);
        }
    }

    return 0;
}
