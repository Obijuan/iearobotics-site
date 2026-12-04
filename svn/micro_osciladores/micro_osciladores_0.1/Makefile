# **************************************************************************
# Fichero makefile.
# --------------------------------------------------------------------------
# Licencia GPL.
# --------------------------------------------------------------------------
# Autor: Javier Valiente <jvaliente@ifara.com>
#***************************************************************************

#-- Compilador
CC = sdcc

CFLAGS = -Wl-m -Wl-ainhx8m -mpic14 -p16f876a

#-- Ejemplos para el PUERTO B
NAME1=micro-oscillators

all: $(NAME1).hex 
$(NAME1).hex: $(NAME1).c
	$(CC) $(CFLAGS) libm.lib -o $(NAME1) $< 
	
	
#--------------------
#- LIMPIEZA
#--------------------
clean:
	rm -f *.o *.hex *.lst *.p *.d *.asm *.cod *.map *~ *.adb *.cof
