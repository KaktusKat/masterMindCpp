#include <cstdio>
#include <cstdlib>
#include "Screen.h"
#include "gameEngine.h"
#include "Slove.h"
#include "HitBox.h"

int main()
{
   Screen screen(400,1000,"masterMind");
   bool   stop      = false;
   bool   keys[256] = {};
   bool   mouseC[3] = {};
   int    Mx;
   int    My;
   unsigned Ginput;
   unsigned Oinput;
   unsigned guess[4];
   int      timesT = 0;
   Slove comp;

   while(not stop)
   {
      comp.chooseGuess(timesT);


      for(unsigned i = 0;i <= timesT;++i)
      {
         comp.getColourList(comp.lastGuesses[i],guess);
         comp.draw(guess,i,&screen);
      }

      SDL_Event sdl_event;
      eventLoop(keys, sdl_event, mouseC, &Mx, &My, &stop);
      screen.refresh();

      printf("\norangeA:");
      scanf("%u",&Oinput);

      if(Oinput == 100)
        stop = true;

      printf("\ngreenA:");
      scanf("%u",&Ginput);

      comp.lastGreens[timesT]  = Ginput;
      comp.lastOranges[timesT] = Oinput;

      for(unsigned i = 0; i <= timesT; ++ i)
         comp.drawAnswers(i,&screen);

      for(unsigned i = 0; i < 1296; ++i)
      {
         if(comp.guesses[i])
           comp.delGuess(Ginput,Oinput,i);
      }
      printf("\ndeleted:%u left:%u\n",comp.numDel,1296-comp.numDel);

      timesT += 1;
   }

}

