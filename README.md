# Smart Door Lock / Sistem de încuietoare cu Arduino (Bluetooth + PIR + Solenoid)

Proiect de tip „smart lock” realizat cu **Arduino Uno R3**, controlabil prin **Bluetooth (HC-05)**, cu detecție de mișcare prin **PIR (HC-SR505)** și acționare mecanică prin **solenoid 12V** controlat cu **modul releu 5V**. Sistemul oferă semnalizare vizuală prin **LED RGB** și alertare sonoră prin **buzzer**.

> În acest repository găsești codul sursă, schema/descrierea componentelor și documentația proiectului.

---

## Demo / Poze

- Poză cu proiectul fizic:
  ![IMG_20260210_205854 (1)](https://github.com/user-attachments/assets/b59559ae-e883-414e-b7b7-89e54ad20041)

- Screenshot din terminal:
  ![b86ce610-2491-4837-a35a-da630eec6382](https://github.com/user-attachments/assets/62ab1d00-47db-45c3-8773-bbaaebc8ec90)

## Funcționalități
- Control **LOCK / UNLOCK** prin Bluetooth (HC-05)
- Detecție mișcare cu senzor **PIR**
- Acționare încuietoare cu **solenoid 12V** prin **releu 5V**
- Feedback vizual prin **LED RGB** (stări diferite ale sistemului)
- Alertare sonoră cu **buzzer** în caz de eveniment/alarmă 
- Inițializare + calibrare la pornire (ex. timp PIR)

---

## Componente (BOM)
- Arduino Uno R3
- Modul Bluetooth **HC-05**
- Senzor PIR **HC-SR505**
- Modul releu **5V** (1 canal)
- Solenoid / yală electromagnetică **12V**
- LED RGB (catod comun) + rezistențe (ex. 220Ω)
- Buzzer activ 5V (opțional, după implementare)
- Breadboard + fire jumper
- Sursă alimentare 12V (minim 2A recomandat, în funcție de solenoid)

---

## Schema de conexiuni (rezumat)

- HC-05:
  - VCC → 5V (sau 3.3V, în funcție de modul)
  - GND → GND
  - TX/RX → pinii Serial (atenție la divizor de tensiune pe RX dacă e necesar)
- PIR:
  - VCC → 5V
  - GND → GND
  - OUT → pin digital (input)
- Releu 5V:
  - VCC → 5V
  - GND → GND
  - IN → pin digital (output)
- Solenoid 12V:
  - Alimentare 12V separată
  - Comandat prin contactele releului

Important:
- **Masa (GND) trebuie comună** între Arduino și modulul releu / restul părții de control.
- Solenoidul consumă curent mare; folosește o sursă 12V corespunzătoare.

---

## Build & Run
### 1) Pregătire
- Instalează **Arduino IDE**
- Conectează Arduino Uno prin USB
- Selectează:
  - Board: `Arduino Uno`
  - Portul corect (COM / /dev/tty*)

### 2) Upload
- Deschide sketch-ul din repo (folderul cu `.ino`)
- Apasă **Upload**

### 3) Test
- Conectează telefonul la modulul HC-05 (PIN tipic: `1234` sau `0000`)
- Trimite comenzi (în funcție de implementarea din cod) pentru:
  - blocare/deblocare
  - test alarmă / status

---


## Documentație
Documentația proiectului este scrisă în LaTeX și include:
- descrierea componentelor
- funcționare și logică de control
- buget de timp/energie
- referințe

---

## Licență
- MIT 

---

## Autor
- GitHub: `@bulocika03`
