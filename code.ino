//Grupo: Antônio Henrique e Pedro Soster
// O projeto é um jogo onde aparecem circulos vermelhos. O jogador acumula pontos ao clicar neles
// Ao atingir 50 pontos, o jogo acaba e o jogador ganha
// Obs: Se passar 10 segundos sem clicar, perde.




#include <MCUFRIEND_kbv.h>
MCUFRIEND_kbv tft;


#include <TouchScreen.h>
//declaraçao de pinos de cada camada
int XP = 7, YP = A2, XM = A1, YM = 6;


#define MINPRESSURE 100 /**< Pressão mínima para registar um toque válido. */
#define MAXPRESSURE 1000 /**< Pressão máxima permitida para um toque válido. */


//circle spawn logic variables
int X, Y;
int rY = 0;
int rX = 0;
int prX = rX;
int prY = rY;
long dX = 0;
long dY = 0;
unsigned long lastCount = 0;
unsigned long touchCount = 0;
int score = 0;
int circleCount = 0;
bool circleActive = false;
bool gameOver = false;
bool gameWon = false;




const int 
TS_LEFT=201, 
TS_RT=890, 
TS_TOP=173, 
TS_BOT=881; // valores de calibração (presets sla)




//função que lê o ID da tela
uint16_t readID(void) {
    uint16_t ID = tft.readID();
    if (ID == 0xD3D3) ID = 0x9486;
    return ID;
}




//declaração da tela por meio da localização dos fins e começos de cada camada, junto da resistencia em ohms da tela como um todo
TouchScreen ts(XP, YP, XM, YM, 300);




// Conjunto de dados contendo localizaçao e pressao do toque
TSPoint tp;




void readResistiveTouch(void)
{
    tp = ts.getPoint();
    pinMode(YP, OUTPUT);      //restore shared pins
    pinMode(XM, OUTPUT);
}




void gameStart(void)
{
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.fillScreen(TFT_BLACK);
  tft.setTextSize(2);
  tft.println("50 circulos na tela = vitoria.");
  delay(2000);
  tft.println("O jogo comeca em...");
  delay(1000);
  tft.setCursor(100, 150);
  tft.println("3");
  delay(1000);
  tft.setCursor(100, 150);
  tft.setTextSize(3);
  tft.println("2");
  delay(1000);
  tft.setCursor(100, 150);
  tft.setTextSize(5);
  tft.println("1");
  tft.setCursor(0, 0);
  tft.fillScreen(TFT_BLUE);
  tft.setTextSize(2);
  delay(1000);
}


void gameLose(void){
  gameOver = true;
  tft.fillScreen(TFT_BLACK);
  tft.setTextSize(3);
  tft.setTextColor(TFT_RED, TFT_BLACK);
  tft.setCursor(15, 100);
  tft.println("VOCE PERDEU.");
  tft.setTextSize(2);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setCursor(0, 150);
  tft.print("Plmds de deus cara. ");
  tft.setCursor(40, 180);
  tft.print(":/");
}


void endGame() {
  gameOver = true;
  gameWon = true;
  tft.fillScreen(TFT_BLACK);
  tft.setTextSize(3);
  tft.setTextColor(TFT_GREEN, TFT_BLACK);
  tft.setCursor(15, 100);
  tft.println("VOCE VENCEU!");
  tft.setTextSize(2);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setCursor(40, 150);
  tft.print("Pontuacao: ");
  tft.println(score);
  tft.setCursor(40, 180);
  tft.print(":)");
}












bool touched(){
  
  TSPoint p = ts.getPoint();




  pinMode(YP, OUTPUT);      // restaura pinos partilhados
  pinMode(XM, OUTPUT);
  digitalWrite(YP, HIGH);   // por causa dos pinos de controlo do TFT
  digitalWrite(XM, HIGH);




  bool pressed = (p.z > MINPRESSURE && p.z < MAXPRESSURE); //valida o toque
    
  if (pressed) {
      X = map(p.x, TS_LEFT, TS_RT, 0, tft.width());
      Y = map(p.y, TS_TOP, TS_BOT, 0, tft.height());
  }
    
  return pressed;
}

void setup() {
  
  uint16_t ID = readID();




  Serial.begin(9600);
  
  tft.begin(ID);
  gameStart();




  randomSeed(analogRead(A8));
}








void loop() {
  // put your main code here, to run repeatedly:
  if (gameOver == false){
  bool press = touched();




 
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
        tft.setCursor(15, 10);
        tft.print("Pontuacao: ");
        tft.print(score);
  
  
        
  if(score >= 50){
    tft.setTextColor(TFT_GREEN, TFT_BLACK);
  }
 








  if (millis() - lastCount >= 1000){
     
    if(circleCount > 0){
      
     tft.fillCircle(rX, rY, 30, TFT_BLUE);
     circleActive = true;
     
    }
   
      circleCount++;
      rX = random(0, tft.width() - 30);
      rY = random(0, tft.height() - 30);
      tft.fillCircle(rX, rY, 30, TFT_RED);
    
    
    
    lastCount = millis();
  }


  if(millis()- touchCount >= 10000 && gameWon == false){
    gameLose();
  }




  if (press && circleActive){


    touchCount = millis();
    
    dX = X - rX;
    dY = Y - rY;
    if( dX * dX + dY * dY <= 900){
      score++;
      tft.fillCircle(rX, rY, 30, TFT_BLUE);
      circleCount -= 1;
      circleActive = false;

    if (score >= 50) {
      endGame();
    }

    }

  
  }
}

