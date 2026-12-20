build: main.cpp
	mkdir -p build; \
	clang++ main.cpp -o build/app -I/opt/homebrew/opt/glfw/include -L/opt/homebrew/opt/glfw/lib -lglfw -framework OpenGL;

run:
	./build/app

clean:
	rm -rf build

