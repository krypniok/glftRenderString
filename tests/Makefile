CC = gcc
CFLAGS = -Wall -O2 -std=c99
GLFT_OBJS = glftRenderString.o
LIBS = -lglfw -lGLEW -lGL -lm -lfreetype

sinband: sinband.c $(GLFT_OBJS)
	$(CC) $(CFLAGS) sinband.c $(GLFT_OBJS) -o sinband $(LIBS)

glftRenderString.o: glftRenderString.c glftRenderString.h
	$(CC) $(CFLAGS) -c glftRenderString.c
