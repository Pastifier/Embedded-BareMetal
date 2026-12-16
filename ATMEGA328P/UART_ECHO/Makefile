CC          := avr-gcc
OBJCOPY     := avr-objcopy

MCU         := atmega328p
F_CPU       := 16000000UL

CFLAGS      := -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall -Wextra
LDFLAGS     := -mmcu=$(MCU)
OBJFLAGS    := -O ihex -R .eeprom

SRC_DIR     := src
OBJ_DIR     := obj
INC_DIR     := include

SRC         := main.c ringbuffer.c
SRCS        := $(addprefix $(SRC_DIR)/, $(SRC))
OBJS        := $(addprefix $(OBJ_DIR)/, $(SRC:.c=.o))

NAME        := firmware # OCD........

.PHONY: all clean upload

all: $(NAME).hex

$(NAME).hex: $(NAME).elf
	$(OBJCOPY) $(OBJFLAGS) $< $@

$(NAME).elf: $(OBJS)
	$(CC) $(LDFLAGS) $^ -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) -I$(INC_DIR) $(CFLAGS) -c $< -o $@

$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

clean:
	rm -rf $(OBJ_DIR) $(NAME).elf $(NAME).hex

upload:
	avrdude -F -V -p ATMEGA328P -P /dev/ttyACM0 -b 115200 -U flash:w:$(NAME).hex

re: clean all
