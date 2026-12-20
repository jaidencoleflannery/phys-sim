build: src/main.cpp
	mkdir -p build
	clang -c external/glad/src/glac.c -Iexternal/glad/include -o glad.o
	clang++ src/main.cpp glad.o -o build/app -I/external/glad/include -I/opt/homebrew/opt/glfw/include -L/opt/homebrew/opt/glfw/lib -lglfw -framework OpenGL

run:
	./build/app

clean:
	rm -rf build

