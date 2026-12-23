# Builds Luola for the browser. Needs emcc on the PATH:
#   make -C web -j4 && make -C web serve
OUT = build
SRC = $(wildcard ../src/*.c) compat/sdl12.c compat/gfx.c
OBJ = $(patsubst %.c,$(OUT)/obj/%.o,$(notdir $(SRC)))
VPATH = ../src compat

PORTS = -sUSE_SDL=2 -sUSE_SDL_IMAGE=2 -sSDL2_IMAGE_FORMATS=png \
        -sUSE_SDL_MIXER=2 -sUSE_SDL_TTF=2 -sUSE_ZLIB=1
OPT = -O2
CFLAGS = $(OPT) -std=gnu99 -Wall -Icompat -DHAVE_CONFIG_H \
         -DPACKAGE_DATA_DIR='"/luola"' $(PORTS)
LDFLAGS = $(OPT) $(PORTS) -lidbfs.js -sASYNCIFY -sASYNCIFY_STACK_SIZE=65536 \
          -sALLOW_MEMORY_GROWTH -sSTACK_SIZE=1048576 -sEXIT_RUNTIME \
          -sENVIRONMENT=web -sEXPORTED_RUNTIME_METHODS=FS,IDBFS,callMain \
          -sINVOKE_RUN=0 --pre-js pre.js

DATA = $(OUT)/data
all: $(OUT)/luola.js $(OUT)/index.html

$(OUT)/obj/%.o: %.c config.h $(wildcard ../src/*.h) $(wildcard compat/*.h)
	@mkdir -p $(OUT)/obj
	emcc $(CFLAGS) -c $< -o $@

$(OUT)/luola.js: $(OBJ) pre.js $(shell find ../data -type f)
	rm -rf $(DATA) && cp -r ../data $(DATA) && find $(DATA) -name 'Makefile*' -delete
	emcc $(LDFLAGS) $(OBJ) --embed-file $(DATA)@/luola -o $@

$(OUT)/index.html: index.html
	cp $< $@

serve: all
	cd $(OUT) && python3 -m http.server 8080

# The files to deploy
site: all
	rm -rf dist && mkdir dist
	cp $(OUT)/index.html $(OUT)/luola.js $(OUT)/luola.wasm ../COPYING dist/

clean:
	rm -rf $(OUT) dist
.PHONY: all serve site clean
