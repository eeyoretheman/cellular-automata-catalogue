CC = emcc

all:
	$(CC) -Wall -Wextra -Werror -O3 lib.c \
		--no-entry \
		-sMODULARIZE \
		-sEXPORT_ES6 \
		-sEXPORTED_FUNCTIONS=_step,_malloc,_free \
		-sEXPORTED_RUNTIME_METHODS=HEAPU8 \
		-o main.js

cli:
	gcc -Wall -Wextra -Werror -O3 main.c lib.c -o main
