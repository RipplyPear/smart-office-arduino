//includerea bibliotecilor necesare
#include <IRremote.h> 
#include <dht11.h>
#include <Wire.h>
#include <DS3231.h>
#include <LiquidCrystal_I2C.h>

//definirea pinilor utilizati
#define trigPin 12 
#define echoPin 13
#define buzzer 10
#define row 11
#define receivePin 2
#define dht 3

//declarari

dht11 DHT11; //declararea variabilei necesare senzorului DHT11
DS3231  rtc(SDA, SCL); //declararea modulului de timp DS3231 cu pinii aferenti
Time  t; //declarea unei structuri ce memoreaza date referitoare la ora si data

//declararea encranului LCD cu precizarea dimensiunilor de 20x4
LiquidCrystal_I2C lcd(0x27,20,4); 

//declararea a diverse variabile intregi folosite in program
int hr, minutes, minutes1, SettingStopped, AlarmState=0, AutomationState=0, AlarmDone; 

void setup() //codul care ruleaza o singura data
{
  Serial.begin (9600); //initializarea printarii seriale

  //setarea modului pinilor (a modulelor)
  pinMode(trigPin, OUTPUT); 
  pinMode(echoPin, INPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(row, OUTPUT);
  
  IrReceiver.begin(receivePin); //initializarea citirii prin senzorul infrarosu
  lcd.begin(); //initializarea ecranului LCD
  lcd.clear(); //stergerea ecranului
  rtc.begin(); //initializarea modulului ceas
}

//subprograme

float Distance() //senzorul ultrasonic
{
  float duration, distance;
  digitalWrite(trigPin, LOW); 
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH); //se trimite un impuls ultrasonic 
  delayMicroseconds(10);       //timp de 10 microsecunde
  digitalWrite(trigPin, LOW);
  
  duration = pulseIn(echoPin, HIGH);  //se masoara si memoreaza durata dintre trimiterea impulsului 
                                      //si intalnirea unei suprafete de catre acesta
  distance = (duration/2) * 0.0344;   //se realizeaza conversia in distanta
  return distance; //se returneaza distanta in cemntimetri(cm)
}

char Receiver() //senzorul IR
{
   char s;
   
   //se realizeaza conversia din codul comenzii in butonul apasat de pe telecomanda
   switch (IrReceiver.decodedIRData.command) 
   {
      case 0x45: s='1'; break; //1
      case 0x46: s='2'; break; //2
      case 0x47: s='3'; break; //3
      case 0x44: s='4'; break; //4
      case 0x40: s='5'; break; //5
      case 0x43: s='6'; break; //6
      case 0x7:  s='7'; break; //7
      case 0x15: s='8'; break; //8
      case 0x9:  s='9'; break; //9
      case 0x16: s='*'; break; //*
      case 0x19: s='0'; break; //0
      case 0xD:  s='#'; break; //#
      case 0x18: s='U'; break; //UP
      case 0x8:  s='L'; break; //LEFT
      case 0x1C: s='O'; break; //OK
      case 0x5A: s='R'; break; //RIGHT
      case 0x52: s='D'; break; //DOWN
      default:   s='E'; break; //pentru eroare
   }
    IrReceiver.resume(); //se reia citirea semnalelor infrarosii
    return s; //se returneaza caracterul corespunzator butonului apasat
}

int Light() //senzorul LDR
{
  //se returneaza valoarea citita de catre pinul A0 la care este conectat senzorul de lumina
  return analogRead(A0); 
}

int Humidity() //senzorul DHT11-umiditate
{
  int humid=DHT11.read(dht); //se realizeaza citirea
  return (float)DHT11.humidity; //se returneaza valoarea umiditatii
}

int Temperature() //senzorul DHT11-temperatura
{
  int temp=DHT11.read(dht); //se realizeaza citirea
  return (float)DHT11.temperature; //se returneaza valoarea temperaturii
}

int Hour() //senzorul DS3231
{
  t=rtc.getTime(); //se actualizeaza valorile structurii t
  return t.hour; //se returneaza valoarea orei curente
}

int Minutes() //senzorul DS3231
{
  t=rtc.getTime(); //se actualizeaza valorile structurii t
  return t.min; //se returneaza valoarea minutului curent
}

int Seconds() //senzorul DS3231
{
  t=rtc.getTime(); //se actualizeaza valorile structurii t
  return t.sec; //se returneaza valoarea secundei curente
}

