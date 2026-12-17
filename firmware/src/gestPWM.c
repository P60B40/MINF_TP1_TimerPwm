/*--------------------------------------------------------*/
// GestPWM.c
/*--------------------------------------------------------*/
//	Description :	Gestion des PWM pour TP1 MINF
//	Auteur 		: 	C. HUBER
//	Compilateur	:	XC32 V1.42 + Harmony 1.08
//
//  Modification :
//   17.11.2026 SCA : MàJ et test avec MPLAB X 6.15,
//    xc32 2.50 et Harmony 2.06
//
/*--------------------------------------------------------*/

#include "GestPWM.h"
#include "system_definitions.h"
#include "Mc32DriverAdc.h"
#include <xc.h>


S_pwmSettings PWMData;      // pour les settings

void GPWM_Initialize(S_pwmSettings *pData)
{
    // Init les data
    pData->absSpeed = 0;
    pData->absAngle = ANGLEDROIT;
    pData->SpeedSetting = 0;
    pData->AngleSetting = 0;

    // Init état du pont en H
    LATBbits.LATB8 = 0;      // STBY
    LATDbits.LATD12 = 0;     // AIN1
    LATDbits.LATD13 = 0;     // AIN2
    
    //Init des PWM
    OC2R = 0;
    
    // Init du rapport cyclique du moteur DC
    DRV_OC0_PulseWidthSet(0);
    
    // Activation des modules Output Compare
    DRV_OC0_Start();     // OC2 : moteur DC
    DRV_OC1_Start();     // OC3 : servomoteur

    DRV_TMR0_Start();
    DRV_TMR1_Start();
    DRV_TMR2_Start();
    DRV_TMR3_Start();

    // Activation du pont en H
    BSP_EnableHbrige();

   // Init les data


   // lance les timers et OC
}

// Obtention vitesse et angle (mise a jour des 4 champs de la structure)
void GPWM_GetSettings(S_pwmSettings *pData)
{
    // Lecture du convertisseur AD et moyennes glissantes
    uint16_t moyADC1 = 0;
    uint16_t moyADC2 = 0;
    static uint8_t comptMoy = 0;
    
    if (comptMoy >=MOYENNEADC)
    {
        moyADC1 = moyADC1/MOYENNEADC; //valeur de la moyenne du premierADC
        moyADC2 = moyADC2/MOYENNEADC; //valeur de la moyenne du deuxième ADC

        //conversion de la moyenne des adc en une vitesse variant de -99 à +99
        pData->absSpeed = moyADC1*VALMAXSPEED/VALMAXADC; //calcul d'une valeur allant de 0 à 198
        pData->SpeedSetting = pData->absSpeed-SPEEDMAX; //si nous sommes à 0 alors la vitesse = -99

        pData->absAngle = moyADC2*VALMAXANGLE/VALMAXADC; // calcul d'une valeur allant de 0 à 180
        pData->AngleSetting = pData->absAngle-ANGLEDROIT;
    }
    else
    {
        appData.adcRes = BSP_ReadAllADC();
        moyADC1 += appData.adcRes.Chan0;
        moyADC2 += appData.adcRes.Chan1;
        comptMoy++;
    }
    
}


// Affichage des informations en exploitant la structure
void GPWM_DispSettings(S_pwmSettings *pData)
{
    lcd_gotoxy(0,0);
    printf_lcd( "TP1 PWM <2026>");
    lcd_gotoxy(0,1);
    printf_lcd("SpeedSetting %3d", pData->SpeedSetting);
    lcd_gotoxy(0,2);
    printf_lcd("absSpeed    %3d", pData->absSpeed);
    lcd_gotoxy(0,3);
    printf_lcd("Angle       %3d", pData->AngleSetting);   
}

// Execution PWM et gestion moteur à partir des info. dans structure
void GPWM_ExecPWM(S_pwmSettings *pData)
{
    //variable
    uint16_t pulseOC2;
    uint16_t pulseOC3;
    uint32_t tempsImpulsion;
    
    //conversion du timer par rapport à la vitesse et à l'angle
    
    //règle de 3
    pulseOC2 = (pData->absSpeed *(1999+1)) / 100;   //+1 afin de déterminer le 0 et le 1
    
    // Calcul de la largeur de l'impulsion servo en µs
    tempsImpulsion = 600u + 10u * pData->absAngle;
    
    pulseOC3 = 3000 + (pData->absAngle *9000) /180;
    
    // Gestion du sens de rotation du moteur en fonction du tableau de la donnee
    if (pData->SpeedSetting > 0)
    {
        LATDbits.LATD12 = 1;
        LATDbits.LATD13 = 0;
        LATBbits.LATB8 = 1;
    }
    else if (pData->SpeedSetting < 0)
    {
        LATDbits.LATD12 = 0;
        LATDbits.LATD13 = 1;
        LATBbits.LATB8 = 1;
    }
    else
    {
        LATBbits.LATB8 = 0;
        LATDbits.LATD12 = 0;
        LATDbits.LATD13 = 0;
    }
    
    // Mise à jour OC2
    DRV_OC0_PulseWidthSet(pulseOC2);
    
    // Mise à jour OC3 en mode double comparaison
    DRV_OC1_CompareValuesDualSet(1, 1 + pulseOC3);
}

// Execution PWM software
void GPWM_ExecPWMSoft(S_pwmSettings *pData)
{
    //compteur pour les 100cycle avec le timer 4
    static uint8_t pwmCnt = 0;
    static uint8_t dutyCycle = 0;
    
    // Actualisation de la consigne uniquement au début d'une période
    if (pwmCnt == 0)
    {
        dutyCycle = *pData->absSpeed;
    }
    
    if(pwmCnt >=VALMAXCOUNTER){
        pwmCnt=0;
    }
    else
    {
        pwmCnt++;
    }
    
    // Génération du PWM sur LED2
    if (pwmCnt < dutyCycle)
    {
        LED2_W = 1;
    }
    else
    {
        LED2_W = 0;
    }
    
    if(pwmCnt<pData->absSpeed){
        //état haut
        PWMA_HBRIDGE_W = 1;
    }
    else {
     //état bas 
        PWMA_HBRIDGE_W = 0;
    }
}
