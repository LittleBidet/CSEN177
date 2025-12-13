all: fifo.c lru.c sc.c
	gcc -o lru lru.c
	gcc -o fifo fifo.c
	gcc -o sec_chance sc.c

clean:
	rm -f *.out lru fifo sec_chance input_gen