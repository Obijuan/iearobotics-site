# **************************************************************************
# Fichero makefile.
# --------------------------------------------------------------------------
# Licencia GPL.
#***************************************************************************

#-- Compilador
CC = sdcc

CFLAGS = -Wl-m -Wl-ainhx8m -mpic14 -p16f876a

#-- Ejemplo 1: Oscilacion de dos servos
NAME1=ej1-servos2
DEP1=$(NAME1).o servos.o sin.o timer2.o

#-- Ejemplo 2: Locomocion de la configuracion PP
NAME2=ej-PP1
DEP2=$(NAME2).o servos.o sin.o timer2.o

all: $(NAME1).hex $(NAME2).hex

$(NAME1).hex: $(DEP1)
	$(CC) $(CFLAGS) libm.lib -o $(NAME1) $^ 	

$(NAME2).hex: $(DEP2)
	$(CC) $(CFLAGS) libm.lib -o $(NAME2) $^ 	
	
#--------------------
#- LIMPIEZA
#--------------------
clean:
	rm -f *.o *.hex *.lst *.p *.d *.asm *.cod *.map *~ *.adb *.cof
