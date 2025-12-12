CC 		:= gcc
CFLAGS 	:= -g -Wall -Wpedantic -Wextra -I./include -std=c11 -D_POSIX_C_SOURCE=200809L -O0

HDR 	:= ./include
SRC 	:= ./src
OBJDIR 	:= ./obj
TESTDIR := ./test

SERVSRC 	:= serv_funcs.c serv.c
CLIENTSRC 	:= client_funcs.c client.c
SHAREDSRC  	:= shared.c fdarr.c list_tinfo.c

SERVOBJ 	:= $(addprefix $(OBJDIR)/, $(patsubst %.c, %.o, $(SERVSRC)))
CLIENTOBJ 	:= $(addprefix $(OBJDIR)/, $(patsubst %.c, %.o, $(CLIENTSRC)))
SHAREDOBJ 	:= $(addprefix $(OBJDIR)/, $(patsubst %.c, %.o, $(SHAREDSRC)))

SERVBIN 	:= serv
CLIENTBIN 	:= client


$(OBJDIR)/%.o: $(SRC)/%.c
	$(CC) $(CFLAGS) -c $< -o $@


s: $(SHAREDOBJ) $(SERVOBJ)
	$(CC) $(CFLAGS) $^ -o $(SERVBIN)


c: $(SHAREDOBJ) $(CLIENTOBJ)
	$(CC) $(CFLAGS) $^ -o $(CLIENTBIN)


sc: $(SHAREDOBJ) $(CLIENTOBJ) $(SERVOBJ)
	@echo "SERVER AND CLIENT RULE"
	$(CC) $(CFLAGS) $(SHAREDOBJ) $(SERVOBJ) -o $(SERVBIN)
	$(CC) $(CFLAGS) $(SHAREDOBJ) $(CLIENTOBJ) -o $(CLIENTBIN)



test_%: $(TESTDIR)/test_%.c $(word 1, $(SERVOBJ)) $(word 1, $(CLIENTOBJ)) $(SHAREDOBJ)
	@echo "TEST RULE"
	$(CC) $(CFLAGS) $^ -o $(TESTDIR)/$@
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes $(TESTDIR)/$@
