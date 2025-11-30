//-----------------------------------------------------------------------------
// List.c
//    Elijah Martiniano
//  Cruz ID: 1951398
//  Assignment pa1
//-----------------------------------------------------------------------------
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>
#include "List.h"


// structs --------------------------------------------------------------------

// private Node type
typedef struct Node{
   struct Node* prev;
   ListElement data;
   struct Node* next;
} Node;

typedef struct cursor{
    Node* currAddress;
    int position;
    int cursorData;

}cursor;

// private ListObj type
typedef struct ListObj{
   Node* front;
   Node* back;
   int length;
   cursor* pCursor;
} ListObj;


// Constructors-Destructors ---------------------------------------------------

// newNode()
// Returns a pointer to new Node object. Initializes next and data fields.
Node* newNode(ListElement data){
   Node* N = malloc(sizeof(Node));
   assert( N!=NULL );
   N->prev = NULL;
   N->data = data;
   N->next = NULL;
   return(N);
}

cursor* newCursor(){
   cursor* C = malloc(sizeof(cursor));
   assert( C!=NULL );
   C->position = -1;
   C->cursorData = NULL;
   return(C);
}

// newList()
// Returns reference to new empty List object.
List newList(){
   List L;
   L = malloc(sizeof(ListObj));
   assert( L!=NULL );
   L->front = L->back = NULL;
   L->length = 0;
   L->pCursor = newCursor();
   L->pCursor->position = -1;
   L->pCursor->currAddress = NULL;
   L->pCursor->cursorData = NULL;

   return(L);
}

// freeList()
// Frees all heap memory associated with List *pL, and sets *pL to NULL.
void freeList(List* pL){
   if(pL!=NULL && *pL!=NULL) { 
      while( length(*pL) >0 ) { 
         deleteFront(*pL); 
      }
      free(*pL);
      *pL = NULL;
   }
}


// Access functions -----------------------------------------------------------
// length() 
// Returns the number of elements in L.
int length(List L){
   if( L==NULL ){
      fprintf(stderr, "List Error: length(): NULL List reference\n");
      exit(EXIT_FAILURE);
   }
   return(L->length);
}
// position() 
// If cursor is defined, returns the position of the cursor element, otherwise  
// returns -1. 
int position(List L){
    if(length(L) < 1){
        return(-1);
    }

    if(L->pCursor->currAddress <= 0){
        return(-1);
    }

    return(L->pCursor->position);
}; 

// front() 
// Returns front element. Pre: length()>0 
ListElement front(List L){
   if( L==NULL ){
      fprintf(stderr, "List Error: front(): NULL List reference\n");
      exit(EXIT_FAILURE);
   }
   if( length(L) < 1 ){
      fprintf(stderr, "List Error: front(): empty List\n");
      exit(EXIT_FAILURE);
   }
   return(L->front->data);
}

// back()!!!
// Returns back element. Pre: length()>0 
ListElement back(List L){
    if( L==NULL ){
      fprintf(stderr, "List Error: back(): NULL List reference\n");
      exit(EXIT_FAILURE);
   }
   if( length(L) < 1 ){
      fprintf(stderr, "List Error: front(): empty List\n");
      exit(EXIT_FAILURE);
   }
   return(L->back->data);
}; 

// get()!!!
// Returns cursor element. Pre: length()>0, position()>=0 
ListElement get(List L){
    if( L==NULL ){
      fprintf(stderr, "List Error: get(): NULL List reference\n");
      exit(EXIT_FAILURE);
   }
    if(L->pCursor->position <= -1){
      fprintf(stderr, "List Error: get(): Cursor not defined\n");
      exit(EXIT_FAILURE);
    }
    return(L->pCursor->cursorData);

}; 

// equals() 
// Returns true if A and B are the same integer sequence, false otherwise. The  
// cursor is not altered in either List. 
bool equals(List A, List B){
    Node* N = A->front;
    Node* M = B->front;
    bool isEqual = false;

   if( (A ==NULL) || (B == NULL) ){
      fprintf(stderr, "List Error: printList(): NULL List reference\n");
      exit(EXIT_FAILURE);
   }
   if(length(A) != length(B)){
    return false;
   }

   for( N =A->front ; N != NULL; N =N->next ){
    printf("%i",M->data);

    if(N->data == M->data){
        printf("True");
        isEqual = true;
    }else{
        printf("False");
        isEqual = false; 
    }
    M = M->next;
    printf("\n");

   }
   return isEqual;



   /*if( A==NULL || B==NULL ){
      fprintf(stderr, "List Error: equals(): NULL List reference\n");
      exit(EXIT_FAILURE);
   }

   bool eq = ( A->length == B->length );
   Node* N = A->front;
   Node* M = B->front;
   while( eq && N!=NULL ){
      eq = ( N->data==M->data );
      N = N->next;
      M = M->next;
   }
   return eq;*/
}; 



