# Otonom Sistemler için Bumper (Tampon) Çarpışma Algılama ve Kilitleme Sistemi

Bu proje, otonom yönlendirmeli araçlar (AGV), Mars Rover tarzı platformlar veya robotik sistemler için tasarlanmış, donanım destekli bir çarpışma algılama (bumper) sistemidir. 

Sistem, fiziksel bir engele çarpıldığında durumu hafızaya alır (state-locking) ve manuel olarak sıfırlanana kadar uyarı vermeye devam eder. Otonom robotların güvenliği için kritik olan bu yapı, yazılımsal gecikmeleri önlemek adına doğrudan donanım seviyesinde bir "VEYA (OR) Kapısı" mantığıyla çalışır.

## 🚀 Özellikler

* **Paralel Bumper Mimarisi:** 6 adet butonun paralel bağlanmasıyla oluşturulmuş kauçuk tampon. Herhangi bir noktadan alınan darbe, tüm sistemi anında tetikler (Donanımsal OR Gate).
* **Durum Kilitleme (State-Locking):** Çarpışma anlık dahi olsa, sistem `true` durumuna geçer ve tehlike geçene kadar bu durumu korur.
* **Manuel Sıfırlama (Hardware Reset):** Sistem kilitlendikten sonra, otonom aracın tekrar hareket edebilmesi için ayrı bir donanım anahtarı (reset butonu) ile sıfırlanması gerekir.
* **Sinyal Filtreleme:** Buton dalgalanmalarını (bouncing) önlemek için dahili PULL-UP dirençleri ve yazılımsal gecikme (debounce) kullanılmıştır.

## 🛠️ Donanım Gereksinimleri

* 1x Arduino (Uno, Nano vb.)
* 6x 4-Bacaklı Push Buton (Bumper bölgesi için, paralel bağlı)
* 1x 4-Bacaklı Push Buton (Reset/Switch için, çapraz bacak bağlantılı)
* 1x LED (Uyarı göstergesi)
* Jumper Kablolar

## 🔌 Pin Bağlantıları (Devre Şeması)

Tüm butonlar, Arduino'nun dahili `INPUT_PULLUP` dirençleri kullanılarak toprağa (GND) çekilecek şekilde bağlanmıştır. Dışarıdan ekstra direnç kullanımına gerek yoktur.

| Bileşen | Arduino Pini | Diğer Bacak |
| :--- | :--- | :--- |
| **Bumper (6'lı Paralel Buton)** | `Pin 2` | `GND` |
| **Reset / Switch Butonu** | `Pin 3` | `GND` |
| **Uyarı LED'i (Anot - Uzun Bacak)**| `Pin 8` | - |
| **Uyarı LED'i (Katot - Kısa Bacak)**| - | `GND` |

> **Not:** 4 bacaklı butonlarda iç kısa devreleri önlemek ve %100 kararlılık sağlamak için lehimlemeler **çapraz bacaklar** (örn: sol üst ve sağ alt) kullanılarak yapılmıştır.

## 💻 Kurulum ve Kullanım

1. Repoyu bilgisayarınıza klonlayın.
2. `kenar_kaucuk.ino` dosyasını Arduino IDE ile açın.
3. Kodu Arduino kartınıza yükleyin.
4. (Opsiyonel) Sistemin anlık durumunu izlemek için Arduino IDE üzerinden **Seri Port Ekranı'nı** (Serial Monitor) açın ve Baud Rate değerini `9600` olarak ayarlayın.

### Çalışma Mantığı

* Otonom araç bir engele çarptığında (Pin 2 `LOW` olduğunda), LED yanar ve Seri Port'a **"Bumper TETIKLENDI! -> Sistem Kilitlendi."** mesajı gönderilir. Çarpışma bitse bile LED yanmaya devam eder.
* Operatör veya kontrolcü Reset butonuna bastığında (Pin 3 `LOW` olduğunda), LED söner ve Seri Port'a **"Switch BUTONUNA BASILDI! -> Sistem Normale Dondu."** mesajı gönderilerek araç tekrar harekete hazır hale gelir.
