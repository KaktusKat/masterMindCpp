#pragma once

#include <cstdlib>

template <unsigned SIZE>
class Guesses
{
public:
   Guesses()
   {
      for(unsigned i = 0 ; i < SIZE; ++i)
         state[i] = true;

      srand(time(0));
   }

   bool& operator[](unsigned index)
   {
      return state[index];
   }

   unsigned getRandSetIndex() const
   {
      while(true)
      {
         unsigned guess = rand() % SIZE;
         if(state[guess])
            return guess;
      }
   }

private:
   bool state[SIZE];
};
