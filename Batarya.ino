/* YIGIDO TEAM - AKILLI ENERJI IZLEME SISTEMI v1.1
   Robot: SENTIO | Görev Bataryası Takibi
*/

const float R1 = 10000.0;
const float R2 = 4700.0;
const float katsayi = (R1 + R2) / R2; 

void setup() {
  Serial.begin(9600);
  Serial.println("====================================");
  Serial.println("   SENTIO - ENERJI TAKIP MODULU     ");
  Serial.println("====================================");
}

void loop() {
  // Veriyi stabilize etmek için 50 örnek alalım (Paraziti sıfıra indirir)
  long toplamOkuma = 0;
  for(int i = 0; i < 50; i++) {
    toplamOkuma += analogRead(A0);
    delay(2);
  }
  float ortalamaHamDeger = toplamOkuma / 50.0;
  float pinVoltaji = (ortalamaHamDeger * 5.0) / 1023.0;
  
  // Gerçek Akü Voltajı
  float gercekVoltaj = pinVoltaji * katsayi;

  // Batarya Yüzdesi Hesaplama 
  // AGM Akü: 11.5V (Boş) - 13.0V (Dolu Dinlenme) - 14.2V (Şarj Tepesi)
  float yuzde = ((gercekVoltaj - 11.5) / (13.0 - 11.5)) * 100.0;
  
  if(yuzde > 100) yuzde = 100.0;
  if(yuzde < 0) yuzde = 0.0;

  // Durum Belirleme ve Karar Algoritması
  String durum;
  if (gercekVoltaj > 13.8) {
    durum = "SARJ OLUYOR [⚡]"; 
  } else if (gercekVoltaj < 11.8) {
    durum = "KRITIK! SARJA GIT [🚨]";
  } else {
    durum = "CALISMA MODU [OK]";
  }

  // Seri Port Çıktısı (Yazılımın kalbi burası)
  Serial.print("VOLT: "); Serial.print(gercekVoltaj, 2); 
  Serial.print("V | YUZDE: %"); Serial.print(yuzde, 1);
  Serial.print(" | DURUM: "); Serial.println(durum);

  delay(1000);
}