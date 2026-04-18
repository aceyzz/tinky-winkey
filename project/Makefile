CC = cl.exe
CFLAGS = /nologo /Wall /WX /I inc /c
LDFLAGS = /nologo advapi32.lib user32.lib
OBJ_DIR = obj

SVC_OBJS = $(OBJ_DIR)\svc.obj $(OBJ_DIR)\service.obj $(OBJ_DIR)\core.obj
WINKEY_OBJS = $(OBJ_DIR)\winkey.obj

all: $(OBJ_DIR) svc.exe winkey.exe

svc.exe: $(SVC_OBJS)
	link $(LDFLAGS) $(SVC_OBJS) /OUT:svc.exe

winkey.exe: $(WINKEY_OBJS)
	link $(LDFLAGS) $(WINKEY_OBJS) /OUT:winkey.exe

$(OBJ_DIR):
	if not exist $(OBJ_DIR) mkdir $(OBJ_DIR)

$(OBJ_DIR)\svc.obj: src\svc.c
	$(CC) $(CFLAGS) /Fo$(OBJ_DIR)\ src\svc.c

$(OBJ_DIR)\service.obj: src\service.c
	$(CC) $(CFLAGS) /Fo$(OBJ_DIR)\ src\service.c

$(OBJ_DIR)\core.obj: src\core.c
	$(CC) $(CFLAGS) /Fo$(OBJ_DIR)\ src\core.c

$(OBJ_DIR)\winkey.obj: src\winkey.c
	$(CC) $(CFLAGS) /Fo$(OBJ_DIR)\ src\winkey.c

clean:
	if exist $(OBJ_DIR) rmdir /s /q $(OBJ_DIR)

fclean: clean
	if exist svc.exe del svc.exe
	if exist winkey.exe del winkey.exe

re: fclean all