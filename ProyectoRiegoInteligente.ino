    
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

int senhumedad = A0;
int relay = 2;
int ledrojo = 6;
int ledverde = 3;
int ledamarillo = 4;
const int motor = 5;
const int tmp = A5;

LiquidCrystal_I2C lcd(0x27, 16, 2); // cambia por la dirección real

void setup() {
  lcd.init();        // inicializa
  lcd.backlight();   // enciende luz de fondo
  lcd.setCursor(0,0);
  lcd.print("Sistema de riego");
  lcd.setCursor(0,1);
  lcd.print("INICIANDO...");
  delay(4000);
  lcd.clear();



  pinMode(relay,OUTPUT);
  
pinMode(ledrojo,OUTPUT);
pinMode(ledverde,OUTPUT);
pinMode(ledamarillo,OUTPUT);
  
pinMode(motor,OUTPUT); 
pinMode(tmp,INPUT);  

}




void loop() {
  
int humedad = analogRead(senhumedad); 
int temperatura = analogRead(tmp);
  
Serial.print("el valor de la humedad es: ");
Serial.println(humedad);

delay(1000);
  
Serial.println("el valor de la temperatura es: ");  
Serial.println(temperatura);



char buffer[16];

lcd.setCursor(0, 0);
sprintf(buffer, "Humedad:%d", humedad);
lcd.print(buffer);

lcd.setCursor(0, 1);
sprintf(buffer, "Temp:%d", temperatura);
lcd.print(buffer);



delay(3000);
  
  if( humedad < 272 && humedad >= 0){
  
 digitalWrite(ledrojo,HIGH);
 digitalWrite(ledverde,LOW);
 digitalWrite(ledamarillo,LOW);   
    
 digitalWrite(motor,HIGH);   
    
  }


  
    if( humedad > 273 && humedad <542 ){
  
 digitalWrite(ledverde,LOW);
 digitalWrite(ledrojo,LOW);
 digitalWrite(ledamarillo,HIGH);     
      
 digitalWrite(motor,LOW);    
    
  }
  
  
   if( humedad > 543 && humedad < 816){
  
 digitalWrite(ledverde,HIGH);
 digitalWrite(ledrojo,LOW);
 digitalWrite(ledamarillo,LOW);     
      
 digitalWrite(motor,LOW);    
    
  }
  

}