/*
 *  Finger Hell (2026.02.20)
 *
 *  Pro Makers (www.hellmaker.kr)  
 *  Duke kim (nicebug@naver.com)
 */
#include<Servo.h>

#define FINGER_MAX        10
#define DEALY_SERVOMOVE   10

#define IDLETIME_MAX      60000     //  1 Mintue

#define HAND_NEWTYPE      3         //  Ver 1 - 알리 base  
                                    //  Ver 2 - Open Source
                                    //  Ver 3 - 채병기

#if (HAND_NEWTYPE == 1)

  int g_FingerDefaultPos[FINGER_MAX][2] =
    {
      {0,   180},             //  Right Finger 1 Min, Max
      {180, 0 },              //  Right Finger 2  Min, Max
      {180, 0 },              //  Right Finger 3  Min, Max
      {0,   180 },            //  Right Finger 4  Min, Max
      {180,   0 },            //  Right Finger 4  Min, Max

      {0,    180},            //  Left Finger 1 Min, Max
      {180,    0},            //  Left Finger 2  Min, Max
      {180,    0},            //  Left Finger 3  Min, Max
      {0,    180},            //  Left Finger 4  Min, Max
      {180,    0},            //  Left Finger 4  Min, Max
    };

#elif (HAND_NEWTYPE == 2)

  int g_FingerDefaultPos[FINGER_MAX][2] =
    {
 
      {0,   90},             //  Right Finger 1 Min, Max
      {0,  180 },              //  Right Finger 2  Min, Max
      {180, 0 },              //  Right Finger 3  Min, Max
      {0,   180 },            //  Right Finger 4  Min, Max
      {180,   0 },            //  Right Finger 4  Min, Max 

      {0,    180},            //  Left Finger 1 Min, Max
      {180,    0},            //  Left Finger 2  Min, Max
      {180,    0},            //  Left Finger 3  Min, Max
      {0,    180},            //  Left Finger 4  Min, Max
      {180,    0},            //  Left Finger 4  Min, Max

    };

#elif (HAND_NEWTYPE == 3)

  int g_FingerDefaultPos[FINGER_MAX][2] =
    {
 
      {180,  0},              //  Right Finger 1 Min, Max
      {0,  180 },             //  Right Finger 2  Min, Max
      {0,  180 },              //  Right Finger 3  Min, Max
      {180,   0 },            //  Right Finger 4  Min, Max
      {180,   0 },            //  Right Finger 4  Min, Max 

      {0,    180},            //  Left Finger 1 Min, Max
      {180,    0},            //  Left Finger 2  Min, Max
      {180,    0},            //  Left Finger 3  Min, Max
      {0,    180},            //  Left Finger 4  Min, Max
      {180,    0},            //  Left Finger 4  Min, Max

    };

#endif



const int g_nFingerIO[FINGER_MAX] = {  7, 8, 9, 10, 11, 2, 3, 4, 5, 6  };
int g_nServoAngleTarget[FINGER_MAX] = {0,};
int g_nServoAngleNow[FINGER_MAX] = {0,};

Servo Servo[FINGER_MAX];



unsigned long g_lIdleMillis = millis();


/*
 * 
 */
void CommandFingerServo( int pFingerNum, int pAngle) 
{
    //
    //  Check the Finger Number
    //
    if( pFingerNum < 1 && pFingerNum > FINGER_MAX ) 
    {
      
      Serial.println( "Wrong Finger Number Input");
      return;
    }

    //
    //  Check the Angler
    //
    if( pAngle < 0 && pAngle > 180 ) 
    {
      Serial.println( "Wrong Finger pAngle Input");      
      return;
    }

    //
    //  Check the Servo Finger Min / Max Value
    //

  
    //
    //  Run Servo 
    //
    //  ServoFinger[pFingerNum-1].write(pAngle);
    Servo[pFingerNum].write(pAngle);

    g_nServoAngleNow[ pFingerNum ] = pAngle;
 }



/*
 *
 */
