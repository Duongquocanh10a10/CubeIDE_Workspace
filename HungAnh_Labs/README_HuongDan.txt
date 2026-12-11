TONG HOP FILE LAB 1 - LAB 2 - LAB 3 (STM32 + PROTEUS)
====================================================

1. LAB 1 (LED Animations)
-------------------------
- Thu muc `Lab1_LED_Animations\lab1\`: Code blinky co ban PA5 (`Core\Src\main.c`).
- Thu muc `Lab1_LED_Animations\protues\`: File Proteus `New Project.pdsprj` cho `lab1` (nap `..\lab1\Debug\lab1.hex`).
- Thu muc `Lab1_LED_Animations\ex6\`:
  + Code Ex 6 - Ex 10 (`Core\Src\main.c` co cac ham `clearAllClock`, `setNumberOnClock`, `clearNumberOnClock`, `displayClock`).
  + File Proteus dong ho 12 LED: `proteus sim\New Project.pdsprj` (nap `..\Debug\ex6.hex`).
* Luu y: Phan Lab 1 Ex 1 - Ex 5 (2 LED, 3 LED, den giao thong 4 nga 12 LED + 1 LED 7 doan) chua thay file rieng tren may khi tong hop.

2. LAB 2 (Timer Interrupt & LED Scanning)
-----------------------------------------
- Thu muc `Lab2_Timer_LED_Scanning\Lab2ex\`:
  + File Proteus day du: `New Project.pdsprj` (7SEG-COM-ANODE, LED-RED, MATRIX-8X8-RED, ULN2803, PNP; nap `Debug\Lab2ex.hex`).
  + Code chinh nam trong `Core\Src\main.c` va `Core\Src\software_timer.c`.

3. LAB 3 (Buttons / Switches - Den giao thong 4 nga + 7SEG + Nut nhan)
----------------------------------------------------------------------
- File Proteus: `Lab3_Buttons_TrafficLight\Lab3_Proteus.pdsprj`
  + Luu y khi mo tren Proteus: double-click vao STM32F103C6 va tro lai `Program File` toi `Lab3\Debug\Lab3.hex`.
- Thu muc code: `Lab3_Buttons_TrafficLight\Lab3\Core\Src\` (`main.c`, `input_reading.c`, `input_processing.c`, `led_display.c`, `timer.c`).
