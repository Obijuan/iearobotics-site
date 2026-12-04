# **************************************************************************
# Fichero makefile.
# --------------------------------------------------------------------------
# Licencia GPL.
#***************************************************************************

#-- Compilador
CC = sdcc

CFLAGS = -Wl-m -Wl-ainhx8m -mpic14 -p16f876a

NAME2=test-oscillator8
DEP2=$(NAME2).o servos.o sin.o

NAME3=turning-01
DEP3=$(NAME3).o servos.o sin.o


all: $(NAME2).hex $(NAME3).hex


$(NAME2).hex: $(DEP2)
	$(CC) $(CFLAGS) libm.lib -o $(NAME2) $^ 

$(NAME3).hex: $(DEP3)
	$(CC) $(CFLAGS) libm.lib -o $(NAME3) $^ 


#--------------------
#- LIMPIEZA
#--------------------
clean:
	rm -f *.o *.hex *.lst *.p *.d *.asm *.cod *.map *~ *.adb *.cof
