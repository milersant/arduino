// Incluimos la librería de los motores proporcionada en la página donde se compraron los componentes
#include <LEANTEC_ControlMotor.h>
// Configuramos los pines que vamos a usar
ControlMotor control(2, 3, 7, 4, 6, 5);  // MotorDer1,MotorDer2,MotorIzq1,MotorIzq2,PWM_Derecho,PWM_Izquierdo

// Agregamos la librería del ultrasonido, también descargada de dicha página
#include <Ultrasonic.h>

// Configuramos los pines y el delay máximo (Distancia)
Ultrasonic sensorcentral(9, 8, 80000);    // (Trig PIN,Echo PIN, microsegundos max "distancia máxima") 30000us = 5 metros
Ultrasonic sensorderecha(11, 10, 80000);  // Se configuran también los otros dos sensores, esto es un añadido para permitir al robot saber hacia donde debe girar.
Ultrasonic sensorizquierda(13, 12, 80000);


// Declaramos las variables
long distanciacentral = 0;  // Almacenamos la distancia para cada sensor por separado
long distanciaderecha = 0;
long distanciaizquierda = 0;

// Esta función se usa para parar los motores, para ahorrar espacio y no poner tantas veces el mismo código.
// Se llama a la función indicando el tiempo que quiere que estén los motores parados
void parada(uint16_t tiempo) {
  control.Motor(0, 0);  // Para los motores

  
  delay(tiempo);        // Espera el tiempo que se le indique.
}


void setup(void) {
}

void loop(void) {

  distanciacentral = sensorcentral.Ranging(CM);  // Guardamos la distancia en la variable para cada sensor.
  distanciaderecha = sensorderecha.Ranging(CM);
  distanciaizquierda = sensorizquierda.Ranging(CM);


  //--------------------------------------------- Si hay mas de 30 cm en todos los sensores -------------------------------------------
  if (distanciacentral > 30 && distanciaderecha > 30 && distanciaizquierda > 30) {

    control.Motor(255, 0);  // Avanzamos en línea recta a máxima potencia

  }
  //----------------------------------------------- Si hay menos de 30 cm en alguno de los sensores o en varios a la vez (en todos a la vez iría marcha atrás) ---------------------------------------------
  else {
    if (distanciaderecha < 30 && distanciaizquierda > 30 && distanciacentral > 30) {
      control.Motor(255, 100);
      delay(200);
      parada(500);

    } else {
      if (distanciaderecha > 30 && distanciacentral > 30 && distanciaizquierda < 30) {
        control.Motor(255, -100);
        delay(200);
        parada(500);
      } else {
        if (distanciacentral < 30 && distanciaderecha > 30 && distanciaizquierda > 30) {
          control.Motor(255, -100);
          delay(200);
          parada(500);
        } else {
          if (distanciacentral < 30 && distanciaizquierda < 30 && distanciaderecha > 30) {
            control.Motor(255, -140);
            delay(200);
            parada(500);

          } else {
            if (distanciacentral < 30 && distanciaderecha < 30 && distanciaizquierda > 30) {

              control.Motor(255, 140);
              delay(200);
              parada(500);
            } else {
              control.Motor(-255, 0);
              delay(900);
              control.Motor(255, 200);
              delay(200);
              parada(500);
            }
          }
        }
      }
    }
  }
}
