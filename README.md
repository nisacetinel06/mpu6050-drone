# MPU6050 ile Drone Simülasyonu

Breadboard üzerindeki MPU6050 sensörünü eğerek tarayıcıdaki drone'u uçurabileceğin küçük bir proje. Arduino açıları hesaplayıp USB üzerinden gönderir, web sayfası da drone'u buna göre hareket ettirir.

## Dosyalar

| Dosya | İçerik |
|---|---|
| `mpu_drone.ino` | Sensörü okuyan Arduino kodu |
| `drone.html` | Tarayıcıda çalışan 3B drone simülasyonu |
| `MPU6050 drone kontrolü Arduino kodu.pdf` | Bağlantılar ve kodun PDF hali |

## Gerekenler

- Arduino Uno
- MPU6050 sensörü, breadboard ve jumper kablolar
- Arduino IDE (ek kütüphane gerekmez)
- Chrome veya Edge (bilgisayarda)

## Bağlantılar

| MPU6050 | Arduino Uno |
|---|---|
| VCC | 5V |
| GND | GND |
| SCL | A5 |
| SDA | A4 |

## Kurulum

1. `mpu_drone.ino` dosyasını Arduino IDE ile açıp karta yükle.
2. Serial Monitor açıksa kapat (port aynı anda tek programda kullanılabilir).
3. `drone.html` dosyasını Chrome veya Edge ile aç.
4. **Arduino'ya bağlan** düğmesine basıp portu seç.
5. Kalibrasyon bitene kadar breadboard'u sabit tut.

Arduino olmadan da ok tuşlarıyla deneyebilirsin.

## Kontroller

- **Ortala:** Sensörün o anki konumunu sıfır kabul eder ve drone'u kalkış pistine döndürür.
- **Sağ-sol ters / İleri-geri ters:** Hareket yönünü çevirir.
- **Eksenleri değiştir:** Sensör yan duruyorsa iki ekseni takas eder.

## Nasıl çalışır?

- Arduino, ivmeölçer ve jiroskop verilerini tamamlayıcı filtreyle birleştirip roll ve pitch açılarını hesaplar. Yaw yalnızca jiroskoptan bulunduğu için zamanla kayabilir.
- Açılar saniyede yaklaşık 50 kez `roll,pitch,yaw` biçiminde 115200 baud hızında gönderilir.
- Web sayfası bu verileri Web Serial API ile okur.

## Sorun giderme

- **MPU6050 bulunamadı:** Kablo bağlantılarını kontrol et.
- **Port açılamadı:** Serial Monitor'ü ve portu kullanan diğer programları kapat.