void RunIdle()
{

  return;

  

  unsigned long currentMillis = millis();

  if( ( currentMillis - g_lIdleMillis ) >=  IDLETIME_MAX  )
  {
    g_lIdleMillis = millis();

    for( int i=0 ; i < FINGER_MAX; i ++)
      g_nServoAngleTarget[i] = g_FingerDefaultPos[i][1];

  }
}


/*
 * 
 */
void setup() {

  Serial.begin(115200);



  //
  //  Setup Servo IO
  //  
  for(int i=0; i < FINGER_MAX; i++ )
  {
    Servo[i].attach(g_nFingerIO[i]); 
    
    g_nServoAngleNow[i]  = g_FingerDefaultPos[i][0];
    g_nServoAngleTarget[i] = g_nServoAngleNow[i] ;

    Servo[i].write( g_nServoAngleNow[i]   );
  }
    


  Serial.println("Hi made By Hell Maker");       
}

/*
 * 
 */
void loop() {

  bool bMoveServo = false;

  if (Serial.available() > 0) 
  {

    g_lIdleMillis = millis();

    //
    // Waiting \n
    //
    String strReceivedData = Serial.readStringUntil('\n'); 
    String strParsedCommand = strReceivedData.substring(0, 2);

    //
    //  FN Command (2Byte) + FingerNum (1Byte) + Angle (3Byte)
    //
    if (strParsedCommand.equals( "FN" )) {
      int nFingerNum  = strReceivedData.substring(2, 3).toInt();
      int nAngle      = strReceivedData.substring(3, 6).toInt();

      Serial.print( "Finger Num : " );              
      Serial.print( nFingerNum ); 

      Serial.print( " / Angle = " );
      Serial.println( nAngle );   

      //  CommandFingerServo( nFingerNum, nAngle );
      g_nServoAngleTarget[nFingerNum] = nAngle;      
    }
    //
    //  FR Command
    //
    else if (strParsedCommand.equals( "FR" )) {

      for( int i=0; i < 5; i ++ )
      {
        int nFingerNum  = strReceivedData.substring(2 + i*4, 3 + i*4).toInt();
        int nAngle      = strReceivedData.substring(3 + i*4, 6 + i*4).toInt();
        
        nAngle = map(nAngle, 0, 180, g_FingerDefaultPos[nFingerNum][0], g_FingerDefaultPos[nFingerNum][1]);
        
        g_nServoAngleTarget[nFingerNum] = nAngle;

        //  Check the Command Count
        if (strReceivedData.length() < (3 + (i + 1) * 4)) {
          break;
        }  

      }     
    }
    //
    //  FL Command
    //
    else if (strParsedCommand.equals( "FL" )) {

      for( int i=0; i < 5; i ++ )
      {
        int nFingerNum  = strReceivedData.substring(2 + i*4, 3 + i*4).toInt();
        int nAngle      = strReceivedData.substring(3 + i*4, 6 + i*4).toInt();
                    

        nAngle = map(nAngle, 0, 180, g_FingerDefaultPos[nFingerNum][0], g_FingerDefaultPos[nFingerNum][1]);


        g_nServoAngleTarget[nFingerNum] = nAngle;   

        //  Check the Command Count
        if (strReceivedData.length() < (3 + (i + 1) * 4)) {
          break;
        }             
      }     
    }
    else
    {
      Serial.println( "Wrong Command Input");
    }
  } 

  //
  //  Move Servo Motor
  //
  for( int i=0; i < FINGER_MAX; i ++ )
  {
    if( g_nServoAngleTarget[i] > g_nServoAngleNow[i]  )
    {
      g_nServoAngleNow[i] ++;
    
      CommandFingerServo( i, g_nServoAngleNow[i] );

      bMoveServo = true;
    }
    else if( g_nServoAngleTarget[i] < g_nServoAngleNow[i]  )
    {
      g_nServoAngleNow[i] --;

      CommandFingerServo( i, g_nServoAngleNow[i] );

      bMoveServo = true;      
    }

  }

  if( bMoveServo )
  {
    delay( DEALY_SERVOMOVE );
  }

  RunIdle();
}
