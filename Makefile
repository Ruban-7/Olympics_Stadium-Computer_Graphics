EXE = final

ifeq "$(OS)" "Windows_NT"
    CFLG = -O3 -Wall -std=c99 -DUSEGLEW
    LIBS = -lfreeglut -lglew32 -lglu32 -lopengl32 -lm
    CLEAN = rm -f *.exe *.o *.a
else
    ifeq "$(shell uname)" "Darwin"
        CFLG = -O3 -Wall -Wno-deprecated-declarations -std=c99
        LIBS = -framework GLUT -framework OpenGL
    else
        CFLG = -O3 -Wall -std=c99
        LIBS = -lglut -lGLU -lGL -lm
    endif
    CLEAN = rm -f $(EXE) *.o *.a
endif

all: $(EXE)

.c.o:
	gcc -c $(CFLG) $<

.cpp.o:
	g++ -c $(CFLG) $<

$(EXE): final.o
	gcc $(CFLG) -o $@ $^ $(LIBS)

clean:
	$(CLEAN)

.PHONY: all clean