// Manipulation procedures ----------------------------------------------------


// clear() 
// Resets L to its original empty state. 
void clear(List L){
    Node* N = NULL;
    if( L==NULL ){
      fprintf(stderr, "List Error: DeList(): NULL List reference\n");
      exit(EXIT_FAILURE);
   }
    while(length(L) >= 2){
        N = L->front;
        L->front = L->front->next; 
        L->front->prev = NULL;

        free(N);
        L->length--;
    }

    if(length(L) == 1){

        N = L->front;
        L->front = L->back = NULL;
        free(N);
        L->length--;
    }

}; 


// set() 
// Overwrites the cursor element’s data with x. Pre: length()>0, position()>=0 
void set(List L, ListElement x){
    if( L==NULL ){
      fprintf(stderr, "List Error: set(): NULL List reference\n");
      exit(EXIT_FAILURE);
    }
    if(L->pCursor->position < 0){
      fprintf(stderr, "List Error: set(): Cursor not defined\n");
      exit(EXIT_FAILURE);
    }
    if(L->length < 1){
      fprintf(stderr, "List Error: set(): Empty List\n");
      exit(EXIT_FAILURE);
    }

    
    
    L->pCursor->currAddress->data = x;
    L->pCursor->cursorData = x;

    


};  


// moveFront() 
// If L is non-empty, places the cursor under the front element, otherwise does  
// nothing. 
void moveFront(List L){
    if( L==NULL ){
      fprintf(stderr, "List Error: moveFront(): NULL List reference\n");
      exit(EXIT_FAILURE);
    }
    if( L->front==NULL ){
      fprintf(stderr, "List Error: moveFront(): NULL Front reference\n");
      exit(EXIT_FAILURE);
    }
    Node* pFront = L->front;
    //fprintf(stdout, "1");
    L->pCursor->currAddress = L->front;
    //fprintf(stdout, "2");
    L->pCursor->position = 0;
    //printf("%d",L->front->data);
    L->pCursor->cursorData = pFront->data;
    //fprintf(stdout, "4");
}; 


// moveBack() 
// If List is non-empty, places the cursor under the back element, otherwise  
// does nothing. 
void moveBack(List L){
    if( L==NULL ){
      fprintf(stderr, "List Error: moveBack(): NULL List reference\n");
      exit(EXIT_FAILURE);
    }
    if( L->front==NULL ){
      fprintf(stderr, "List Error: moveBack(): NULL Back reference\n");
      exit(EXIT_FAILURE);
    }
    Node* pBack = L->back;
    L->pCursor->currAddress = L->back;
    L->pCursor->position = length(L) - 1;
    L->pCursor->cursorData = pBack->data;
}; 


// movePrev() 
// If cursor is defined and not at front, moves cursor one step toward front of 
// L, if cursor is defined and at front, cursor becomes undefined, if cursor is 
// undefined does nothing. 
void movePrev(List L){
    if( L==NULL ){
      fprintf(stderr, "List Error: movePrev(): NULL List reference\n");
      exit(EXIT_FAILURE);
    }
    if(L->pCursor->position == 0){
        L->pCursor->position = -1;
        return;
    }
    L->pCursor->position--;
    L->pCursor->currAddress =  L->pCursor->currAddress->prev;
    L->pCursor->cursorData = L->pCursor->currAddress->data;
};  


// moveNext() 
// If cursor is defined and not at back, moves cursor one step toward back of  
// L, if cursor is defined and at back, cursor becomes undefined, if cursor is 
// undefined does nothing. 
void moveNext(List L){
    if( L==NULL ){
      fprintf(stderr, "List Error: moveNext(): NULL List reference\n");
      exit(EXIT_FAILURE);
    }
    if(L->pCursor->position == (length(L))-1 ){
        L->pCursor->position = -1;
        return;
    }
    L->pCursor->position++;
    L->pCursor->currAddress =  L->pCursor->currAddress->next;
    L->pCursor->cursorData = L->pCursor->currAddress->data;
}; 


