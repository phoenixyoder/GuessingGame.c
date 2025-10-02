#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>


//struct to hold name and score data
typedef struct
{
	char first_name[30];
	int guesses;
} Player;

Player leaders[5];
int leaderCount = 0;

//enum to create boolean 
typedef enum { F = 0, T = 1 } Bool;

//get number player guesses
int GetGuess()
{
	int guess;
	while(1){
		printf("Guess a value between 10 and 100:");
		if (scanf_s("%d", &guess) == 1 && guess >= 10 && guess <= 100) {
			while (getchar() != '\n'); // clear buffer
			return guess;
		}
		else {
			while (getchar() != '\n'); // clear buffer
			printf("Make sure your guess is between 10 and 100: ");
		}
	}
}

/*

GUESSING GAME FUNCTION:

*/
void PlayGuessingGame()
{
	// Generate a random number between 10 and 100 and find its square root
	srand((unsigned int)time(NULL)); // Seed rand with current time
	int guesses = 0;
	int numberToGuess = rand() % 91 + 10;
	double squareRoot = sqrt(numberToGuess);
	char playerName[30];

	//begin game by getting player name
	printf("Please enter your name to start:");
	scanf_s("%29s", playerName, (unsigned)_countof(playerName));
	while (getchar() != '\n'); // clear buffer

	printf("%.8f is the square root of what number?", squareRoot);

	Bool done = F;
	while (1)
	{
		int guess = GetGuess();
		guesses++;
		if (guess < numberToGuess) 
			printf("Too low, guess again: ");
		else if (guess > numberToGuess) 
			printf("Too high, guess again: ");
		else
			break;
	}
	printf("You got it, baby!\n");
	printf("You made %d guesses.\n", guesses);

	//handle leaderboard...
	if (leaderCount < 5) {
		strcpy(leaders[leaderCount].first_name, playerName);
		leaders[leaderCount].guesses = guesses;
		leaderCount++;
	}
	else {
		//replace worst if new score is better
		int worstIndex = 0;
		for (int i = 1; i < leaderCount; i++) {
			if (leaders[i].guesses > leaders[worstIndex].guesses)
				worstIndex = i;
		}
		if (guesses < leaders[worstIndex].guesses) {
			strcpy(leaders[worstIndex].first_name, playerName);
			leaders[worstIndex].guesses = guesses;
		}
	}
	//sort
	for (int i = 0; i < leaderCount - 1; i++) {
		for (int j = i + 1; j < leaderCount; j++) {
			if (leaders[j].guesses < leaders[i].guesses) {
				Player tmp = leaders[i];
				leaders[i] = leaders[j];
				leaders[j] = tmp;
			}
		}
	}
	//print
	printf("Here are the current leaders:\n");
	for (int i = 0; i < leaderCount; i++) {
		printf("%s made %d guesses\n", leaders[i].first_name, leaders[i].guesses);
	}
}

/*

MAIN FUNCTION:

*/

int main() {
	char* filename = "C:\\Users\\'Phoenix Yoder'\\Documents\\CollegeV2\\Sem3\\A5file.txt";
	FILE* fp = NULL;
	
	//load
	if (fopen_s(&fp, filename, "w") == 0 && fp != NULL) {
		for (int i = 0; i < leaderCount; i++) {
			fprintf(fp, "%s %d\n", leaders[i].first_name, leaders[i].guesses);
		}
		fclose(fp);
	}

	char choice;
	while (1) {
		printf("Welcome! Press 'q' to quit or any other key to continue:\n");
		choice = getchar();
		while (getchar() != '\n'); // clear buffer

		if (choice == 'q' || choice == 'Q') {
			printf("Bye Bye!\n");

			// Save leaderboard
			fp = fopen(filename, "w");
			if (fp) {
				for (int i = 0; i < leaderCount; i++) {
					fprintf(fp, "%s %d\n", leaders[i].first_name, leaders[i].guesses);
				}
				fclose(fp);
			}
			break;
		}

		PlayGuessingGame();
	}

	return 0;
}

//file reading starts here...
// //#include <stdio.h>
//#include <stdlib.h>
//
//struct person
//{
//	char fname[20];
//	char lname[20];
//	int id;
//};
//
//int main() {
//	FILE* fp = fopen("C:\\Users\\'Phoenix Yoder'\\Documents\\CollegeV2\\Sem3\\A5file.txt");
//	FILE* fp = NULL;
//
//	if (fp == NULL) {
//		fprintf("Error opening file\n");
//		exit(1);
//	}
//
//	struct person s1 = { "Jack", "Black", 5 };
//
//	size_t num = fwrite(&s1, sizeof(struct person), 1, fp);
//	if (num == 1)
//		printf("struct written successfully\n");
//	else
//		printf("error writing to file!\n");
//
//
//	fclose( fp );
//	return 0;
//	//should output 44
//}
// file reading ends here...
