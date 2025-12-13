CC 		:= gcc
CFLAGS 	:= -g -Wall -Wpedantic -Wextra -I./include -std=c11 -D_POSIX_C_SOURCE=200809L -O0

HDR 		:= ./include
SRC 		:= ./src
OBJDIR 		:= ./obj
TESTDIR 	:= ./test

SERVSRC 	:= serv_funcs.c serv.c
CLIENTSRC 	:= client_funcs.c client.c
SHAREDSRC  	:= shared.c fdarr.c list_tinfo.c msg.c
TESTSRC 	:= test_tlist.c main_test.c

SERVOBJ 	:= $(addprefix $(OBJDIR)/, $(patsubst %.c, %.o, $(SERVSRC)))
CLIENTOBJ 	:= $(addprefix $(OBJDIR)/, $(patsubst %.c, %.o, $(CLIENTSRC)))
SHAREDOBJ 	:= $(addprefix $(OBJDIR)/, $(patsubst %.c, %.o, $(SHAREDSRC)))

TESTOBJ 	:= $(addprefix $(TESTDIR)/, $(patsubst %.c, %.o, $(TESTSRC)))

SERVBIN 	:= serv
CLIENTBIN 	:= client


$(OBJDIR)/%.o: $(SRC)/%.c
	$(CC) $(CFLAGS) -c $< -o $@


$(TESTDIR)/%.o: $(TESTDIR)/%.c # for test source
	$(CC) $(CFLAGS) -c $< -o $@


s: $(SHAREDOBJ) $(SERVOBJ)
	$(CC) $(CFLAGS) $^ -o $(SERVBIN)


c: $(SHAREDOBJ) $(CLIENTOBJ)
	$(CC) $(CFLAGS) $^ -o $(CLIENTBIN)


sc: $(SHAREDOBJ) $(CLIENTOBJ) $(SERVOBJ)
	@echo "SERVER AND CLIENT RULE"
	$(CC) $(CFLAGS) $(SHAREDOBJ) $(SERVOBJ) -o $(SERVBIN)
	$(CC) $(CFLAGS) $(SHAREDOBJ) $(CLIENTOBJ) -o $(CLIENTBIN)



test: $(TESTOBJ) $(word 1, $(SERVOBJ)) $(word 1, $(CLIENTOBJ)) $(SHAREDOBJ)
	@echo "TEST RULE"
	$(CC) $(CFLAGS) $^ -o $(TESTDIR)/$@
