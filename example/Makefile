main: main.cpp
	g++ -std=c++26 -I../include -freflection -Wall -o $@ -MD $<

clean:
	rm -f main

-include $(wildcard *.d)
