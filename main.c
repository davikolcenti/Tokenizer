#include <stdio.h>
#include <stdlib.h>
#define SIZE_STRING 128

typedef char* String;

String CreateString(){
    String new_str = malloc(SIZE_STRING);
    if(!new_str) return NULL;
    return new_str;
}

String CopyString(String given_str){
    String new_str = CreateString();
    for(int i =0;i<SIZE_STRING;i++){
        new_str[i]=given_str[i];
    }
    return new_str;
}

String CopyStringByCoord(String given_str,short int begin,short int end){
    if(!given_str || end<=begin) return NULL;
    String new_str = CreateString();

    for(int i = 0;i<end - begin;i++){
        new_str[i] =  given_str[begin+i];
    }

    new_str[(end-begin)]='\0';
    return new_str;
}

typedef struct word{
    String word;
    struct word*next_word;
}Word;

typedef struct phrase{
    Word*first_word;
    unsigned long int number_of_words;
}Phrase;

Phrase*CreatePhrase(){
    Phrase*new_phrase = malloc(sizeof(Phrase));
    if(!new_phrase) return NULL;

    new_phrase->first_word=NULL;
    new_phrase->number_of_words=0;

    return new_phrase;
}

Word*CreateWord(String given_str){
    Word*new_word = malloc(sizeof(Word));
    if(!new_word) return NULL;

    new_word->word=given_str;
    new_word->next_word=NULL;

    return new_word;
}

int AddWordToPhrase(Phrase*phrase,Word*word){
    if(!phrase || !word) return 1;

    if(phrase->first_word==NULL && phrase->number_of_words==0){
        phrase->first_word=word;
        phrase->number_of_words=1;

        return 0;
    }else{
        Word*temp=phrase->first_word;

        while(temp->next_word!=NULL){
            temp=temp->next_word;
        }
        temp->next_word=word;
        phrase->number_of_words++;

        return 0;
    }
}

int ReturnValueChar(String given_str,int position){
    return (int)given_str[position];
}

Phrase*Tokenize(String given_str){
    if(!given_str) return NULL;

    Phrase*phrase = CreatePhrase();
    if(!phrase) return NULL;

    short int begin=0;
    short int end=0;

    for(int i =0;i<SIZE_STRING;i++){
        if(ReturnValueChar(given_str,i)==32){
            end=i;
            AddWordToPhrase(phrase,CreateWord(CopyStringByCoord(given_str,begin,end)));
            begin=end+1;
        }else{
            if(ReturnValueChar(given_str,i)==0){
               AddWordToPhrase(phrase,CreateWord(CopyStringByCoord(given_str,begin,i)));
               break;
            }
        }
    }
    return phrase;
}

int ShowPhrase(Phrase*given_phrase){
    if(!given_phrase || !given_phrase->first_word) return 1;

    Word*temp = given_phrase->first_word;
    while(temp!=NULL){
        printf("%s\n",temp->word);
        temp=temp->next_word;
    }
    return given_phrase->number_of_words;
}

int main(){
    String user_str = CreateString();
    if(!user_str) return 1;

    printf("Digite uma frase qualquer:");
    fgets(user_str,SIZE_STRING,stdin);

    int number_of_words = ShowPhrase(Tokenize(user_str));
    printf("Total de palavras:%i",number_of_words);

    return 1;
}
