run: main.cpp
	clang++ main.cpp -o build/app -I/opt/homebrew/opt/glfw/include -L/opt/homebrew/opt/glfw/lib -lglfw -framework OpenGL

clean: rm -f build/app

