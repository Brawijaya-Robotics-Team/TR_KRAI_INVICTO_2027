// Library: "PS3 Controller Host" oleh Jeffrey van Pernis (versi asli, bukan fork)
// Install lewat Library Manager. Disarankan board package ESP32 versi 2.0.x.
#include <Ps3Controller.h>
#include <Arduino.h>

// MAC address yang tersimpan di stik PS3 (diatur lewat SixaxisPairTool).
// Library asli mengubah MAC Bluetooth ESP32 menjadi alamat ini, jadi harus sama dengan stik.
const char* PS3_MAC = "68:09:47:19:85:ae";
bool ledSudahDiatur = false;
//#include <ESP32Servo.h>
int maju, mundur, kiri, kanan, l1, r1, l2, r2, l3, r3;
int kotak, bulat, silang, segitiga,selects,starts;
int dikirim,VX,VY;
/// Start 
String namanya;

void notify()
{
    if(Ps3.event.button_down.up)           maju = 1;
    if(Ps3.event.button_up.up)             maju = 0;

    if(Ps3.event.button_down.down)         mundur = 1; 
    if(Ps3.event.button_up.down)           mundur = 0;

    if(Ps3.event.button_down.left)         kiri = 1;
    if(Ps3.event.button_up.left)           kiri = 0;

    if(Ps3.event.button_down.right)        kanan = 1;
    if(Ps3.event.button_up.right)          kanan = 0;

    if(Ps3.event.button_down.l1)           l1 = 1;
    if(Ps3.event.button_up.l1)             l1 = 0;

    if(Ps3.event.button_down.r1)           r1 = 1;
    if(Ps3.event.button_up.r1)             r1 = 0;

    if(Ps3.event.button_down.l2)           l2 = 1;
    if(Ps3.event.button_up.l2)             l2 = 0;

    if(Ps3.event.button_down.r2)           r2 = 1;
    if(Ps3.event.button_up.r2)             r2 = 0;

    if(Ps3.event.button_down.triangle)     segitiga = 1;
    if(Ps3.event.button_up.triangle)       segitiga = 0;

    if(Ps3.event.button_down.circle)       bulat = 1;
    if(Ps3.event.button_up.circle)         bulat = 0;

    if(Ps3.event.button_down.cross)        silang = 1;
    if(Ps3.event.button_up.cross)          silang = 0;
        
    if(Ps3.event.button_down.square)       kotak = 1;
    if(Ps3.event.button_up.square)         kotak = 0;

    if(Ps3.event.button_down.l3)           l3 = 1;
    if(Ps3.event.button_up.l3)             l3 = 0;

    if(Ps3.event.button_down.r3)           r3 = 1;
    if(Ps3.event.button_up.r3)             r3 = 0;

    if(Ps3.event.button_down.select)      selects = 1;
    if(Ps3.event.button_up.select)        selects = 0;

    if(Ps3.event.button_down.start)       starts = 1;
    if(Ps3.event.button_up.start)         starts = 0;
}

void setup()
{
    Serial.begin(115200);//cek data di laptop
    Serial2.begin(38400, SERIAL_8N1, 16, 17);//buat kirim data, - > 16 , 17 itu pin rx tx UART2
    // Serial2.begin(38400, SERIAL_8N1, 3, 1);//buat kirim data, - > 3 , 1 itu pin rx tx UART1
    Ps3.attach(notify);
    // Ps3.begin("0a:1b:2c:3d:4e:5f");     //20
    // Ps3.begin("00:11:22:33:44:55");     //20
//    Ps3.begin("00:1a:7d:da:71:10");   //21 - Stick Putih
    Ps3.begin(PS3_MAC);
    // Ps3.begin("0f:1e:2d:3c:4b:5a"); // Stick Abu2
    Serial.println("Ready.");
    
}

void loop() {
  // put your main code here, to run repeatedly:
  if(!Ps3.isConnected()) ledSudahDiatur = false;
  else if(!ledSudahDiatur){
    Ps3.setPlayer(1);
    ledSudahDiatur = true;
  }

  if(!Ps3.isConnected())
   return;
  // ------------------------------------------------------------------------------------------
  else if (r1==1){
    namanya = "r1(5)";
    dikirim = 5;
  } 
  else if (l1==1){
    namanya = "l1(6)";
    dikirim = 6; 
  } 
  // ------------------------------------------------------------------------------------------
  else if (maju==1){
    namanya = "maju(1)"; 
//    Serial2.write(1);
    dikirim = 1;
  }
  else if (kanan==1){
    namanya = "kanan(2)";
//    Serial2.write(2);
    dikirim = 2;
  }
  else if (mundur==1){
    namanya = "mundur(3)";
//    Serial2.write(3);
    dikirim = 3;
  }
  else if (kiri==1){
    namanya = "kiri(4)";
//    Serial2.write(4);
    dikirim = 4;
  }  
    else 
    {
        namanya = "nothing(0)";
        dikirim = 0;
    }
  //Serial.println('*'+nama+','+strSuhu+','+strKelembapan+','+strJarak+'#');
  Serial.println(namanya);
  Serial2.write(dikirim);
  //total kombinasi sekarang = 66       22/05/23

}
