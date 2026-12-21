#include <cstdio>
#include <cstdlib>
#include "Slove.h"

int main()
{
   unsigned Ginput;
   unsigned Oinput;
   Slove comp;

   comp.guess = 14;

   Ginput = 1;
   Oinput = 0;


   for(unsigned i = 0; i < 1296; ++i)
      {
      if(comp.guesses[i])
         {
         unsigned answers[2];
         if(not comp.delGuess(Ginput,Oinput,i,&answers[0],&answers[1]))
            { 
            unsigned aliveGuess[4];
            comp.getColourList(i,aliveGuess);

            printf("alive:");
            for(unsigned iD = 0; iD < 4; ++iD)
               printf("%u,",aliveGuess[iD]);
            printf(" 2,2,0,0 index:%u greenA:%u orangeA:%u\n",i,answers[0],answers[1]);
            }
         }
      }    

   printf("\nnumDel:%u\n",comp.numDel);
}

