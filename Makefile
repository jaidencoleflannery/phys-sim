build: src/main.cpp
	mkdir -p build
	clang -c external/glad/src/glad.c -Iexternal/glad/include -o glad.o
	clang++ src/main.cpp glad.o -o build/app -Isrc -Iexternal/glad/include -I/opt/homebrew/opt/glfw/include -L/opt/homebrew/opt/glfw/lib -lglfw -framework OpenGL

run:
	./build/app

clean:
	rm -rf build