void PrintHM() //modulul LCD I2C
{
  //lcd.clear();
  //se afiseaza pe primul rand afisarea textului "Set Alarm"
  lcd.setCursor(5,1);
  lcd.print("Set Alarm"); 
  //se afiseaza pe al doilea rand ora si minutul la care utilizatorul pune alarma
  lcd.setCursor(7,2);
  if(hr<10)          //daca ora nu este formata din doua cifre
    lcd.print("0");  //se adauga un 0 in fata ei
  lcd.print(hr);
  lcd.print(":");
  if(minutes<10)    //daca minutul nu este format din doua cifre
    lcd.print("0"); //se adauga un 0 in fata lui
  lcd.print(minutes);
}

void SetAlarm() // setarea alarmei
{
    //atribuirea valorilor nule variabilelor pentru ora si minutul alarmei
    //hr=0; minutes=0; 
    do{
    PrintHM(); // se afiseaza ora si minutul alarmei la fiecare modificare
    if(IrReceiver.decode())//se primeste comanda prin senzorul infrarosu
      switch(Receiver())
      {
       /* UP pentru a incrementa ora
          DOWN pentru a decrementa ora
          LEFT pentru a incrementa minutul
          RIGHT pentru a decrementa minutul 
          OK pentru a confirma alarma */
       //se afiseaza constant ora si minutul alarmei pana la setarea ei
        case 'U': {hr++; if(hr>23)hr=0; PrintHM(); delay(200); break;}
        case 'D': {hr--; if(hr<0)hr=23; PrintHM(); delay(200); break;}
        case 'R': {minutes++; if(minutes>59)minutes=0; PrintHM(); delay(200); break;}
        case 'L': {minutes--; if(minutes<0)minutes=59; PrintHM(); delay(200); break;}
        case 'O': {SettingStopped=1; delay(200); break;}
      }
    }while(SettingStopped==0);//se opreste setarea alarmei cand a fost apasat butonul OK
}

void LightON() //aprinderea celor trei randuri de LED-uri
{
  digitalWrite(row, HIGH);
}

void LightOFF() //stingerea celor trei randuri de LED-uri
{
  digitalWrite(row, LOW); 
}

