#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>


void calculateResults(char *original, char *typed, float *timeTaken, float *wpm, float *acc, int *errors){
    int realLength = strlen(original);
            int typedLength = strlen(typed);

            int correct = 0;
            *errors = 0;

            for(int i = 0; i< realLength && i< typedLength;i++){
                if(original[i]==typed[i]){
                    correct++;
                }
                else{
                    (*errors)++;
                }
            }
            (*errors) += ((realLength >= typedLength)?(realLength-typedLength):(typedLength-realLength));

            *wpm = ((float)typedLength / 5) / (*timeTaken/60);
            *acc = ((float)correct/realLength) * 100;
}


int main(){
    printf("=====TYPING SPEED&ACCURACY TEST=====\n");
    
    FILE *fPtr;
    fPtr = fopen("sentences.txt", "r");

    int sentenceCount = 0;
    char temp;

    while((temp = fgetc(fPtr))!=EOF){
        if(temp == '\n')
        sentenceCount +=1;
    }
    fclose(fPtr);

    char sentences[sentenceCount][200];
    fPtr = fopen("sentences.txt", "r");
    if(fPtr == NULL){
        printf("sentences.txt NOT FOUND\n");
        return 0;
    }

    for(int i = 0; i< sentenceCount; i++){
        char ch;
        int j = 0;
        while((ch = fgetc(fPtr))!='\n' && ch !=EOF){
            sentences[i][j] = ch;
            j++;
        }
        sentences[i][j] = '\0';
    }
    fclose(fPtr);


    struct user{
        char name[50];
        float avgWpm;
        float bestWpm;
        int totalTests;
        float avgAcc;
    };

    struct user user;
    
    printf("Enter your name: ");
    fgets(user.name, sizeof(user.name),stdin);
    user.name[(strlen(user.name)-1)] = '\0';

    char filename[50];
    sprintf(filename, "%s.txt", user.name);
    fPtr = fopen(filename, "r");

    if(fPtr == NULL){
        user.avgWpm = 0;
        user.bestWpm = 0;
        user.totalTests = 0;
        user.avgAcc = 0;
        printf("Welcome %s!!!!!", user.name);
    }
    else{
        fscanf(fPtr, "%f %f %d %f", &user.avgWpm, &user.bestWpm, &user.totalTests, &user.avgAcc);
        printf("Welcome back %s\n", user.name);
        printf("Your Career Stats:\n");
        printf("Total Tests: %d\n", user.totalTests);
        printf("Average WPM: %.2f\n", user.avgWpm);
        printf("Best WPM: %.2f\n", user.bestWpm);
        printf("Average Accuracy: %.2f\n", user.avgAcc);
    }

    fclose(fPtr);
    

    struct testResult{
        float wpm;
        float acc;
        float totalTime;
        int errors;
        int rounds;
    };

    srand(time(NULL));
    int play = 1;
    while(play == 1){
        printf("\n\n");
        int t;
        printf("Press 1 to Enter\nPress 2 to Exit\n");
        scanf("%d",&t);

    if(t == 2){
        return 0;
    }

    else if(t == 1){
        printf("\nEnter the number of Rounds(1-10): ");
        int rounds;
        scanf("%d", &rounds);
        char waste[2];
        fgets(waste, sizeof(waste),stdin);

        if(rounds < 1 || rounds > 10){
            printf("Invalid");
            continue;
        }

        float totalGameTime = 0;
        float totalGameAcc = 0;
        float totalGameWpm = 0;
        int totalGameErrors = 0;

        for(int i = 1; i <= rounds; i++){
            int random = (rand() % sentenceCount); //0 to sentences - 1

            printf("\n=====ROUND %d=====\nType:\n", i);
            printf("%s\n",sentences[random]);

            clock_t start, end;
            start = clock();

            char input[200];
            fgets(input, sizeof(input),stdin);
            input[strlen(input)-1] = '\0';
            end = clock();
            
            float roundTimeTaken = (float)(end-start)/ CLOCKS_PER_SEC;
            
            int roundErrors;
            float roundWpm, roundAcc;
            
            calculateResults(sentences[random], input, &roundTimeTaken, &roundWpm, &roundAcc, &roundErrors);
            
            totalGameTime += roundTimeTaken;
            totalGameWpm += roundWpm;
            totalGameAcc +=roundAcc;
            totalGameErrors += roundErrors;
            
        }
        printf("\n\n==========RESULTS==========\n");
        printf("Rounds: %d\n", rounds);
        printf("Time: %.2f seconds\n", totalGameTime);
        printf("WPM: %.2f\n",totalGameWpm);
        printf("Accuracy: %.2f%%\n",totalGameAcc/rounds);
        printf("Errors: %d\n",totalGameErrors);



    user.totalTests++;

    user.avgWpm = (user.avgWpm*(user.totalTests-1) + (totalGameWpm/rounds)) / user.totalTests;
    user.avgAcc = (user.avgAcc*(user.totalTests-1) + (totalGameAcc/rounds)) / user.totalTests;

    if((totalGameWpm/rounds) > user.bestWpm){
        user.bestWpm = totalGameWpm/rounds;
    }

        fPtr = fopen(filename, "w");
        fprintf(fPtr, "%f %f %d %f",user.avgWpm, user.bestWpm, user.totalTests, user.avgAcc);
        fclose(fPtr);

        break;

    }

    else{
        printf("\nInvalid choice\n");
        continue;
    }
    }


    return 0;

}