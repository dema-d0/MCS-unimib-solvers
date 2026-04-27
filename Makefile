SRCDIR = src

#o3: livello massimo di ottimizzazione
CXX = -c -o3

main.exe: main.o
	g++ main.o -o main.exe
	
main.o: $(SRCDIR)/main.cpp $(SRCDIR)/utils.hpp $(SRCDIR)/triangularSolvers.hpp
	g++ $(CXX) $(SRCDIR)/main.cpp -o main.o
	
.PHONY: clean

clean:
	rm *.o *.exe