void loop() //codul care cicleaza de la pornirea si pana la oprirea manuala a robotului
{
  lcd.setCursor(4,1);
  lcd.print("Smart Office"); //cata vreme nu se primeste o alta comanda
  lcd.setCursor(2,2);        //se afiseaza un mesaj default
  lcd.print("Ready to help :)");
  delay(1000);
  
  if(IrReceiver.decode()) //se primeste comanda 
   switch(Receiver()) //se interpreteaza comenzile
   {case '1': //Data si ora
    {
      lcd.clear();
      lcd.setCursor(3,0);
      lcd.print("Date and time");
      //se afiseaza ora
      lcd.setCursor(7,1);
      if(t.hour<10)
        lcd.print("0");
      lcd.print(t.hour);
      lcd.print(":");
      if(t.min<10)
        lcd.print("0");
      lcd.print(t.min);
      //se afiseaza data
      lcd.setCursor(5,2);
      t=rtc.getTime();
      if(t.date<10)
        lcd.print("0");
      lcd.print(t.date);
      lcd.print(".");
      if(t.mon<10)
        lcd.print("0");
      lcd.print(t.mon);
      lcd.print(".");
      lcd.print(t.year);
      //se afiseaza ziua saptamanii
      lcd.setCursor(5,3);
      lcd.print(rtc.getDOWStr());
      delay(2000);
      lcd.clear();
      break;
      }
    case '2': { 
      //se opreste alarma si se afiseaza 
      //un mesaj corespunzator
      AlarmState=0;
      lcd.clear();
      lcd.setCursor(7,1);
      lcd.print("ALARM");
      lcd.setCursor(8,2);
      lcd.print("OFF");
      delay(1000);
      lcd.clear();
      break;
    }
    case '3':{ 
      //se porneste alarma si se afiseaza 
      //un mesaj corespunzator 
      //precum si ora si minutul alarmei
      AlarmState=1;
      lcd.clear();
      lcd.setCursor(6,1);
      lcd.print("ALARM ON");
      lcd.setCursor(7,2);
      if(hr<10)
        lcd.print("0");
      lcd.print(hr);
      lcd.print(":");
      if(minutes<10)
        lcd.print("0");
      lcd.print(minutes);
      delay(1000);
      lcd.clear();
      break;
    }
    case '4': //Lumina
    { 
      lcd.clear();
      //se afiseaza luminozitatea curenta
      lcd.setCursor(2,0);
      lcd.print("Light = ");
      lcd.print(Light());
      lcd.print(" lux");
      //se afiseaza si un mesaj cum ca aceasta este...
      lcd.setCursor(6,2);
      lcd.print("Light is");
      if(Light()>=550)
        { 
          lcd.setCursor(5,3);
          lcd.print("too bright"); //...prea puternica
        } 
      else if(Light()<=250)
        { 
          lcd.setCursor(6,3);
          lcd.print("too dim"); //...prea slaba
        } 
      else
        { 
          lcd.setCursor(5,3);
          lcd.print("just fine"); //...in regula
        } 
      delay(2000);
      lcd.clear();
      break;
      }
    
    case '5':{
      if(AutomationState==0) //se aprinde lumina, daca automatizarea e oprita
        { 
          LightON();
          lcd.clear();
          lcd.setCursor(6,1);
          lcd.print("LEDs ON");
          delay(1000);
          lcd.clear(); 
        }
      else
      { 
        lcd.clear();
        lcd.setCursor(3,1);
        lcd.print("Can't perform"); //altfel, se afiseaza un mesaj corespunzator
        lcd.setCursor(2,2);
        lcd.print("Automation is on");
        delay(1000);
        lcd.clear();
      }
      break;
    }
    case '6':{
      if(AutomationState==0) //se stinge lumina, daca automatizarea e oprita
        {
          LightOFF();
          lcd.clear();
          lcd.setCursor(6,1);
          lcd.print("LEDs OFF");
          delay(1000);
          lcd.clear();
        }
      else
      {
        lcd.clear();
        lcd.setCursor(5,1);
        lcd.setCursor(3,1);
        lcd.print("Can't perform"); //altfel, se afiseaza un mesaj corespunzator
        lcd.setCursor(2,2);
        lcd.print("Automation is on");
        delay(1000);
        lcd.clear();
      }
      break;
    }
    case '7': //Temperatura
    {
      lcd.clear();
      //se afiseaza temperatura curenta
      lcd.setCursor(1, 0);
      lcd.print("Temperature = ");
      lcd.print(Temperature());
      lcd.print("C");
      //se afiseaza si un mesaj cum ca aceasta este...
      lcd.setCursor(4,2);
      lcd.print("Temperature");
      if(Temperature()>=23)
        {
          lcd.setCursor(4,3);
          lcd.print("is too high"); //...prea crescuta
        }
      else if(Temperature()<=19)
        {
          lcd.setCursor(5,3);
          lcd.print("is too low"); //...prea scazuta
        }
      else
        {
          lcd.setCursor(4,3);
          lcd.print("is just fine"); //...in regula
        }
      delay(2000);
      lcd.clear();
      break;
      }
    case '8': //Umiditate
    { 
      lcd.clear();
      //se afiseaza umiditatea curenta
      lcd.setCursor(3,0);
      lcd.print("Humidity = ");
      lcd.print(Humidity());
      lcd.print("%");
      //se afiseaza si un mesaj cum ca aceasta este...
      lcd.setCursor(4,2);
      lcd.print("Humidity is");
      if(Humidity()>=55)
        {
          lcd.setCursor(6,3);
          lcd.print("too high"); //...prea crescuta
        }
      else if(Humidity()<=25)
        {
          lcd.setCursor(6,3);
          lcd.print("too low"); //...prea scazuta
        }
      else
        {
          lcd.setCursor(5,3);
          lcd.print("just fine"); //...in regula
        }
      delay(2000);
      lcd.clear();
      break;
      }
    case '*':{ //se porneste automatizarea si se afiseaza un mesaj corespunzator
      AutomationState=1;
      lcd.clear();
      lcd.setCursor(5,1);
      lcd.print("AUTOMATION");
      lcd.setCursor(5,2);
      lcd.print("TURNED ON");
      delay(1000);
      lcd.clear();
      break;    
     }
    case '#':{ //se opreste automatizarea si se afiseaza un mesaj corespunzator
      AutomationState=0;
      lcd.clear();
      lcd.setCursor(5,1);
      lcd.print("AUTOMATION");
      lcd.setCursor(5,2);
      lcd.print("TURNED OFF");
      delay(1000);
      lcd.clear();
      break;    
     }
    case 'O':{ //incepe setarea alarmei
      SettingStopped=0; 
      AlarmState=1;
      AlarmDone=0; 
      lcd.clear();
      PrintHM();
      delay(100); 
      SetAlarm();
      delay(1000);
      lcd.clear();
      break;
    }
  }
  
  if(AutomationState==1) //daca automatizarea e pornita
   { 
   if(Minutes()%10==0) //se afiseaza odata la 10 minute
                       // cand minutul este multiplu de 10
    {
      if(Light()<=250) //daca lumina este prea slaba
      {
            lcd.clear();
            lcd.setCursor(3,1);
            lcd.print("Light too dim"); //se afiseza un avertisment
            lcd.setCursor(2,2);
            lcd.print("Turning on LEDs"); //se anunta
            LightON();                    //si se aprind luminile
            delay(2000);
            lcd.clear();
      }
    else //altfel
      {
        LightOFF(); //se opresc luminile
        if(Light()>=550) //daca lumina este prea puternica
        {
          lcd.clear();
          lcd.setCursor(2,1);
          lcd.print("Light too bright"); //se afiseza un avertisment
          lcd.setCursor(2,2);
          lcd.print("Turn off lights"); //se recomanda stingerea 
                                        //unor lumini utilizatorului
          delay(2000);
          lcd.clear();
        }
      }
    }
   if(Minutes()%10==1)//se afiseaza odata la 10 minute
                       // cand minutul este multiplu de 10 + 1
   { 
    if(Humidity()<=25) //daca umiditatea este prea scazuta
      {
            lcd.clear();
            lcd.setCursor(6,1);
            lcd.print("Humidity"); //se afiseza un avertisment
            lcd.setCursor(6,2);
            lcd.print("Too low");
            delay(2000);
            lcd.clear();
      }
    else if(Humidity()>=55) //daca umiditatea este prea crescuta
      {
          lcd.clear();
          lcd.setCursor(6,1);
          lcd.print("Humidity"); //se afiseza un avertisment
          lcd.setCursor(6,2);
          lcd.print("Too high");
          delay(2000);
          lcd.clear();
      }
   }
   if(Minutes()%10==2)//se afiseaza odata la 10 minute
                       // cand minutul este multiplu de 10 + 2
    {
    if(Temperature()>=23) //daca temperatura este prea crescuta
      {
            lcd.clear();
            lcd.setCursor(3,1);
            lcd.print("Temp. too high"); //se afiseza un avertisment
            lcd.setCursor(4,2);
            lcd.print("Open a window");  //se recomanda deschiderea 
                                         //unui geam
            delay(2000);
            lcd.clear();
      }
    else //altfel
    {
      if(Temperature()<=19) //daca temperatura este prea scazuta
      {
          lcd.clear();
          lcd.setCursor(3,1);
          lcd.print("Temp. too low"); //se afiseza un avertisment
          lcd.setCursor(2,2);
          lcd.print("Turn heating on"); //se recomanda stingerea 
                                        //pornirea incalzirii
          delay(2000);
          lcd.clear();
      } 
     }
    }
  }
  //daca alarma este pornita, aceasta nu a sunat deja 
  //si ora si minutul coincid cu cele ale alarmei
    if(AlarmState==1 && AlarmDone==0 && Hour()==hr 
&& Minutes()==minutes && (Seconds()>=0 && Seconds()<=5)) 
    {
      minutes1=minutes;
      if(minutes1==60)
        minutes1=0;
      int i;
      //se activeaza si dezactiveaza modulul buzzer de 5 ori
      for(i=1; i<=5 && AlarmDone==0; i++) 
      {
        if(Distance()<20) //daca distanta este mai mica de 20 cm
          {AlarmDone=1; i=6;}  //se opreste alarma
        tone(buzzer, 1000);
        if(Distance()<20)
          {AlarmDone=1; i=6;}
        delay(1000);
        if(Distance()<20)
          {AlarmDone=1; i=6;}
        noTone(buzzer);
        if(Distance()<20)
          {AlarmDone=1; i=6;}
        delay(1000);
        if(Distance()<20)
          {AlarmDone=1; i=6;}
      }
      AlarmDone=1;
  //la oprirea alarmei, se afiseaza un mesaj corespunzator
      lcd.clear();
      lcd.setCursor(7,1);
      lcd.print("ALARM");
      lcd.setCursor(6,2);
      lcd.print("STOPPED");
      delay(2000); lcd.clear();
    }
    //la trecerea unui minut de la ora alarmei
    //aceasta se reseteaza
    if(Minutes()==minutes1)
      {
        AlarmDone=0; minutes1=-1;
      }
}
