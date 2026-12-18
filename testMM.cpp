#include <cstdio>
#include <cstdlib>
#include "Screen.h"
#include "gameEngine.h"
#include "Slove.h"
#include "HitBox.h"

int main()
{
   bool   stop      = false;
   unsigned Ginput;
   unsigned Oinput;
   int      timesT   = 0;
   unsigned maxGuess = 0;
   unsigned maxI     = 0;
   unsigned average  = 0;
   Slove comp;

   for(unsigned i = 0; i < 1296; ++i)
   {
      timesT = 0;
      stop   = false;

      while(not stop)
      {
         comp.chooseGuess(timesT);
            
         unsigned answers[2];
         comp.answer(comp.guess,i,answers);

         Ginput = answers[0];
         Oinput = answers[1];

         for(unsigned i = 0; i < 1296; ++i)
         {
            if(comp.guesses[i])
              comp.delGuess(Ginput,Oinput,i);
         }

         if(comp.numDel == 1295)
         {
           stop = true;
         }

         timesT += 1;

       }

       comp.numDel = 0;
       for(unsigned i = 0; i < 1296; ++i)
          comp.guesses[i] = true;

       if(timesT > maxGuess)
       {
         maxGuess = timesT;
         maxI     = i;
       }

       average += timesT;
   }


   average = average/1296;
   printf("\naverage:%u max:%u maxI:%u",average,maxGuess,maxI);
   fflush(stdout);

}


