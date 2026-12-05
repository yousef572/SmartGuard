#define Agas A0
int a;
void setup(){

Serial.begin(9600);
pinMode(Agas, INPUT);

}
void loop (){

  a=analogRead(Agas);
  Serial.println(a);
}