#include<stdio.h>
#include<string.h>
#include<ctype.h>

int main(){
    int letters[256] = {0};
    int ctr = 0;
    char *consonants = "bcdfghjklmnpqrstvwxyz";
    char word[100];

    fgets(word,100,stdin);

    word[strcspn(word, "\n")] = 0;

    for(int i;  i < strlen(word); i++){
        word[i] = tolower(word[i]);

        if(strchr(consonants, word[i]) != NULL){
            ctr++;
            letters[word[i]]++;
        }
    }

    printf("ctr: %d\n", ctr);


    printf("Frequencies: \n");

    for(int i = 0; i < 256; i++){
        if(letters[i] != 0)printf("%c = %d\n", i, letters[i]);
    }

    printf("\n");

    return 0;
}