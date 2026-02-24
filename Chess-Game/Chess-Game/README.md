# Chess-Game

 This project is the C++ implementation of Player vs Player Chess Game in C++ using SFML graphics Library with some modifications: When a pawn reaches the opposite end of the board, it automatically promotes to a Queen, Rooks and Knights have swapped movement patterns and explosive captures(When a piece captures an enemy piece, ALL pieces in a 3x3 area around the capture explode)

 ![Sample Image](a.png)


## Class Design


![Sample Image2](b.png)

 ## Setting up SFML on Linux

 ```
 $ sudo apt-get install libsfml-dev
 ```
 
## Steps to run this program

Open `src` directory and enter the following commands.

~~~
$ g++ -c main.cpp Square.cpp Pieces.cpp Knight.cpp Bishop.cpp King.cpp Queen.cpp Pawn.cpp Rook.cpp Game.cpp 

$ g++ main.o Square.o Pieces.o Knight.o Bishop.o King.o Queen.o Pawn.o Rook.o Game.o  -lsfml-graphics -lsfml-window -lsfml-system

$ ./a.out
~~~

