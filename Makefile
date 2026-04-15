SRCDIR = src

CXX = -c

eigenEx.exe: eigenEx.o
	g++ eigenEx.o -o eigenEx.exe
	
eigenEx.o: $(SRCDIR)/eigenEx.cpp
	g++ $(CXX) $(SRCDIR)/eigenEx.cpp -o eigenEx.o
	
.PHONY: clean

clean:
	rm *.o *.exe
