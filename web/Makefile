# @file Makefile
# @brief Build web version of game project.
# @author aurelien.esnard@u-bordeaux.fr
# @copyright University of Bordeaux. All rights reserved, 2022.


.PHONY: ALL symlink

ALL: symlink game.js game.wasm 

symlink:
	ln -sf ../../game_struct.h src/game_struct.h
	$(foreach file, game game_aux game_ext game_tools history stack, \
		$(foreach ext, c h, \
			ln -sf ../../${file}.${ext} src/${file}.${ext}; \
		) \
	)

LIBSRC  := $(wildcard src/*.c)
LIBOBJ  := $(LIBSRC:.c=.o)

game.wasm game.js: wrapper.o libgame.a
	emcc $^ -o $@ -s ALLOW_MEMORY_GROWTH=1 -s EXPORTED_RUNTIME_METHODS=ccall,cwrap

%.o: %.c
	emcc -I src -c $< -o $@

libgame.a: $(LIBOBJ)
	emar rcs libgame.a $^

clean:
	rm -f *.o src/*.o game.wasm game.js libgame.a

# EOF