// prepend() 
// Insert new element into L.  If List is non-empty, insertion takes place  
// before front element. 
void prepend(List L, ListElement data){
    Node* N = newNode(data);

   if( L==NULL ){
      fprintf(stderr, "List Error: prepend(): NULL List reference\n");
      exit(EXIT_FAILURE);
   }
   
   if(  length(L) == 0) { 
      L->front = L->back = N; 
   }else{ 
      N->prev = NULL;
      N->next = L->front;
      L->front->prev = N; 
      L->front = N; 
   }
   L->length++;
}; 


// append() 
// Insert new element into L.  If List is non-empty, insertion takes place  
// after back element. 
void append(List L, ListElement data){
    Node* N = newNode(data);

   if( L==NULL ){
      fprintf(stderr, "List Error: append(): NULL List reference\n");
      exit(EXIT_FAILURE);
   }
   
   if( length(L) == 0) { 
      L->front = L->back = N; 
   }else{ 
      N->prev = L->back;
      N->next = NULL;
      L->back->next = N; 
      L->back = N; 
   }
   L->length++;
}; 


// insertBefore() 
// Insert new element before cursor. Pre: length()>0, position()>=0 
void insertBefore(List L, ListElement data){
    Node* N = newNode(data);
   

    if(length(L) < 1){
        fprintf(stderr, "List Error: insertBefore(): No elements in list\n");
        exit(EXIT_FAILURE);
    }
    if(L->pCursor->position < 0){
        fprintf(stderr, "List Error: insertBefore(): Cursor Undefined\n");
        exit(EXIT_FAILURE);
    }

    
   N->prev =  L->pCursor->currAddress->prev;


    N->next =  L->pCursor->currAddress;
    

    N->data = data;
        


    if(position(L) != 0){
        L->pCursor->currAddress->prev->next = N;    
    }
    L->pCursor->currAddress->prev = N;
    

   if(L->pCursor->position == 0){
      fprintf(stdout, "\n");
        L->front = N;
   }
    L->pCursor->position++;
    L->length++;
}; 


// insertAfter() 
// Inserts new element after cursor. Pre: length()>0, position()>=0 
void insertAfter(List L, ListElement data){
    Node* N = newNode(data);
    if(length(L) < 1){
        fprintf(stderr, "List Error: insertBefore(): No elements in list\n");
        exit(EXIT_FAILURE);
    }
    if(L->pCursor->position < 0){
        fprintf(stderr, "List Error: insertBefore(): Cursor Undefined\n");
        exit(EXIT_FAILURE);
    }

    N->prev =  L->pCursor->currAddress;
    
    N->next =  L->pCursor->currAddress->next;
    
    N->data = data;
    
    if(position(L) != length(L)-1){
        L->pCursor->currAddress->next->prev = N;
    }

    L->pCursor->currAddress->next = N;
    
    if(L->pCursor->position == length(L)-1){
        L->back = N;
        }
    L->length++;

}; 


// deleteFront() 
// Deletes the front element. Pre: length()>0 
void deleteFront(List L){

    Node* N = NULL;

   if( L==NULL ){
      fprintf(stderr, "List Error: DeList(): NULL List reference\n");
      exit(EXIT_FAILURE);
   }
   if(  length(L) == 0 ){
      fprintf(stderr, "List Error: DeList(): empty List\n");
      exit(EXIT_FAILURE);
   }
   N = L->front;
   if( length(L)>=2 ) { 
      L->front = L->front->next; 
      L->front->prev = NULL;

   }else{ 
      L->front = L->back = NULL; 

   }

   L->length--;
   free(N);
}; 


// deleteBack() 
// Deletes the back element. Pre: length()>0 
void deleteBack(List L){
    Node* N = NULL;
   if( L==NULL ){
      fprintf(stderr, "List Error: DeList(): NULL List reference\n");
      exit(EXIT_FAILURE);
   }
   if(  length(L) == 0 ){
      fprintf(stderr, "List Error: DeList(): empty List\n");
      exit(EXIT_FAILURE);
   }
   
   N = L->back;
   if( length(L)>=2 ) { 
      L->back = L->back->prev; 
      L->back->next = NULL;
   }else{ 
      L->front = L->back = NULL; 
   }
   L->length--;
   free(N);
}; 


