AGV Kontrol ve Güvenlik Sistemleri (Genel Mimari)

Bu çalışma, otonom mobil robotların (AGV) endüstriyel ortamlarda güvenli, verimli ve sürdürülebilir bir şekilde çalışabilmesi için geliştirilen temel donanım ve yazılım katmanlarını içerir. Sistem; fiziksel güvenlik mekanizmalarından akıllı enerji yönetimine kadar geniş bir yelpazede modüler çözümler sunmaktadır.

Temel Yapı Taşları

1. Donanım Tabanlı Güvenlik (Bumper & Safety)
Yazılımsal gecikmelerin risk oluşturabileceği durumlarda, doğrudan donanım seviyesinde (Hardware-level) müdahale eden güvenlik sistemidir.
State-Locking: Fiziksel bir darbe anında sistemi donanımsal olarak kilitler.
Redundant Design: Paralel anahtarlama mimarisi ile her noktadan %100 algılama sağlar.
2. Akıllı Enerji ve Batarya Yönetimi
Robotun operasyonel sürekliliğini sağlayan kritik izleme katmanıdır.
Veri Filtreleme: Voltaj dalgalanmalarını önlemek için Moving Average gibi algoritmalar kullanılır.
Otonom Karar Verme: Batarya seviyesi kritik eşiğe düştüğünde sistem otomatik olarak "Güvenli Mod" veya "Şarj İstasyonu" protokollerini tetikler.
3. Kontrol ve Entegrasyon
Farklı mikrodenetleyiciler (Arduino, STM32) ve üst seviye işlem birimleri (Jetson, Raspberry Pi) arasındaki veri akışını yönetir.
Sensör Füzyonu: Çarpışma, voltaj ve konum verilerinin birleştirilmesi.
Debounce & Noise Reduction: Donanımsal parazitlerin yazılımsal filtreler ile temizlenmesi.
