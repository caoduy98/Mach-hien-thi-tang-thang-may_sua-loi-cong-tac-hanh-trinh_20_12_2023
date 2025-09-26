
#include <16f876a.h>
#device *=16 adc=8

#FUSES NOWDT                    //No Watch Dog Timer
#FUSES HS                       //High speed Osc (> 4mhz for PCM/PCH) (>10mhz for PCD)
#FUSES NOPUT                    //No Power Up Timer
#FUSES NOPROTECT                //Code not protected from reading
#FUSES NODEBUG                  //No Debug mode for ICD
#FUSES NOBROWNOUT               //No brownout reset
#FUSES NOLVP                    //No low voltage prgming, B3(PIC16) or B5(PIC18) used for I/O
#FUSES NOCPD                    //No EE protection
#FUSES NOWRT                    //Program memory not write protected
#FUSES RESERVED                 //Used to set the reserved FUSE bits

#use delay(clock=7370000)
#byte PORTC = 0x07
#byte PORTA = 0X05
#byte PORTB = 0x06

#bit floor1 = PORTA.2
#bit floor2 = PORTA.4
#bit floor3 = PORTA.5
#bit floor4 = PORTC.0
#bit MF     = PORTC.1
#bit MR     = PORTC.3
#bit  CW    = PORTC.4
#bit  CCW   = PORTC.5
#bit  ERROR = PORTC.6
#bit G = PORTC.7
#define MAX_CH_ADC  8
#define FILTER_NUMBER   2000

unsigned int8 val = 0,adc_buffer[MAX_CH_ADC]; 
unsigned int8 current_feed;
unsigned int16 check_input[7] = {0};
int1 StateFloor[5] = {0};
int1 MotorCC = 0, MotorCW = 0, flag_MR = 1, flag_MF = 1;

void docadc(int8 Num_ch)
{
   int8 f;
   for(f=0;f< Num_Ch;f++)
   {
   set_adc_channel(f); 
   delay_us(10);  
   adc_buffer[f]= read_adc();
   }
}

void Main_Control (void)
{  
   if(floor1 == 0)check_input[1]++;
   else {check_input[1] = 0;StateFloor[1] = 0;}
   if((check_input[1] >= FILTER_NUMBER)&&(floor1 == 0)){check_input[1] = FILTER_NUMBER;StateFloor[1] = 1;}
   
   if(floor2 == 0)check_input[2]++;
   else {check_input[2] = 0;StateFloor[2] = 0;}
   if((check_input[2] >= FILTER_NUMBER)&&(floor2 == 0)){check_input[2] = FILTER_NUMBER;StateFloor[2] = 1;}
   
   if(floor3 == 0)check_input[3]++;
   else {check_input[3] = 0;StateFloor[3] = 0;}
   if((check_input[3] >= FILTER_NUMBER)&&(floor3 == 0)){check_input[3] = FILTER_NUMBER;StateFloor[3] = 1;}
   
   if(floor4 == 0)check_input[4]++;
   else {check_input[4] = 0;StateFloor[4] = 0;}
   if((check_input[4] >= FILTER_NUMBER)&&(floor4 == 0)){check_input[4] = FILTER_NUMBER;StateFloor[4] = 1;}
   
   if(MF == 0){check_input[5]++; flag_MF = 0;}
   else{
      check_input[5] = 0;
      if(flag_MF == 0) {delay_ms(100); flag_MF =1;}
      MotorCC =0;
         }
   if((check_input[5] >= FILTER_NUMBER)&&(MF == 0)){check_input[5] = FILTER_NUMBER;MotorCC = 1;}
   
   if(MR == 0){check_input[6]++; flag_MR = 0;}
   else{
      check_input[6] = 0;
      if(flag_MR == 0) {delay_ms(100); flag_MR =1;}
      MotorCW =0;
         }
   if((check_input[6] >= FILTER_NUMBER)&&(MR == 0)){check_input[6] = FILTER_NUMBER;MotorCW = 1;}
   
   if((StateFloor[1] == 1)&&(StateFloor[2] == 0)&&(StateFloor[3] == 0)&&(StateFloor[4] == 0))
   {
      PORTB = 0xf9;G = 1;
   }
   if((StateFloor[1] == 0)&&(StateFloor[2] == 1)&&(StateFloor[3] == 0)&&(StateFloor[4] == 0))
   {
      PORTB = 0xe4;G = 0;
   }
   if((StateFloor[1] == 0)&&(StateFloor[2] == 0)&&(StateFloor[3] == 1)&&(StateFloor[4] == 0))
   {
      PORTB = 0xf0;G = 0;
   }
   if((StateFloor[1] == 0)&&(StateFloor[2] == 0)&&(StateFloor[3] == 0)&&(StateFloor[4] == 1))
   {
      PORTB = 0xd9;G = 0;
   }
   if((MotorCC == 1)&&(MotorCW == 0)){CW = 1;CCW =0;}
   if((MotorCC == 0)&&(MotorCW == 1)){CW = 0;CCW =1;} 
   if((MotorCC == 0)&&(MotorCW == 0)){CW = 0;CCW =0;} 
}
void main()
{
   set_tris_c(0x0B);
   set_tris_a(0xff);
   set_tris_b(0x00);
   PORTC = 0x00;   
   PORTB = 0xff;
   G = 0;
   setup_adc_ports(AN0);
   setup_adc(ADC_CLOCK_DIV_2);
   setup_timer_1(T1_DISABLED);
   setup_timer_2(T2_DIV_BY_16,126,1);
   setup_ccp1(CCP_PWM);
   set_pwm1_duty(0);
  
   while(true)
   {
      docadc(2);
      val = adc_buffer[0]/2;
      current_feed = adc_buffer[1];
      delay_us(10);
      set_pwm1_duty(val);      
      Main_Control();
   }
}
