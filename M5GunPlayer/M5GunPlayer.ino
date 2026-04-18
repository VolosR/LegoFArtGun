#include <M5Cardputer.h>
#include "shot.h"
#include "chicken.h"
#include "fart.h"
#include "fart1.h"
#include "fart2.h"
#include "fart3.h"
#include "fart4.h"
#include "mu.h"
#include "frames.h"

static LGFX_Sprite spr(&M5Cardputer.Display);
#define butA 1
#define butB 0

bool deb=0;
int deb2=0;
int chosen=0;
int farts=0;
int volume=200;
int ammo=6;
String modes[4]={"FART","CHICKEN","COW","GUN SHOT"};

void draw()
{
  spr.fillSprite(BLACK);
  spr.setTextColor(GREEN, BLACK);
 spr.drawLine(0,34,240,34,GREEN);
   spr.drawString("FART  COUNTER", 8, 6, 4);
    spr.drawString(String(farts), 8, 42, 7);
    spr.drawString("HISCORE: 2456 farts in day", 8, 115, 2);
    spr.drawString(modes[chosen], 170, 100);
    spr.drawString("VOLUME: "+String(volume), 8, 100, 2);
    
    spr.fillRect(170,40,60,20,GREEN);
    spr.drawRect(170,68,60,24,GREEN);
    spr.setTextColor(BLACK,GREEN);
    spr.drawString("AMMO:", 180, 42, 2);

    for(int i=0;i<ammo;i++)
    spr.fillRect(177+(i*8),72,5,16,GREEN);

  spr.pushSprite(0, 0);
}

void setup()
{
   auto cfg = M5.config();
  M5Cardputer.begin(cfg);

  pinMode(butA,INPUT_PULLUP);
  pinMode(butB,INPUT_PULLUP);

  //M5Cardputer.Display.setRotation(1);
  M5Cardputer.Display.fillScreen(BLUE);
  M5Cardputer.Display.setBrightness(40);

  // Speaker init
  M5Cardputer.Speaker.begin();
  M5Cardputer.Speaker.setVolume(volume);     // 0–255

  // Sprite init
  spr.setColorDepth(16);
  spr.createSprite(M5Cardputer.Display.width(), M5Cardputer.Display.height());
  spr.setSwapBytes(true);
  spr.fillSprite(BLACK);
}

void fartNow()
{
  if (M5Cardputer.Speaker.isPlaying())
    M5Cardputer.Speaker.stop();
    deb=1;
    farts++;
    ammo--;
    if(ammo<1)
    ammo=6;

      if(chosen==3)
        M5Cardputer.Speaker.playRaw((const int16_t*)shot,sizeof(shot)/2,16000,false);
      if(chosen==1)
        M5Cardputer.Speaker.playRaw((const int16_t*)chicken,sizeof(chicken)/2,16000,false);
       if(chosen==2)
          M5Cardputer.Speaker.playRaw((const int16_t*)mu,sizeof(mu)/2,16000,false);
      if(chosen==0)
        {
          int c=random(0,7);
          if(c==0 || c==4 || c==5)
          M5Cardputer.Speaker.playRaw((const int16_t*)fart,sizeof(fart)/2,16000,false);
             if(c==1)
          M5Cardputer.Speaker.playRaw((const int16_t*)fart1,sizeof(fart1)/2,16000,false);
               if(c==2)
          M5Cardputer.Speaker.playRaw((const int16_t*)fart2,sizeof(fart2)/2,16000,false);
               if(c==3)
          M5Cardputer.Speaker.playRaw((const int16_t*)fart3,sizeof(fart3)/2,16000,false);
              if(c==6)
          M5Cardputer.Speaker.playRaw((const int16_t*)fart4,sizeof(fart4)/2,16000,false);
        }
}


void loop()
{
  M5Cardputer.update();
     
     if (M5Cardputer.Keyboard.isChange()) {
       
       if (M5Cardputer.Keyboard.isKeyPressed('v')) {
          volume=volume+50;
          if(volume>250)
          volume=50;
         M5Cardputer.Speaker.setVolume(volume); 
        }

          if (M5Cardputer.Keyboard.isKeyPressed(' ')) {
         fartNow();
        }

     }


  if(digitalRead(butA)==0)
  {
    if(deb==0)
    { 
    deb=1;
    fartNow();
    }
  }else deb=0;




    if(digitalRead(butB)==0)
  {
    if(deb2==0)
    {
       chosen++;
       if(chosen>3)
       chosen=0;
       deb2=1;
     
    }
  }else deb2=0;


  

  draw();
}
