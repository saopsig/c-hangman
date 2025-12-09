/*
  My first "real" C program.
  By saopsig w/ anger.

  TODO:
   - Rewrite the word length counting mechanism so that genWord returns a struct with the length and the word in one

 */
#include <stdio.h>
#include <stdlib.h>
#include <sys/random.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDLIST_NAME_SIZE 100
#define MAX_WORD_SIZE 20

unsigned int wordListSize; // Detected size of the wordlist
char *word; // The name of the game
bool *known; // Array tracking known characters
unsigned int stage =
    0; // stage, controlls which parts are still here and if the game ends
char usedChars[26];

void countWL(char wordList[MAX_WORDLIST_NAME_SIZE]) {
  /*
    Adapted from https://www.geeksforgeeks.org/c/c-program-count-number-lines-file/
  */
  
  FILE *fp;
  unsigned int lines; // Number of lines in word list
  char c; // Store a character from the file

  lines = 0; // Initialize lines value
  
  // Open the file
  fp = fopen(wordList, "r");

  // Check if the file exists
  if (fp == NULL) {
    printf("Error: Wordlist File Cannot Be Opened");
    return;
  }

  // Extract characters from file and store in char c
  for (c = getc(fp); c != EOF; c=getc(fp)){
    if (c == '\n') { // Increment lines if newline
      lines = lines + 1;
    }
  }
  fclose(fp);
  wordListSize = lines;

}

char *genWord(int wordSeed, char wordList[MAX_WORDLIST_NAME_SIZE]) { //ONLY CALL THIS ONCE!!!!!

  FILE *fp; // file pointer
  char c;   // grab a character from the file
  int wordCountDown = wordSeed - 1;
  char gotWord[MAX_WORD_SIZE];

  char *returnarray = malloc(MAX_WORD_SIZE);

  // Check if malloc succedded
  if (returnarray == NULL) return NULL;
  
  // Open the file
  fp = fopen(wordList, "r");

  // Check if the file exists
  if (fp == NULL) {
    return NULL;
  }

  while (c != EOF && wordCountDown > 0) { // Progress to the selected word
    c = getc(fp);
    if (c == '\n') {
      wordCountDown --;
    }
  }
  int i=0;
  for (c = getc(fp); c != '\n'; c = getc(fp)) { // Read the word
    gotWord[i] = c;
    i++;
  }

  strcpy(returnarray, gotWord);
  fclose(fp);
  return returnarray;
}

void drawMan(){
  // stage 0: all body parts present
  // stage 1: no left leg
  // stage 2: no both leg
  // stage 3: no left arm
  // stage 4: no both arm
  // stage 5: death
  printf("\n");
  printf("  o\n  |\n");
  if (stage == 5)
    printf("+---+\n|x_x|\n+---+\n");    
  if (stage <= 4)
    printf("+---+\n|-_-|\n+---+\n");  
  if (stage == 4)
    printf("  | \n  | \n  | \n");
  if (stage == 3)
    printf("  | \n  |\\\n  | \n");
  if (stage <= 2)
    printf("  | \n /|\\\n  | \n");
  if (stage <= 1)
    printf(" /");
  if (stage <= 0)
    printf(" \\");
  printf("\n");
}

int checkChar(char toBeChecked) {
  // Hopefully catch some errors :P
  if (!(toBeChecked >= 'a' && toBeChecked <= 'z'))
    return -1; // Return error code, invalid input character
    
  if (strlen(&toBeChecked) > 1)
    return -2; // Return error code, input too long

  for (int i = 0; i <= 25; i++)
    if (toBeChecked == usedChars[i])
      return -3; // Return error, you've already used this man

  for (int i = 0; i <= (sizeof(word) - 1); i++)
    if (toBeChecked == word[i]) {
      known[i] = toBeChecked;
      return 1; // Return success(fully)
    }  
  usedChars[(strlen(usedChars))] = toBeChecked;
  return 0; // Return failure, not the right character
}

int main() {
  unsigned int randSeed, gameSeed;
  bool debug = true;

  // Count the Word List
  char wordList[MAX_WORDLIST_NAME_SIZE] = "small_1_words.txt";
  countWL(wordList);
  
  // Generate a game seed
  getrandom(&randSeed, sizeof(randSeed), GRND_NONBLOCK);
  gameSeed = (randSeed % wordListSize) + 1;

  // Some garbage code that generates the seed and passes it into a global
  // variable
  // Actual unreadable garbage
  char *gotword = genWord(gameSeed, wordList); // Generate a random word
  if (gotword == NULL)
    exit(1); // Check for null pointer
  //printf("Word: %s\n", gotword);
  //printf("Word Length: %lu\n", strlen(gotword));
  word = malloc(MAX_WORD_SIZE); //allocate some memory for `word`
  strcpy(word, gotword);
  free(gotword); // Free gotword

  // Debug printing lmao
  if (debug == true) {
    printf("Word list size: %u\n", wordListSize);
    printf("The game seed is: %u\n", gameSeed);
    printf("Word: %s\n", word);
    printf("Word Length: %lu\n", strlen(word));
  }  

  known = malloc(MAX_WORD_SIZE); // Allocate some memory for the array tracking known
  for (int i = 0; i <= MAX_WORD_SIZE; i++) {
    known[i] = NULL;
  }

  stage = 0;
  char readChar;
  while (stage < 5) {
    if (debug == true)
      printf("Stage %i\n", stage);

    drawMan();
    scanf("%c", &readChar);
    
  }
  printf("You died lmao");

  exit(0);
}
