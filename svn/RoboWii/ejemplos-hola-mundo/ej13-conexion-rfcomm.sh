#!/bin/bash
#conexion_bluetooth
#Autor: Antonio José Cerezo Aranda
parametro=$1


if [ $parametro = b ]
then
	bluetooth=$2
	cont=0
	while [ -c /dev/rfcomm$cont ]
	do
		((cont = $cont + 1 ))
		echo $cont
	done

	echo "estoy en la parte del B"
	mac=$(hcitool  scan|grep $bluetooth|cut -c 2-18)
	`sudo rfcomm bind rfcomm0 $mac 1`

elif [ $parametro = r ] 
then
	echo "estoy en la parte R"
	`sudo rfcomm release $2`
else
	echo Esta llamada requiere un parametro:
	echo "     b.- Generar la conexion con el dispositivo."
	echo "     r <descriptor del dispositivo>.- Destruir la conexion con el dispositivo."
fi
