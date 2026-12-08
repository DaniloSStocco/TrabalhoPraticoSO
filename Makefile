all:
	g++ -Wall -Wextra -std=c++20 -Iinclude -pthread main.cpp components/interface_grafica.cpp -o jogo

clean:
	rm -f jogo