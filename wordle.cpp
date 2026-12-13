#include <stdio.h>
#include<string.h>
#include <stdlib.h>
#include <time.h>
#include<stdbool.h>
#include <ctype.h>


#define MAX_WORD_LENGTH 100

void welcometext();

void toLowercase(char* str);
void toUppercase(char* str1);
void word_generator(char *word);
bool word_exists(const char *guess);
void correct_or_not(char *guess,char *correct_word);


int main(){
	char ch,ch1;

	welcometext();
	scanf("%c",&ch);
	while(1)
			{
				system("CLS");	
				FILE *fp;
				char word[MAX_WORD_LENGTH],correct_word[MAX_WORD_LENGTH];
			
				word_generator(word);
				strcpy(correct_word,word);
				int i;
				char guess[6];
				printf("Enter a five letter word \n");
				i=0;
				while(i<6)
				{	
					printf("%d.",i+1);
					scanf("%s",guess);
					toLowercase(guess);
					
					if(strlen(guess)!= 5)
					{
						printf("The length of word should be 5\n");
						continue;
					}
					
					
					if(word_exists(guess))
			        {
			        	if(strcmp(correct_word,guess)==0)
						{
							
							printf("Yay! You guessed the word correctly\n");
							return 0;
				    	}
				    	else 
			        	correct_or_not(guess,correct_word);
					}   
			        else
			        {
			              
						printf("The word is not in dictionary\n");
						continue;
			        }
			        
					i++;		
				}
			 
			printf("\n\nSadly! You couldn't guess the word correctly\nThe word was %s \nTry again next time\n",correct_word);
			break;
			}
		
	
		

	
	return 0;	
	
}

void welcometext(){
	 printf("\n\n");
	printf("W       W  EEEEEEE  L         CCCCCCC   OOOOOOO   M       M  EEEEEEE\n");
    printf("W       W  E        L        C         O       O  MM     MM  E      \n");
    printf("W   W   W  EEEEE    L        C         O       O  M M   M M  EEEEE  \n");
    printf(" W W W W   E        L        C         O       O  M  M M  M  E      \n");
    printf("  W   W    EEEEEEE  LLLLLLL   CCCCCCC   OOOOOOO   M   M   M  EEEEEEE\n\n");
    
    printf("The rules are:\n\n");
	printf("You have to guess the Wordle in six goes or less\n");
	printf("Every word you enter must be in the word list. \n");
	printf("There are more than 10,000 words in this list, but only 2,315(at the time of writing) are answers to a specific puzzle \n");
	printf("A correct letter is repeated thrice\n");
	printf("A correct letter in the wrong place is repeated twice \n");
	printf("An incorrect letter is repeated once\n");
	printf("Letters can be used more than once \n");
	printf("Answers are never plurals \n\n");
    printf("Press any key to start the game\n");
    
    
}

void toLowercase(char* str) {
    while (*str) {
        *str = tolower((unsigned char) *str);
        str++;
    }
}


void word_generator(char *word){
	FILE *fp;

	fp=fopen("solution.txt","r");
	if (fp == NULL) 
	{
    	printf("Error opening file while generating random word\n");
        exit;
    }
    
	int random_num;
	
	
	srand(time(NULL)); 
	random_num= rand() % 2315; //range of 2315

	 
	fseek(fp, 0, SEEK_SET); //setting cursor to zero
 
    int currentLine = 0; // Read the file line by line to find the random word
    while (fgets(word, sizeof(word), fp) != NULL) 
	{
        if (currentLine == random_num) 
		{
            word[strcspn(word, "\n")] = 0; // Remove the newline character from the end of the word
            
            //printf("Random word: %s\n", word);
           
            break;
        }
        currentLine++;
    }
    fclose(fp);
	
}


bool word_exists(const char *guess){
	FILE *fptr;
	char word[MAX_WORD_LENGTH];
	fptr=fopen("all.txt" ,"r");
	
	if (fptr == NULL) 
	{
        printf("Error opening dictionary file\n");
        return false;
    }
    
     while (fgets(word, sizeof(word), fptr) != NULL) {
        word[strcspn(word, "\n")] = 0; // Remove the newline character from the end of the word
        if (strcmp(word, guess) == 0) {
            fclose(fptr);
            return true;
        }
    }

    fclose(fptr);
    
    return false;
	
}	

void correct_or_not(char *guess,char *correct_word)
{
	int i,j,match_found;
	for(i=0;i<5;i++)
	{
		if(guess[i]==correct_word[i])
		{
			guess[i]=toupper(guess[i]);
			printf("%c\t",guess[i]);
		}
		else
		{
			match_found = 0;
			for(j=0;j<5;j++)
			{
					if(guess[i]==correct_word[j] && guess[j]!=correct_word[j])
					{
						printf("%c%c\t",guess[i],guess[i]);
						match_found = 1;
						break;
					}		
			}
			if (!match_found)
			{
                printf("_\t");
			}
		}	
	}	
	printf("\n");
}
	

