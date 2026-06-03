#
# app makefile
#
# Copyright (C) 1994 Be Inc.  All Rights Reserved
#

CC			= mwcc
LD			= mwld
APP_NAME		= HelloWorld
TARGET		= $(APP_NAME)
RESOURCE_FORK	= $(APP_NAME).rsrc
CFLAGS		= -c
LDFLAGS		= 

OBJS			= \
	HelloView.o \
	HelloWindow.o \
	HelloWorld.o

$(TARGET): $(OBJ_DIR) $(OBJS) $(RESOURCE_FORK)
	$(LD) -o $@ $(OBJS) -map $@.xMAP -sym on $(LDFLAGS)
	copyres $(RESOURCE_FORK) $@
	mimeset -f $@

$(OBJ_DIR):
	@-mkdir $(OBJ_DIR)

.SUFFIXES: .o .cpp .c

.cpp.o: $(OBJ_DIR)
	$(CC) -o $@ $(CFLAGS) $<

.c.o: $(OBJ_DIR)
	$(CC) -o $@ $(CFLAGS) $<

clean:
	rm -f $(APP_NAME) *.o *.xSYM *.xMAP
