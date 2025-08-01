#include <Deneyap_SicaklikNemOlcer.h>    
TempHum TempHum;                                   
  
void setup() {
   Serial.begin(115200);              // 115200 baud hızında seri haberleşme başlatılıyor               
   if(!TempHum.begin(0x70)){          // Sensör 0x70 I2C adresinden başlatılmaya çalışılıyor             
      delay(3000);
      Serial.println("I2C bağlantısı başarısız ");  // Eğer sensör başlatılamazsa hata mesajı yazdırılıyor
   }
   
   uint16_t READ_ID = TempHum.getReadID();    // Sensörün kimlik numarası okunuyor      
   Serial.print("READ_ID = ");                // Kimlik numarası etiketi yazdırılıyor
   Serial.println(READ_ID);
}

void loop() {  
   float Tempvalue = TempHum.getTempValue();  
   Serial.print("Sıcaklık = ");
   Serial.print(Tempvalue);
   float Humvalue = TempHum.getHumValue();       
   Serial.print("°C   Nem = %");
   Serial.println(Humvalue);
   
  if (Tempvalue > 26 && Humvalue > 40) {                                             // Sıcak ortam durumu                                     
  neopixelWrite(RGBLED,100,0,0);                // RGB LED kırmızı yanar                                    
  }
  else if(Tempvalue >= 21 && Tempvalue <= 26 && Humvalue >= 40 && Humvalue <= 60) { //Konforlu ortam
   neopixelWrite(RGBLED,0,100,0);                                                   // RGB LED yeşil yanar
  }
  else if(Tempvalue < 21 && Humvalue  < 40)   {                                     //Soğuk ve kuru ortam
  neopixelWrite(RGBLED,0,0,100);                                                    // RGB LED mavi yanar
   }
  else {
  neopixelWrite(RGBLED,0,0,0);
  }
   delay(1000);                                     
}   

