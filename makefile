TASK_DIR = ./Prgrm_fr_strt
BUILD_DIR = ./bin

TASK = tsk1 tsk2 tsk3


CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2

all: main $(BUILD_DIR)  $(addprefix $(BUILD_DIR)/, $(TASK)) 

$(BUILD_DIR):  
	mkdir -p $(BUILD_DIR)


$(BUILD_DIR)/%: $(TASK_DIR)/%.c
	$(CC) $(CFLAGS) -o $@ $<

main: main.c
	$(CC) $(CFLAGS) -o trigger $<