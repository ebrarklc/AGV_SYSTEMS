// Pin Tanımlamaları
const int bumperPin = 2;  // 6'lı kauçuk sistem
const int resetPin = 3;   // Switch (Tekli buton)
const int ledPin = 8;     // Alarm/Uyarı LED'i

// Durum (State) Değişkeni
bool ledDurumu = false;   // Başlangıçta LED sönük

void setup() {
  // Haberleşmeyi başlat
  Serial.begin(9600);
  
  // Pin modları
  pinMode(bumperPin, INPUT_PULLUP);
  pinMode(resetPin, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
  
  digitalWrite(ledPin, LOW); // Başlangıçta LED kesin sönük olsun
  
  // Seri Port'un çalıştığını doğrulamak için açılış mesajı
  Serial.println("--- Bumper Test Sistemi Baslatildi ---");
  Serial.println("Pin 2 (Bumper) ve Pin 3 (Reset) dinleniyor...");
}

void loop() {
  // Pin durumlarını okuyalım
  int bumperDurum = digitalRead(bumperPin);
  int resetDurum = digitalRead(resetPin);

  // 1. Durum: Kauçuk sisteme (Bumper) çarpıldı mı?
  if (bumperDurum == LOW) {
    if (ledDurumu == false) { // Sadece sistem kilitli değilse yaz (Sürekli aynı yazıyı spamlamasın)
      Serial.println("Bumper TETIKLENDI! (Pin 2 LOW) -> Sistem Kilitlendi.");
      ledDurumu = true; 
      digitalWrite(ledPin, HIGH); // LED Yanar
    }
  }

  // 2. Durum: Reset (Switch) butonuna basıldı mı?
  if (resetDurum == LOW) {
    if (ledDurumu == true) { // Sadece sistem kilitliyken basılırsa yaz
      Serial.println("Switch BUTONUNA BASILDI! (Pin 3 LOW) -> Sistem Normale Dondu.");
      ledDurumu = false;
      digitalWrite(ledPin, LOW); // LED Söner
    }
  }

  // Sinyal titremelerini (bouncing) engellemek için mini bir gecikme
  delay(50);
}