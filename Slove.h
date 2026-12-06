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

      for(; index != 0; index/=8)
      {
         base7I[timesT] = (index % 8);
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

   void answer(unsigned index,unsigned * answers)
   {
      answers[0] = 0;
      answers[1] = 0;

      unsigned lastG[4];
      unsigned checkG[4];
      bool     gotOCG[4] = {};
      bool     gotOLG[4] = {};
      getColourList(index,checkG);
      getColourList(guess,lastG);

//      printf("\nchecker:");
  //    for(unsigned ic = 0; ic < 4; ++ic)
    //     printf("%u",checkG[ic]);
      //printf("\n");
      
//      printf("lastG:");
  //    for(unsigned il = 0; il < 4; ++il)
    //     printf("%u",lastG[il]);
      //printf("\n");

      for(unsigned iC = 0;iC < 4;++iC)
      {
         for(unsigned iL = 0;iL < 4;++iL)
         {
            if(checkG[iC] == lastG[iL])
            {
               if(iL == iC)
               {
                 answers[0] += 1;
                 if(gotOCG[iC] or gotOLG[iL])
                    answers[1] -= 1; 
                 gotOLG[iL] = true;
                 gotOCG[iC] = true;
               }

               else if (not gotOCG[iC] and not gotOLG[iL])
               {
                 gotOLG[iL] = true;
                 gotOCG[iC] = true;
                 answers[1] += 1;
               }
            }
         }
      }
   }
 
   void delGuess(unsigned greenA,unsigned orangeA,unsigned index)
   {
      unsigned answers[2];
      answer(index,answers);

//      printf("Ganswer:%u Oanswer:%u",answers[0],answers[1]);
      
      if(not check(answers,&numDel,greenA,orangeA))
      {
         guesses[index] = false;
      }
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
      guess               = guesses.getRandSetIndex();
      lastGuesses[timesT] = guess;
   }

   uint32_t colourL[8] = {0xFF0000FF,
                          0x00FF00FF,
                          0x0000FFFF,
                          0xFFFF00FF,
                          0xFF009AFF,
                          0xFF975BFF,
                          0xFFFFFFFF,
                          0x4C4444FF};
   unsigned      numDel = 0;
   unsigned      lastGuesses[20];
   unsigned      lastGreens[20];
   unsigned      lastOranges[20];
   unsigned      guess;
   Guesses<4096> guesses;
   SDL_Rect      rectL[80];
   SDL_Rect      rectLGreen[80];
   SDL_Rect      rectLOrange[80];
};
