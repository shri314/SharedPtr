all: run

out/test: Test.cpp SharedPtr.hpp
	@mkdir -p out
	g++ -o $@ -g3 -fsanitize=address -std=c++17 Test.cpp

run: out/test
	./out/test

clean:
	rm -rf out

.PHONY: run all
