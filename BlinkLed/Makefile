NAME	:=	blink_led
CC	:=	avr-gcc

SRC	:=	main.c

all:
	$(CC) -Os -DF_CPU=16000000UL -mmcu=atmega328p -c -o $(NAME).o $(SRC)
	$(CC) -mmcu=atmega328p $(NAME).o -o $(NAME)
	avr-objcopy -O ihex -R .eeprom $(NAME) $(NAME).hex
	avrdude -F -V -p ATMEGA328P -P /dev/ttyACM0 -b 115200 -U flash:w:$(NAME).hex
