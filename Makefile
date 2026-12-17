
all: main.o objects.o matrix.o
	g++ *.o src/glad/glad.c -o game -lglfw -lGL

main.o: src/main.cpp src/shaderClass.hpp src/objects.hpp src/matrix.hpp
	g++ -c src/main.cpp

objects.o: src/objects.cpp src/objects.hpp src/matrix.hpp
	g++ -c src/objects.cpp

matrix.o: src/matrix.cpp src/matrix.hpp
	g++ -c src/matrix.cpp

play:
	./game

clean:
	rm *.o