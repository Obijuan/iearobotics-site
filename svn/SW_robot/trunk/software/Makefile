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

NAME4=com-calibration-fase0
DEP4=$(NAME4).o servos.o sin.o

NAME5=com-calibration-fase180
DEP5=$(NAME5).o servos.o sin.o

NAME6=experiment-01
DEP6=$(NAME6).o servos.o sin.o

NAME7=experiment-02
DEP7=$(NAME7).o servos.o sin.o

NAME8=experiment-03
DEP8=$(NAME8).o servos.o sin.o

NAME9=experiment-04
DEP9=$(NAME9).o servos.o sin.o

NAME10=experiment-05
DEP10=$(NAME10).o servos.o sin.o

all: $(NAME2).hex $(NAME3).hex $(NAME4).hex $(NAME5).hex $(NAME6).hex \
     $(NAME7).hex $(NAME8).hex $(NAME9).hex $(NAME10).hex


$(NAME2).hex: $(DEP2)
	$(CC) $(CFLAGS) libm.lib -o $(NAME2) $^ 

$(NAME3).hex: $(DEP3)
	$(CC) $(CFLAGS) libm.lib -o $(NAME3) $^ 

$(NAME4).hex: $(DEP4)
	$(CC) $(CFLAGS) libm.lib -o $(NAME4) $^ 

$(NAME5).hex: $(DEP5)
	$(CC) $(CFLAGS) libm.lib -o $(NAME5) $^ 

$(NAME6).hex: $(DEP6)
	$(CC) $(CFLAGS) libm.lib -o $(NAME6) $^ 

$(NAME7).hex: $(DEP7)
	$(CC) $(CFLAGS) libm.lib -o $(NAME7) $^ 

$(NAME8).hex: $(DEP8)
	$(CC) $(CFLAGS) libm.lib -o $(NAME8) $^ 

$(NAME9).hex: $(DEP9)
	$(CC) $(CFLAGS) libm.lib -o $(NAME9) $^ 

$(NAME10).hex: $(DEP10)
	$(CC) $(CFLAGS) libm.lib -o $(NAME10) $^ 

#--------------------
#- LIMPIEZA
#--------------------
clean:
	rm -f *.o *.hex *.lst *.p *.d *.asm *.cod *.map *~ *.adb *.cof
