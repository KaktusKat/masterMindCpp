
CPPFLAGS=-O3 -I/opt/homebrew/include -Wall
LDFLAGS=-L/opt/homebrew/lib -lsdl3

all: main testMM base6C testMMDel

main: main.cpp gameEngine.h Animation.h Image.h Screen.h HitBox.h Slove.h Guesses.h
	c++ $(CPPFLAGS) $(LDFLAGS) main.cpp -o main

testMMDel: testMMDel.cpp Slove.h Guesses.h
	c++ $(CPPFLAGS) $(LDFLAGS) testMMDel.cpp -o testMMDel

testMM: testMM.cpp gameEngine.h Animation.h Image.h Screen.h HitBox.h Slove.h Guesses.h
	c++ $(CPPFLAGS) $(LDFLAGS) testMM.cpp -o testMM

base6C: base6C.cpp Slove.h
	c++ $(CPPFLAGS) $(LDFLAGS) base6C.cpp -o base6C

clean:
	rm main testMM base6C testMMDel
