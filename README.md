# MINF_TP1_TimerPwm
**Module :** MINF  
**Microcontrôleur :** PIC32MX795F512L  
**Environnement :** MPLAB X IDE 6.15 / MPLAB Harmony  
**Auteurs :** BZI - MBY
**Classe :** SLO2
**Année :** 2026–2027

## 1. But du travail

Ce travail pratique consiste à réaliser trois signaux PWM à l'aide des timers du PIC32MX. Le premier commande la vitesse et le sens de rotation d'un moteur DC via un pont en H. Le deuxième commande la position d'un servomoteur et le troisième est généré par logiciel sur LED2.

Les consignes sont acquises par le convertisseur A/D à partir de deux potentiomètres, puis traitées et affichées sur le LCD. Une étude des interruptions permet également d'observer l'influence de leur priorité.

## 2. Configuration des périphériques

**Donnée**

| Périphérique | Fonction | Période | Fréquence | Interruption |
|---|---|---:|---:|---|
| Timer 1 | Acquisition, affichage et calcul des consignes | 20 ms | 50 Hz | Oui |
| Timer 2 / OC2 | PWM du moteur DC | 25 µs | 40 kHz | Non |
| Timer 3 / OC3 | Génération des impulsions du servomoteur | 7 ms | 142,86 Hz | Non |
| Timer 4 | Base de temps du PWM logiciel | 35 µs | 28,57 kHz | Oui |

### 2.1 Calcul des valeurs des timers

La fréquence d'horloge des périphériques est notée F_PB et le prescaler est noté P.

```text
F_timer = F_PB / P
T_timer = (PRx + 1) × P / F_PB
PRx     = (T_timer × F_PB / P) - 1
```

### 2.2 Configuration des Timers

Une image de la configuration des timers dans Harmony:

<img width="458" height="744" alt="image" src="https://github.com/user-attachments/assets/fcecd410-e8ab-438c-873c-0caaf21ce759" />

### 2.3 Calcul du rapport cyclique du moteur DC - OC2

Le rapport cyclique est calculé à partir de la vitesse absolue comprise entre 0 et 99%.

```text
D [%]    = absSpeed
OC2RS    = arrondi((PR2 + 1) × D / 100)
T_ON     = T_PWM × D / 100
T_PWM    = 25 µs
```

### 2.4 Calcul de la largeur d'impulsion du servomoteur - OC3

La période de répétition est de 7 ms. La larguer de l'impulsion varie entre 0,6 et 2,4 ms.

```text
absAngle = angle + 90
T_imp    = 0,6 ms + (absAngle / 180) × 1,8 ms
N_imp    = arrondi(T_imp × F_PB / P3)
```

### 2.5 PWM logiciel - LED2 

Le signal est généré par comptage de 100 interruptions du Timer 4. 

```text
T_PWM_SOFT = 100 × 35 µs = 3,5 ms
F_PWM_SOFT = 1 / 3,5 ms ≈ 285,7 Hz
T_ON       = absSpeed × 35 µs
```

## 3. Conversion des valeurs A/D

Le convertisseur analoigique-numérique fournit une valeur comprise entre 0 et 1023. Une moyenne sur les 10 dernières acquisitions de chaque canal limite les variations de valeurs.

```text
consigne = arrondi(ADC_moyen × 198 / 1023)
speed    = consigne - 99
absSpeed =  ||speed||
```

| Valeur A/D moyenne | Consigne | Vitesse signée [%] | Rapport cyclique [%] |
|---:|---:|---:|---:|
| 0 | 0 | -99 | 99 |
| 511 ou 512 | 99 | 0 | 0 |
| 1023 | 198 | +99 | 99 |

Le signe de speed détermine le sens de rotation du moteur via le pont en H.

#### Validation avec les mesures:

### 3.2 Servomoteur – canal AN1

```text
absAngle = arrondi(ADC_moyen × 180 / 1023)
angle    = absAngle - 90
```

| Valeur A/D moyenne | absAngle [°] | Angle signé [°] |
|---:|---:|---:|
| 0 | 0 | -90 |
| 511 ou 512 | 90 | 0 |
| 1023 | 180 | +90 |

#### Validation avec les mesures:

## 4. Analyse des interruptions
Les outputs LED0 et LED1 sont utilisées comme point de mesures pour mesurer le temps d'exécution des interruptions du Timer 1 et du Timer 4. Chaque sortie est activée au début de l'appel de la fonction et est désactivée à la fin. 

| Timer | Priorité | Sous-priorité |
|---|---:|---:|
| T1 | 4 | 0 |
| T4 | 4 | 0 |

Il est possible que le traitement du Timer 4 soit retardé par l'interruption du Timer 1 car ils ne peuvent pas s'exécuter en même temps ajoutant donc un délai minime au Timer 4.

### 4.2 Interruptions de priorités différentes

| Timer | Priorité | Sous-priorité |
|---|---:|---:|
| T1 | 4 | 0 |
| T4 | 7 | 0 |

## 5. Conclusion

## 6. Fichiers du dépôt Git

| Fichier | Description |
|---|---|
| app.c | Gestion des états de l'application et initialisation |
| app.h | Déclarations et états de l'application |
| GestPWM.c | Acquisition A/D, calculs et commande des PWM |
| GestPWM.h | Déclarations des fonctions et structures PWM |
| system_interrupt.c | Routines d'interruption des timers |
