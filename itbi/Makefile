DEBUG_FLAGS = -g -O0 -Wall -Wextra

a.out: clean
	gcc recapitulare/semnale/talk.c

du.out: clean
	gcc $(DEBUG_FLAGS) recapitulare/fs/du.c 

diff.o:
	gcc $(DEBUG_FLAGS) -c recapitulare/fs/diff.c -o diff.o

vector.o:
	gcc $(DEBUG_FLAGS) -c dts/vector.c -o vector.o

binaryTree.o:
	gcc $(DEBUG_FLAGS) -c recapitulare/tuburi/binaryTree.c -o binaryTree.o

clean:
	rm -f *.out *.o *.exe