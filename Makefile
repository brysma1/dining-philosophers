CC:= clang
OUT:= main
OPT:= -O0
CFLAGS:= $(OPT) -ggdb -std=c89 -Wall -Wextra -Werror -pedantic -x c

all: $(OUT)

run:$(OUT)
	./$(OUT)

analize:$(OUT)
	@./$(OUT) > data
	@python ./analizer.py
	@rm data

$(OUT): main.c
	$(CC) $(CFLAGS) main.c -o $(OUT)

clean:
	rm -fr $(OUT)

PHONY: clean
