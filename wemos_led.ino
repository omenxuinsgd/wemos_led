     // Menentukan pin untuk 3 LED
int led1 = D1;  // GPIO5
int led2 = D2;  // GPIO4
int led3 = D3;  // GPIO0

void setup() {
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
  
  matikanSemua();

  Serial.begin(115200);
  // Mempersingkat timeout serial agar responsif jika ada data menggantung
  Serial.setTimeout(50); 
  delay(1000);
  
  Serial.println("\n--- WEMOS READY (BUFFER FIXED) ---");
}

void loop() {
  if (Serial.available() > 0) {
    // Membaca baris data sampai menyentuh karakter pindah baris
    String input = Serial.readStringUntil('\n');
    input.trim(); // Membersihkan spasi gaib atau \r

    if (input.length() == 0) return; // Jika kosong, abaikan

    // --- KATEGORI 1: KONTROL KELOMPOK (1 Huruf) ---
    if (input.length() == 1) {
      char perintah = input.charAt(0);
      
      switch (perintah) {
        case 'A': case 'a':
          nyalakanSemua();
          Serial.println("-> Perintah: Semua LED Menyala");
          break;
          
        case 'B': case 'b':
          matikanSemua();
          Serial.println("-> Perintah: Semua LED Mati");
          break;
          
        case 'C': case 'c':
          digitalWrite(led1, HIGH);
          digitalWrite(led2, HIGH);
          digitalWrite(led3, LOW);
          Serial.println("-> Perintah: LED 1 & 2 Nyala, LED 3 Mati");
          break;
          
        case 'D': case 'd':
          digitalWrite(led1, LOW);
          digitalWrite(led2, LOW);
          digitalWrite(led3, HIGH);
          Serial.println("-> Perintah: LED 1 & 2 Mati, LED 3 Nyala");
          break;
          
        default:
          Serial.println("-> Perintah huruf tidak dikenal!");
          break;
      }
    }
    
    // --- KATEGORI 2: KONTROL MANDIRI (2 Angka) ---
    else if (input.length() == 2) {
      char nomorLed = input.charAt(0);
      char statusLed = input.charAt(1);
      
      int targetPin = 0;
      String namaLed = "";
      
      if (nomorLed == '1') { targetPin = led1; namaLed = "LED 1"; }
      else if (nomorLed == '2') { targetPin = led2; namaLed = "LED 2"; }
      else if (nomorLed == '3') { targetPin = led3; namaLed = "LED 3"; }
      
      if (targetPin != 0) {
        if (statusLed == '1') {
          digitalWrite(targetPin, HIGH);
          Serial.println("-> Perintah: " + namaLed + " NYALA");
        } 
        else if (statusLed == '0') {
          digitalWrite(targetPin, LOW);
          Serial.println("-> Perintah: " + namaLed + " MATI");
        } else {
          Serial.println("-> Status salah (Gunakan 1/0)!");
        }
      } else {
        Serial.println("-> Nomor LED salah!");
      }
    }
  }
}

void nyalakanSemua() {
  digitalWrite(led1, HIGH);
  digitalWrite(led2, HIGH);
  digitalWrite(led3, HIGH);
}

void matikanSemua() {
  digitalWrite(led1, LOW);
  digitalWrite(led2, LOW);
  digitalWrite(led3, LOW);
}