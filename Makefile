CC=gcc
GRUPO=G1
NTAR=2

SRC_DIR=src
SRCDB_DIR=srcdb
OBJ_DIR=obj
BUILD_DIR=build

INCLUDE=-I./incs/
LIBS=-lm

CFLAGS=-Wall -Wextra -Wpedantic -O3
LDFLAGS=
LIBS=-lm

# Detectar sistema operativo
ifeq ($(OS),Windows_NT)
	EXEC=program.exe
	EXECDB=programdb.exe
	RUN=.\$(BUILD_DIR)\$(EXEC)
	RUNDB=.\$(BUILD_DIR)\$(EXECDB)
	MKDIR_BUILD=if not exist $(BUILD_DIR) mkdir $(BUILD_DIR)
	MKDIR_OBJ=if not exist $(OBJ_DIR) mkdir $(OBJ_DIR)
	MKDIR_SRC=if not exist $(SRC_DIR) mkdir $(SRC_DIR)
	MKDIR_SRCDB=if not exist $(SRCDB_DIR) mkdir $(SRCDB_DIR)
	MKDIR_INCS=if not exist incs mkdir incs
	MKDIR_DOCS=if not exist docs mkdir docs
	MKDIR_DB=if not exist db mkdir db
	MKDIR_PLOTS=if not exist plots mkdir plots
	MKDIR_BS=if not exist plots\binarysearch mkdir plots\binarysearch
	MKDIR_BUB=if not exist plots\bubblesort mkdir plots\bubblesort
	MKDIR_COMP=if not exist plots\comparatives mkdir plots\comparatives
	MKDIR_INS=if not exist plots\insertionsort mkdir plots\insertionsort
	MKDIR_SEQ=if not exist plots\sequentialsearch mkdir plots\sequentialsearch
	MKDIR_SEL=if not exist plots\selectionsort mkdir plots\selectionsort
	RM=del /Q
	NULLDEV=NUL
else
	EXEC=program.out
	EXECDB=programdb.out
	RUN=./$(BUILD_DIR)/$(EXEC)
	RUNDB=./$(BUILD_DIR)/$(EXECDB)
	NULLDEV=/dev/null
endif

SRC_FILES=$(wildcard $(SRC_DIR)/*.c)
SRCDB_FILES=$(wildcard $(SRCDB_DIR)/*.c)
OBJ_FILES=$(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRC_FILES))
OBJDB_FILES=$(patsubst $(SRCDB_DIR)/%.c,$(OBJ_DIR)/%_srcdb.o,$(SRCDB_FILES))

all: folders $(OBJDB_FILES) $(OBJ_FILES)
	$(CC) $(CFLAGS) -o $(BUILD_DIR)/$(EXEC) $(OBJ_FILES) $(INCLUDE) $(LIBS) $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c -o $@ $< $(INCLUDE)

$(OBJ_DIR)/%_srcdb.o: $(SRCDB_DIR)/%.c
	$(CC) $(CFLAGS) -c -o $@ $< $(INCLUDE)

build/$(EXECDB): folders $(OBJDB_FILES)
	$(CC) $(CFLAGS) -o $(BUILD_DIR)/$(EXECDB) $(OBJDB_FILES) $(INCLUDE) $(LIBS) $(LDFLAGS)

.PHONY: clean folders send run run-db

clean:
ifeq ($(OS),Windows_NT)
	-$(RM) $(OBJ_DIR)\*.o 2> $(NULLDEV)
	-$(RM) $(BUILD_DIR)\*.exe 2> $(NULLDEV)
	-$(RM) $(BUILD_DIR)\*.out 2> $(NULLDEV)
else
	rm -f $(OBJ_FILES) $(OBJDB_FILES)
	rm -f $(BUILD_DIR)/$(EXEC) $(BUILD_DIR)/$(EXECDB)
endif

folders:
ifeq ($(OS),Windows_NT)
	-@$(MKDIR_SRC) 2> $(NULLDEV)
	-@$(MKDIR_SRCDB) 2> $(NULLDEV)
	-@$(MKDIR_OBJ) 2> $(NULLDEV)
	-@$(MKDIR_INCS) 2> $(NULLDEV)
	-@$(MKDIR_BUILD) 2> $(NULLDEV)
	-@$(MKDIR_DOCS) 2> $(NULLDEV)
	-@$(MKDIR_DB) 2> $(NULLDEV)
	-@$(MKDIR_PLOTS) 2> $(NULLDEV)
	-@$(MKDIR_BS) 2> $(NULLDEV)
	-@$(MKDIR_BUB) 2> $(NULLDEV)
	-@$(MKDIR_COMP) 2> $(NULLDEV)
	-@$(MKDIR_INS) 2> $(NULLDEV)
	-@$(MKDIR_SEQ) 2> $(NULLDEV)
	-@$(MKDIR_SEL) 2> $(NULLDEV)
else
	mkdir -p src srcdb obj incs build docs db
	mkdir -p plots/binarysearch plots/bubblesort plots/comparatives plots/insertionsort plots/sequentialsearch plots/selectionsort
endif

send:
	tar czf $(GRUPO)-$(NTAR).tgz --transform 's,^,$(GRUPO)-$(NTAR)/,' Makefile src srcdb incs docs

run: $(BUILD_DIR)/$(EXEC)
	$(RUN)

run-db: $(BUILD_DIR)/$(EXECDB)
	$(RUNDB)