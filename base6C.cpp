#include "Slove.h"

#include <cstdio>
#include <cstring>

int main(int argc, const char* argv[])
{
   if (argc != 2)
   {
      fprintf(stderr, "Usage: %s <value>", argv[0]);
      exit(1);
   }

   unsigned value = atoi(argv[1]);
   Slove comp;
   unsigned base6[4];
   comp.getColourList(value,base6);

   printf("base6:");
   for(unsigned i = 0; i < 4; ++i)
   {
      printf("%u",base6[i]);
   }
   printf("\n");
}
