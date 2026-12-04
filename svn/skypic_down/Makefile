# **************************************************************************
# Fichero makefile.
# --------------------------------------------------------------------------
# Licencia GPL. Juan Gonzalez Gomez
# --------------------------------------------------------------------------
#
#***************************************************************************

#---- Compilador
CC = gcc
CFLAGS = -Wall

all: skypic-down

#---------------------------
#       OBJETIVOS
#---------------------------
#-- skypic-down
NAME1= skypic-down
DEP1 = $(NAME1).o intelHex.o sg-tramas-picp.o 

$(NAME1): $(DEP1)
	    $(CC) -o $(NAME1) $(DEP1) -lstargate

clean::
	  rm -f $(NAME1) $(NAME1).o $(DEP1) *.bak *.pws .tm_project.cache


#--------------------------
#  REGLAS GENERICAS
#--------------------------
.c.o:
		$(CC) $(CFLAGS) -c $<
