int Echo1 = A3; // LEFT_SENSOR ECHO
int Trig1 = A2; // LEFT_SENSOR TRIG
int Echo2 = A5; // MID_SENSOR ECHO
int Trig2 = A4; // MID_SENSOR TRIG
int Echo3 = A1; // RIGHT_SENSOR ECHO
int Trig3 = A0; // RIGHT_SENSOR TRIG

int in1 = 5;
int in2 = 6;
int in3 = 9;
int in4 = 10;
int ENA = 3;
int ENB = 11;
int ABS = 130;
int Left_Distance = 0, Right_Distance = 0, Middle_Distance = 0;

// Función para mover hacia adelante
void _mForward() {
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
  analogWrite(ENA, ABS);
  analogWrite(ENB, ABS);
  Serial.println("ROBOT_MOVING_FORWARD");
}

// Función para mover hacia atrás
void _mBack() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
  analogWrite(ENA, ABS);
  analogWrite(ENB, ABS);
  Serial.println("ROBOT_MOVING_BACKWARD");
}

// Función para girar a la izquierda
void _mleft() {
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
  analogWrite(ENA, ABS);
  analogWrite(ENB, ABS);
  Serial.println("ROBOT_MOVING_LEFT");
}

// Función para girar a la derecha
void _mright() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
  analogWrite(ENA, ABS);
  analogWrite(ENB, ABS);
  Serial.println("ROBOT_MOVING_RIGHT");
}

// Función para detener el robot
void _mStop() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
  digitalWrite(ENA, LOW);
  digitalWrite(ENB, LOW);
  Serial.println("ROBOT_STOP");
}

// Función para obtener la distancia desde el sensor izquierdo
int Left_Distance_test() {
  digitalWrite(Trig1, LOW);
  delayMicroseconds(2);
  digitalWrite(Trig1, HIGH);
  delayMicroseconds(20);
  digitalWrite(Trig1, LOW);
  float Fdistance = pulseIn(Echo1, HIGH);
  delay(10);
  Fdistance = Fdistance / 29 / 2;
  return (int)Fdistance;
}

// Función para obtener la distancia desde el sensor central
int Middle_Distance_test() {
  digitalWrite(Trig2, LOW);
  delayMicroseconds(2);
  digitalWrite(Trig2, HIGH);
  delayMicroseconds(20);
  digitalWrite(Trig2, LOW);
  float Fdistance = pulseIn(Echo2, HIGH);
  delay(10);
  Fdistance = Fdistance / 29 / 2;
  return (int)Fdistance;
}

// Función para obtener la distancia desde el sensor derecho
int Right_Distance_test() {
  digitalWrite(Trig3, LOW);
  delayMicroseconds(2);
  digitalWrite(Trig3, HIGH);
  delayMicroseconds(20);
  digitalWrite(Trig3, LOW);
  float Fdistance = pulseIn(Echo3, HIGH);
  delay(10);
  Fdistance = Fdistance / 29 / 2;
  return (int)Fdistance;
}

void setup() {
  Serial.begin(9600);
  pinMode(Echo1, INPUT);
  pinMode(Trig1, OUTPUT);
  pinMode(Echo2, INPUT);
  pinMode(Trig2, OUTPUT);
  pinMode(Echo3, INPUT);
  pinMode(Trig3, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  _mStop();
}

void loop() {
  // Obtenemos las distancias de los sensores
  Left_Distance = Left_Distance_test();
  delay(10);
  Middle_Distance = Middle_Distance_test();
  delay(10);
  Right_Distance = Right_Distance_test();
  delay(10);

  Serial.print("Left_Distance: ");
  Serial.print(Left_Distance);
  Serial.print("cm\tMiddle_Distance: ");
  Serial.print(Middle_Distance);
  Serial.print("cm\tRight_Distance: ");
  Serial.println(Right_Distance);

  // Condición adicional: avanzar si hay paredes a ambos lados pero no al frente
  if (Middle_Distance > 30 && Right_Distance <= 20 && Left_Distance <= 20) {
    // Avanzar hacia adelante si hay paredes en ambos lados y no hay obstáculos al frente
    _mForward();
  }

  else if (Middle_Distance <= 30) {
    // Si hay un obstáculo al frente
    if (Right_Distance > 20) {
      // Gira a la derecha si está despejado
      _mright();
      delay(300);
    } 
    else if (Left_Distance > 20) {
      // Si no, gira a la izquierda si está despejado
      _mleft();
      delay(300);
    } 
    else {
      // Retrocede si está atrapado
      _mBack();
      delay(300);
    }
  } 
  else if (Right_Distance <= 20) {
    // Si hay un obstáculo a la derecha, gira a la izquierda
    _mleft();
    delay(300);
  } 
  else {
    // Si ninguna de las condiciones anteriores se cumple, sigue adelante
    _mForward();
  }

  delay(100); // Pausa breve para permitir lectura constante de sensores
}