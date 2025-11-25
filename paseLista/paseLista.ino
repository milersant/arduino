int c = 0;
int item;

void setup() {

  Serial.begin(9600);
  Serial.println("CLEARDATA"); // Limpia datos -- Este comando borra solo los datos registrados
  Serial.println("CLEARSHEET"); //Limpia hoja -- Este comando borra todos los datos de ActiveSheet (¡incluidas las etiquetas!). 
  Serial.println("LABEL,Fecha,Hora,Segundos,item,Sensor0,Sensor1,Sensor2,Sensor3,Sensor4,Sensor5,Sensor6,Sensor7,Sensor8,Sensor9,Sensor10,Sensor11,Sensor12,Sensor13,Sensor14,Sensor15");
  Serial.println("RESETTIMER");
  randomSeed(analogRead(0));

}
void loop() {
 
  int sensor0 = random(300)*5;
  int sensor1 = random(300);
  int sensor2 = random(500);
  int sensor3 = random(100);
  int sensor4 = random(100);
  int sensor5 = random(100);
  int sensor6 = random(100);
  int sensor7 = random(100);
  int sensor8 = random(100);
  int sensor9 = random(100);
  int sensor10 = random(100);
  int sensor11 = random(100);
  int sensor12 = random(100);
  int sensor13 = random(100);
  int sensor14 = random(100);
  int sensor15 = random(100);
  c = c + 1;
  item = c;

  Serial.print("DATA,DATE,TIME,TIMER,"); // Primero se escribe DATA, luego DATE significa la fecha del sistema, TIMER son los segundos desdel último envío,Es importante la última coma de esta línea
  Serial.print(item);
  Serial.print(",");
  Serial.print(sensor0);
  Serial.print(",");
  Serial.print(sensor1);
  Serial.print(",");
  Serial.print(sensor2);
  Serial.print(",");
  Serial.print(sensor3);
  Serial.print(",");
  Serial.print(sensor4);
  Serial.print(",");
  Serial.print(sensor5);
  Serial.print(",");
  Serial.print(sensor6);
  Serial.print(",");
  Serial.print(sensor7);
  Serial.print(",");
  Serial.print(sensor8);
  Serial.print(",");
  Serial.print(sensor9);
  Serial.print(",");
  Serial.print(sensor10);
  Serial.print(",");
  Serial.print(sensor11);
  Serial.print(",");
  Serial.print(sensor12);
  Serial.print(",");
  Serial.print(sensor13);
  Serial.print(",");
  Serial.print(sensor14);
  Serial.print(",");
  Serial.println(sensor15);
  //Atención la última línea debe llevar "ln".
  delay(2000); //milisegundos. 1000 ms = 1 s
}