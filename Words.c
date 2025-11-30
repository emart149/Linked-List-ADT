//-----------------------------------------------------------------------------
// Elijah Martiniano
//  Cruz ID: 1951398
//  Assignment pa1
//-----------------------------------------------------------------------------
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#include"List.h"

// findWord()
// Returns true if char array buf contains word, false otherwise. Array buf 
// must consist of consecutive strings separated by the null '\0' character.
bool find(char* word, char* buf, int n){
   char* next = buf;
   int i;
   for( i=0; i<n; i++ ){
      if( strcmp(word, next)==0 ){
         return true;
      }
      next += (strlen(next)+1);
   }
   return false;
}

// lower()
// Converts all chars in word to lower case.
void lower(char* word){
   int i;
   for ( i=0; word[i] != '\0'; i++) {
      word[i] = tolower( (unsigned char)word[i] );
   }
}

int main(int argc, char * argv[]){

   FILE *infile, *outfile;

   const size_t lineBufferSize = 5000;
   const size_t tokenBufferSizeIncrement = 1000;
   char lineBuffer[lineBufferSize];
   char* token;                       // a single token in lineBuffer
   char* tokenBuffer;                 // concatenation of all tokens, separated by \0
   size_t tokenBufferSize;            // current physical size of tokenBuffer
   int tokenBufferNext;               // index of next open element in tokenBuffer
   int tokenCount;
   int i;
   char delim[] = " \t\n\r\\\"\',<.>/?;:[{]}|`~!@#$%^&*()-_=+0123456789";
   

   // check command line for correct number of arguments
   if( argc != 3 ){
      fprintf(stderr, "Exactly two command lines must be given\n one input file and one ouput file\n");
      exit(EXIT_FAILURE);
   }

   // open files for reading and writing 
   infile  = fopen(argv[1], "r");
   outfile = fopen(argv[2], "w");
   if( infile==NULL ){
      fprintf(stderr, "Unable to open file %s for reading\n", argv[1]);
      exit(EXIT_FAILURE);
   }
   if( outfile==NULL ){
      fprintf(stderr, "Unable to open file %s for writing\n", argv[2]);
      exit(EXIT_FAILURE);
   }

   // read each line of infile, parse tokens, add unique tokens to tokenBuffer
   tokenCount = 0;
   tokenBufferSize = tokenBufferSizeIncrement;
   tokenBuffer = calloc(tokenBufferSize, sizeof(char));
   tokenBufferNext = 0;
   while( fgets(lineBuffer, lineBufferSize, infile) != NULL ) {

      // get first token in lineBuffer
      token = strtok(lineBuffer, delim);

      while( token!=NULL ){ // a token exists
         
         // check if new
         //lower(token);  // don't distinguish upper and lower case
         if( find(token, tokenBuffer, tokenCount) ){  // already have it
            token = strtok(NULL, delim);              //    try another
            continue;
         }

         // expand tokenBuffer if necessary
         if( strlen(token)+2 > tokenBufferSize-tokenBufferNext ){  // #bytes needed > #bytes available
            tokenBufferSize += tokenBufferSizeIncrement;
            tokenBuffer = realloc(tokenBuffer, tokenBufferSize*sizeof(char));
         }

         // append token to tokenBuffer
         strcat(&tokenBuffer[tokenBufferNext], token);
         tokenBufferNext += strlen(token)+1;
         tokenBuffer[tokenBufferNext] = '\0';
         tokenCount++;

         // get next token in lineBuffer
         token = strtok(NULL, delim);        
      }
   }

   // print tokens to outfile
   char tokenArr[tokenCount][12];
   token = tokenBuffer;
   for( i=0; i<tokenCount; i++ ){
      strcpy(tokenArr[i],token);
      fprintf(outfile, "%s\n", token);
      token += (strlen(token)+1);
   }

   printf("\n");
   List indexList = newList();
    fprintf(outfile,"%s","tokenArr: ");
    printList(outfile,indexList);
   fprintf(outfile,"%s","\n");

   fprintf(outfile,"%s","tokenArr: ");
   append(indexList,0);

   for(int j = 1; j<tokenCount; j++){
        //fprintf(outfile,"%s",tokenArr[j]);
    
        moveBack(indexList);
        //fprintf(outfile,"%s",get(indexList));
        //(strcmp(tokenArr[j],tokenArr[get(indexList)])<0);
        while((strcmp(tokenArr[j],tokenArr[get(indexList)])<0) && (position(indexList)!=0)){
            
            movePrev(indexList);
        }
        if((strcmp(tokenArr[j],tokenArr[get(indexList)])<0) && (position(indexList)==0)){  
            insertBefore(indexList,j);
            }else {
                insertAfter(indexList,j);
            }

   }
    printList(outfile,indexList);
    fprintf(outfile,"%s","\n");

    moveFront(indexList);
    for(int z = 0; z< tokenCount; z++){
        fprintf(outfile,"%s",tokenArr[get(indexList)]);
        moveNext(indexList);
        fprintf(outfile,"%s","\n");
    }
   // free memory
   free(tokenBuffer);

   // close files 
   fclose(infile);
   fclose(outfile);

   return(0);
}