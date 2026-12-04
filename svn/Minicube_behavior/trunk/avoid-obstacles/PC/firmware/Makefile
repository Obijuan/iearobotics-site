# **************************************************************************
# Fichero makefile.
# --------------------------------------------------------------------------
# Licencia GPL.
#***************************************************************************

#-- Compilador
CC = sdcc

CFLAGS = -Wl-m -Wl-ainhx8m -mpic14 -p16f876a

#-- Servidor oscillator
NAME1=servos8-bumpers-skypic
DEP1=$(NAME1).o servos.o libsci.o 


all: $(NAME1).hex 

$(NAME1).hex: $(DEP1)
	$(CC) $(CFLAGS) libm.lib -o $(NAME1) $^ 


#--------------------
#- LIMPIEZA
#--------------------
clean:
	rm -f *.o *.hex *.lst *.p *.d *.asm *.cod *.map *~ *.adb *.cof
