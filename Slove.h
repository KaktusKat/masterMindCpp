#include <cassert>
#include <ctime>
#include "Guesses.h"
#include "Screen.h"
#include "gameEngine.h"

class Slove
{
public:

   Slove()
   {
      for(unsigned i = 0; i < 80; ++i)
      {
         rectL[i]       = makeRect(((i % 4) * 50)+100,((i / 4) * 50),50,50);
         rectLGreen[i]  = makeRect(((i % 4) * 25),((i / 4) * 50),24,50);
         rectLOrange[i] = makeRect(((i % 4) * 25)+301,((i / 4) * 50),24,50);
      }
   }

   void getColourList(unsigned index,unsigned * base7I)
   {
      unsigned timesT  = 0;

      for(unsigned i = 0; i < 4; ++i)
         base7I[i] = 0;

      for(; index != 0; index/=6)
      {
         base7I[timesT] = (index % 6);
         timesT         += 1;
      }
   }

   void draw(unsigned * colourList,unsigned level,Screen* screen)
   {
      for(unsigned x = 0; x < 4; ++x)
      {
         screen->blitR(&rectL[level*4+x],colourL[colourList[x]]);
      }
   }

   void drawAnswers(unsigned level,Screen* screen)
   {
      for(unsigned x = 0; x < 4; ++x)
      {
         if(x < lastGreens[level])
            screen->blitR(&rectLGreen[level*4+(3-x)],0x00FF00FF);

         if(x < lastOranges[level])
            screen->blitR(&rectLOrange[level*4+x],0xFFA500FF);
      }
   }

   void answer(unsigned index,unsigned check,unsigned * answers)
   {
      answers[0] = 0;
      answers[1] = 0;

      unsigned lastG[4];
      unsigned checkG[4];
      bool     gotOCG[4] = {};
      bool     gotOLG[4] = {};
      getColourList(index,checkG);
      getColourList(check,lastG);

#if 0
      if(index == 443)
      {
         printf("\nchecker:");
         for(unsigned ic = 0; ic < 4; ++ic)
            printf("%u",checkG[ic]);
         printf("\n");
       
         printf("lastG:");
         for(unsigned il = 0; il < 4; ++il)
            printf("%u",lastG[il]);
         printf("\n");
       }
#endif

      for(unsigned i = 0; i < 4; ++i)
      {
         if(checkG[i] == lastG[i])
         {
            answers[0] += 1;
            gotOLG[i] = true;
            gotOCG[i] = true;
         }
      }

      for(unsigned iC = 0;iC < 4;++iC)
      {
         for(unsigned iL = 0;iL < 4;++iL)
         {
            if(checkG[iC] == lastG[iL])
            {
               if((not gotOCG[iC] and not gotOLG[iL]) and not (iC == iL))
               {
                 gotOLG[iL]  = true;
                 gotOCG[iC]  = true;
                 answers[1] += 1;
               }
            }
         }
      }
 //     printf("gotOLG:%u,%u,%u,%u gotOCG:%u,%u,%u,%u\n",gotOCG[0],gotOCG[1],gotOCG[2],gotOCG[3],gotOLG[0],gotOLG[1],gotOLG[2],gotOLG[3]);
   }
 
   bool delGuess(unsigned greenA,unsigned orangeA,unsigned index,unsigned * green = 0,unsigned * orange = 0)
   {
      unsigned answers[2];
      answer(index,guess,answers);

      if(not check(answers,&numDel,greenA,orangeA))
      {
         guesses[index] = false;
         return true;
      }
      return false;
   }

   bool check(unsigned * answers,unsigned * numDelI,unsigned greenA,unsigned orangeA)
   {
      if(answers[0] != greenA)
      {
        *numDelI += 1;
        return false;
      }
      if(answers[1] != orangeA)
      {
        *numDelI += 1;
        return false;
      }
      return true;
   }

   void chooseGuess(unsigned timesT)
   {
      unsigned maxNumDel = 0;
      unsigned bestI     = 0;
      bool     guessLock = false;

      for(unsigned i = 0; i < 1296; ++i)
      {
         unsigned minNumDel = 10000;
         unsigned minI      = 0;

         for(unsigned possA = 0; possA < 13; ++possA)
         {
             unsigned orangePA = possiableA[possA * 2 + 1];
             unsigned greenPA  = possiableA[possA * 2];
             unsigned numDelI  = 0;
             
             for(unsigned iC = 0; iC < 1296; ++iC)
             {
                if(guesses[iC])
                {
                   unsigned answers[2];
                   answer(i,iC,answers);


                   check(answers, &numDelI, greenPA, orangePA);
                }
             }
             if(numDelI < minNumDel)
             {
                minNumDel = numDelI;
                minI      = i;
             }

         }

         if(numDel == 1295 and guesses[i])
         {
            maxNumDel = minNumDel;
            guessLock = true;
            bestI     = minI;
         }


         if(minNumDel > maxNumDel and not guessLock)
         {
            maxNumDel = minNumDel;
            bestI     = minI; 
         }

      }

      guess               = bestI;
   //   printf("\npossablity:%u minDel:%u\n",guesses[guess],maxNumDel);
      if(timesT > 20)
      {
        printf("\nno:%u\n",timesT);
        fflush(stdout);
        *(volatile int*)0=0;
      }
      lastGuesses[timesT] = guess;
   }

   uint32_t colourL[8] = {0xFF0000FF,  //red
                          0x00FF00FF,  //green
                          0x0000FFFF,  //blue
                          0xFFFF00FF,  //yellow
                          0xFF009AFF,  //pink
                          0xFF975BFF,  //beige
                          0xFFFFFFFF,  //white
                          0x4C4444FF}; //sliver
   unsigned      possiableA[26] = {0,0, 0,1, 0,2, 0,3, 0,4,
                                   1,0, 1,1, 1,2, 1,3,
                                   2,0, 2,1, 2,2,
                                   3,0}; 
   unsigned      numDel = 0;
   unsigned      lastGuesses[20];
   unsigned      lastGreens[20];
   unsigned      lastOranges[20];
   unsigned      guess{0};
   Guesses<1296> guesses;
   SDL_Rect      rectL[80];
   SDL_Rect      rectLGreen[80];
   SDL_Rect      rectLOrange[80];
};
