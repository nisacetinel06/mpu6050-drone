#include <Wire.h>

const byte MPU = 0x68;
float ax, ay, az, gx, gy, gz;
float hx = 0, hy = 0, hz = 0;          // jiroskop hatası
float roll = 0, pitch = 0, yaw = 0;
unsigned long onceki, sonYazma = 0;

void yaz(byte adres, byte deger) {
  Wire.beginTransmission(MPU);
  Wire.write(adres);
  Wire.write(deger);
  Wire.endTransmission();
}

int16_t oku16() {
  byte ust = Wire.read();
  byte alt = Wire.read();
  return (int16_t)((ust << 8) | alt);
}

bool mpuOku() {
  Wire.beginTransmission(MPU);
  Wire.write(0x3B);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom(MPU, (byte)14) != 14) return false;
  ax = oku16() / 16384.0;
  ay = oku16() / 16384.0;
  az = oku16() / 16384.0;
  oku16();                             // sıcaklık, kullanılmıyor
  gx = oku16() / 131.0 - hx;
  gy = oku16() / 131.0 - hy;
  gz = oku16() / 131.0 - hz;
  return true;
}

float ivmeRoll()  { return atan2(ay, az) * RAD_TO_DEG; }
float ivmePitch() { return atan2(-ax, sqrt(ay * ay + az * az)) * RAD_TO_DEG; }

void setup() {
  Serial.begin(115200);
  Wire.begin();

  Wire.beginTransmission(MPU);
  while (Wire.endTransmission() != 0) {
    Serial.println("MPU_YOK");         // kabloları kontrol et
    delay(1000);
    Wire.beginTransmission(MPU);
  }

  yaz(0x6B, 0x01);                     // sensörü uyandır
  yaz(0x1A, 0x03);                     // titreşim filtresi
  yaz(0x1B, 0x00);                     // jiroskop ±250 derece/sn
  yaz(0x1C, 0x00);                     // ivme ±2g
  delay(300);

  // Kalibrasyon: bu sırada breadboard sabit dursun
  float tx = 0, ty = 0, tz = 0;
  int n = 0;
  while (n < 400) {
    if (mpuOku()) { tx += gx; ty += gy; tz += gz; n++; }
    delay(3);
  }
  hx = tx / n;  hy = ty / n;  hz = tz / n;

  mpuOku();
  roll = ivmeRoll();
  pitch = ivmePitch();
  onceki = micros();
}

void loop() {
  unsigned long simdi = micros();
  if (simdi - onceki < 5000) return;
  float dt = (simdi - onceki) / 1000000.0;
  onceki = simdi;
  if (!mpuOku()) return;

  roll  = 0.98 * (roll  + gx * dt) + 0.02 * ivmeRoll();
  pitch = 0.98 * (pitch + gy * dt) + 0.02 * ivmePitch();
  if (fabs(gz) > 1.0) yaw += gz * dt;

  if (millis() - sonYazma >= 20) {
    sonYazma = millis();
    Serial.print(roll, 1);   Serial.print(',');
    Serial.print(pitch, 1);  Serial.print(',');
    Serial.println(yaw, 1);
  }
}
