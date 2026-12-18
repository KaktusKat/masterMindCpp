
CPPFLAGS=-O3 -I/opt/homebrew/include -Wall
LDFLAGS=-L/opt/homebrew/lib -lsdl3

all: main testMM

main: main.cpp gameEngine.h Animation.h Image.h Screen.h HitBox.h Slove.h Guesses.h
	c++ $(CPPFLAGS) $(LDFLAGS) main.cpp -o main

testMM: testMM.cpp gameEngine.h Animation.h Image.h Screen.h HitBox.h Slove.h Guesses.h
	c++ $(CPPFLAGS) $(LDFLAGS) testMM.cpp -o testMM

clean:
	rm main testMM
