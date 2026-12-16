CC = cl
CFLAGS = /W3 /nologo /D_CRT_SECURE_NO_WARNINGS
TARGET = lab3.exe

OBJS = main.obj app.obj queue.obj sort.obj io.obj

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) /Fe:$(TARGET)

main.obj: main.c app.h
	$(CC) $(CFLAGS) /c main.c /Fomain.obj

app.obj: app.c queue.h sort.h io.h app.h
	$(CC) $(CFLAGS) /c app.c /Foapp.obj

queue.obj: queue.c queue.h
	$(CC) $(CFLAGS) /c queue.c /Foqueue.obj

sort.obj: sort.c queue.h sort.h
	$(CC) $(CFLAGS) /c sort.c /Fosort.obj

io.obj: io.c queue.h io.h
	$(CC) $(CFLAGS) /c io.c /Foio.obj

clean:
	if exist *.obj del /Q *.obg
	if exist $(TARGET) del /Q $(TARGET)