// delete() 
// Deletes cursor element, making cursor undefined. Pre: length()>0, position()>=0 
void delete(List L){
    if(length(L) < 1){
        fprintf(stderr, "List Error: delete(): No elements in list\n");
        exit(EXIT_FAILURE);
    }
    if(L->pCursor->position < 0){
        fprintf(stderr, "List Error: delete(): Cursor Already Undefined\n");
        exit(EXIT_FAILURE);
    }
        
    Node* prevNode = L->pCursor->currAddress->prev;
    Node* nextNode = L->pCursor->currAddress->next;
    if(L->pCursor->position != 0){
        prevNode->next = L->pCursor->currAddress->next;
        /*printf("set prev node's next: ");
        printf("%i",prevNode->next);
        printf("\n");*/
    }else{
        L->front = L->pCursor->currAddress->next;
    }
    
    if(L->pCursor->position != length(L)-1){
        nextNode->prev = L->pCursor->currAddress->prev;
        /*printf("set next node's prev: ");
        printf("%i",nextNode->prev);
        printf("\n");*/
    }else{
        L->back = L->pCursor->currAddress->prev;
    }
    
    /*L->pCursor->currAddress->prev = NULL;
    L->pCursor->currAddress->data = NULL;
    L->pCursor->currAddress->next = NULL;*/

    L->pCursor->cursorData = NULL;
    L->pCursor->currAddress = NULL;
    L->pCursor->position = -1;

}; 

// Other Functions ------------------------------------------------------------

// printList()
// Prints a string representation of L consisting of a comma separated list 
// of ints, surrounded by parentheses, to outfile.
void printList(FILE* outfile, List L){
   Node* N = NULL;

   if( L==NULL ){
      fprintf(stderr, "List Error: printList(): NULL List reference\n");
      exit(EXIT_FAILURE);
   }

   fprintf(outfile, "(");
   for( N = L->front; N != NULL; N = N->next ){
      fprintf(outfile, FORMAT"%s", N->data, N->next==NULL?"":", ");
      /*printf("%i",N);
      printf("\n");*/
   }
   fprintf(outfile, ")");
}

// copyList() 
// Returns a new List representing the same integer sequence as L.  The cursor 
// in the new list is undefined, regardless of the state of the cursor in L. The 
// List L is unchanged. 
List copyList(List L){
    Node* N = NULL;
    List* K = newList();
    bool isEqual = false;

   if( (L == NULL) ){
      fprintf(stderr, "List Error: printList(): NULL List reference\n");
      exit(EXIT_FAILURE);
   }

   for( N =L->front ; N != NULL; N = N->next ){
    append(K,N->data);
   }
    return(K);
}; 
// join() 
// Returns the concatenation of A followed by B. The cursor in the new List is  
// undefined, regardless of the states of the cursors A in and B. The states of  
// A and B are unchanged. 
List join(List A, List B){
    Node* N = NULL;
    List* K = newList();
    bool isEqual = false;

   if( (A == NULL) ){
      fprintf(stderr, "List Error: printList(): NULL List reference\n");
      exit(EXIT_FAILURE);
   }

   for( N =A->front ; N != NULL; N = N->next ){
    append(K,N->data);
   }
   for( N =B->front ; N != NULL; N = N->next ){
    append(K,N->data);
   }
    return(K);
}; 
// split() 
// Removes all elements before (in front of but not equal to) the cursor element  
// in L. The cursor element in L is unchanged. Returns a new List consisting of  
// all the removed elements. The cursor in the returned list is undefined.  
// Pre: length(L)>0, position(L)>=0 
List split(List L){
    if(length(L) < 1){
        fprintf(stderr, "List Error: split(): No elements in list\n");
        exit(EXIT_FAILURE);
    }
    if(L->pCursor->position < 0){
        fprintf(stderr, "List Error: split(): Cursor Undefined\n");
        exit(EXIT_FAILURE);
    }
    if( (L == NULL) ){
      fprintf(stderr, "List Error: printList(): NULL List reference\n");
      exit(EXIT_FAILURE);
   }

    Node* N = NULL;
    List K = newList();
    bool isEqual = false;
   
   
    for( N = L->front;N != L->pCursor->currAddress;N=N->next){
        append(K,N->data);
        deleteFront(L);
   }
    K->pCursor->position = -1;
    K->pCursor->currAddress = NULL;
     K->pCursor->cursorData = NULL;
    return(K);
};