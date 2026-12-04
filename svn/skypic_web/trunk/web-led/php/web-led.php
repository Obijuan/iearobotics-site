<?php	
/*****************************************************************************/
/* Web-led                                                                   */
/*---------------------------------------------------------------------------*/
/*  Encender/Apagar un led via Web a traves de la tarjeta Skypic             */
/* (c) 2010. Andres Alvarez Skinner (alvarezskinner@gmail.com)               */
/* (c) 2010. Juan Gonzalez (juan@iearobotics.com)                            */
/*---------------------------------------------------------------------------*/
/*  LICENCIA: GPL                                                            */
 /****************************************************************************/


/*
Si la variable action que se pasa por post existe abrimos conexion en puerto serie
Esto sirve para comprobar si se ha pulsado algun boton del formulario, si no se aprieta
la variable no existe.
*/
if (isset($_POST['action'])) 
{
	//Incluimos la libreria PHP_Serial
	include "php_serial.class.php";

	//Instanciamos la clase, configurar la conexion y abrirla.
	$serial = new phpSerial;
	$serial->deviceSet("/dev/ttyUSB0");
	$serial->confBaudRate(9600);
	$serial->deviceOpen();

	//Comprobamos que boton se aprieta del formulario
	if ($_POST['action'] == "ON") //Si hemos apretado el boton ON
		$serial->sendMessage("1"); //Enviamos 1
	else if ($_POST['action'] == "OFF") //Si hemos apretado el boton OFF
		$serial->sendMessage("0"); //Enviamos 0

	$serial->deviceClose(); //Cerramos la conexion
}
?>

<html>
	<head>
		<title>Web-Led</title>
	</head>
	<body>
		<form action="web-led.php" method="post">
			<input type="submit" value="ON" name="action">
			<input type="submit" value="OFF" name="action">
		</form>
	</body>
</html>
