# **************************************************************************
# Fichero makefile.
# --------------------------------------------------------------------------
# Licencia GPL.
#***************************************************************************

#-- Compilador
CC = sdcc

CFLAGS = -Wl-m -Wl-ainhx8m -mpic14 -p16f876a

#-- Ejemplo : 
NAME1=behaviour1
DEP1=$(NAME1).o oscillator-pyn.o servos.o sin.o timer2.o

all: $(NAME1).hex 

$(NAME1).hex: $(DEP1)
	$(CC) $(CFLAGS)  libm.lib -o $(NAME1) $^ 


#--------------------
#- LIMPIEZA
#--------------------
clean:
	rm -f *.o *.hex *.lst *.p *.d *.asm *.cod *.map *~ *.adb *.cof
