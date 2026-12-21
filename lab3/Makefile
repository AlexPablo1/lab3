CFLAGS = /W3 /nologo /D_CRT_SECURE_NO_WARNINGS
OBJS = main.obj app.obj queue.obj sort.obj io.obj benchmark.obj

all: lab3.exe

lab3.exe: $(OBJS)
	cl $(CFLAGS) $(OBJS) /Fe:lab3.exe

main.obj: main.c app.h
	cl $(CFLAGS) /c main.c /Fomain.obj

app.obj: app.c queue.h sort.h io.h app.h benchmark.h
	cl $(CFLAGS) /c app.c /Foapp.obj

queue.obj: queue.c queue.h
	cl $(CFLAGS) /c queue.c /Foqueue.obj

sort.obj: sort.c queue.h sort.h
	cl $(CFLAGS) /c sort.c /Fosort.obj

io.obj: io.c queue.h io.h
	cl $(CFLAGS) /c io.c /Foio.obj

benchmark.obj: benchmark.c benchmark.h queue.h sort.h io.h
	cl $(CFLAGS) /c benchmark.c /Fobenchmark.obj
	
clean:
	if exist *.obj del /Q *.obj
	if exist lab3.exe del /Q lab3.exe