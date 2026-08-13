CPPFLAGS = -std=c++20 -Wall -Werror -pedantic -ggdb -pthread
OBJS = Worm.o Terminal.o PixelMatrix.o RGB.o Bullet.o

%.o : %.cpp
	g++ $(CPPFLAGS) -c $< -o $@

P1 : $(OBJS) P1.o
	g++ -lcurses -lpthread $^ -o $@

all : P1

clean :
	rm -f *.o P1
