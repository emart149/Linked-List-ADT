//-----------------------------------------------------------------------------
// Elijah Martiniano
//  Cruz ID: 1951398
//  Assignment pa1
//-----------------------------------------------------------------------------
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "List.h"

int main(int argc, char* argv[]){
List L = newList();
List R = newList();

fprintf(stdout, "\n");

for(int i=1; i<=10; i++){
      append(L, i);
      append(R, i+10);
   }
printf("Before: ");
printList(stdout, L);
fprintf(stdout, "\n");


/*moveBack(L);
movePrev(L);
movePrev(L);
movePrev(L);
movePrev(L);
List splitList = split(L);
printf("L After: ");
printList(stdout, L);
fprintf(stdout, "\n");
printf("deleted elements: ");
printList(stdout, splitList);
fprintf(stdout, "\n");


List joinList = join(R,L);
List copy = copyList(L);

delete(L);

moveNext(L);
set(L,29);

printf("Cursor data: ");
printf("%d",get(L));
fprintf(stdout, "\n");
clear(L);

printf("L is Equal to R: ");
printf("%i",equals(L,R));
fprintf(stdout, "\n");


printf("Cursor Position: ");
printf("%d",position(L));
fprintf(stdout, "\n");

delete(L);
printf("Cursor Position: ");
printf("%d",position(L));
fprintf(stdout, "\n");


printf("%d",get(L));*/


printf("After: ");
printList(stdout, L);
fprintf(stdout, "\n");



/*   int i;
   List Q = newList();
   List R = newList();

   fprintf(stdout, "\n");

   for(i=1; i<=10; i++){
      EnList(Q, i);
   }
   printList(stdout, Q);
   fprintf(stdout, "\n");

   for(i=1; i<=5; i++){
      DeList(Q);
   }
   printList(stdout, Q);
   fprintf(stdout, "\n");

   for(i=11; i<=15; i++){
      EnList(Q, i);
   }
   printList(stdout, Q);
   fprintf(stdout, "\n");

   for(i=16; i<=19; i++){
      EnList(Q, i);
   }
   printList(stdout, Q);
   fprintf(stdout, "\n\n");

   for(i=13; i<=19; i++){
      DeList(Q);
      EnList(R, i);
   }
   printList(stdout, Q);
   fprintf(stdout, "\n");
   printList(stdout, R);
   fprintf(stdout, "\n");
   fprintf(stdout, "Q %s R\n\n", equals(Q, R)?"equals":"does not equal");

   EnList(Q, 20);
   EnList(R, 200);
   printList(stdout, Q);
   fprintf(stdout, "\n");
   printList(stdout, R);
   fprintf(stdout, "\n");
   fprintf(stdout, "Q %s R\n\n", equals(Q, R)?"equals":"does not equal");

   freeList(&Q);
   freeList(&R);*/
   return(EXIT_SUCCESS);
}
/* Output:

(1, 2, 3, 4, 5, 6, 7, 8, 9, 10)
(6, 7, 8, 9, 10)
(6, 7, 8, 9, 10, 11, 12, 13, 14, 15)
(6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19)

(13, 14, 15, 16, 17, 18, 19)
(13, 14, 15, 16, 17, 18, 19)
Q equals R

(13, 14, 15, 16, 17, 18, 19, 20)
(13, 14, 15, 16, 17, 18, 19, 200)
Q does not equal R

*/