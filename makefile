CC=g++
EXEC=run
 
$(EXEC): *.o
	$(CC) -o $@ *.o

debug: *.o
	$(CC) -g -o $@ *.o
 
*.o: *.cpp *.h
	$(CC) -c *.cpp

clean:
	rm *.o
	rm $(EXEC)