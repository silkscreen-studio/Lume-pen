
# LUME Pen

> [LUME Pen on OSHWLab](https://oshwlab.com/cgaillard/project_gbnckefx), submitted to the EasyEDA Spark 2026 contest



The most ordinary pen, except that it has electronics stuffed inside, on a flexible PCB. A clock and a Pomodoro timer right at your fingertips, displayed on a tiny custom 7 segment display, with a capacitive slider to control it easily.

With this clock and Pomodoro timer included in the tool everyone uses when working or studying, no need for distracting apps and constantly checking your phone!

I also made this project to challenge myself on integrating electronics in such a tight space (6 mm hollow tube) and to design my first flex PCB. I always thought that integrating a mini segmented display and a capacitive slider into a pen body would look really cool, and it looks exactly as cool as I imagined it. 

<br><br>

<p align="center">
  <img width="78.5%" alt="IMG_20261228_095811456" src="https://github.com/user-attachments/assets/cd4289d6-88e5-4a3a-ab48-73d2e0460f92" />
  <img width="50% alt="IMG_20261228_093728255" src="https://github.com/user-attachments/assets/684b392a-ed7a-4d8e-b43d-feecd18e93a8" />
  <img width="28.15%" alt="IMG_20261228_094121178" src="https://github.com/user-attachments/assets/5d33ee67-7d0e-4588-b652-9bae459eb8ff" />
  <img width="78.5%" alt="IMG_20261228_094555919 2" src="https://github.com/user-attachments/assets/b8c25c96-a1b5-4eb3-8a82-2be92ab57af3" />
  
</p>

<br><br>

The demo video is available [here](https://youtu.be/H8dsRsZkcl8)

# Product Key features:
 - The Lume pen can tell the time, be used as a Pomodoro timer (configurable timer with multiple sessions possible, alterning 5-90 min of work with a 5 minute break), and... be used as a normal pen too...
 - Sleek design, MJF Nylon & Clear Resin body to see the electronics
 - Capacitive slider to enable gesture control
 - Stylish Segmented Display Font [^1], made from 30 orange LEDs
 - No ON/OFF switch: ready to listen to any touch event, lasts 2 weeks in _doze_ mode, but can enter _hibernate_ mode to last 3 months (double press on the CMD button)
 - Magnetic charger (with pogopins), to charge it easily (from a USB-A port), integrated short circuit protection, 75mA current limit on the magnetic 5V charger.

<p align="center">
<img width="78.5%" alt="image" src="https://github.com/user-attachments/assets/95152f98-3d15-4c32-a6e0-ea375ef630f4" />

</p>

The Lume Pen body is split in 4 parts, in MJF Nylon and SLA clear resin, to make assembly possible while giving texture to the design.
The flex PCB, made of multiple flaps bent over each other to achieve the 5mm width runs all along the pen body, while keeping space for an half-long BIC® cartridge as well as a rod shaped 4.5mm wide li-ion battery. The segments on the display are shaped from the 30x 0402 LEDs with 3 layers: a small 3D printed spacer (FDM, .2mm nozzle), a thin diffuser sheet and a custom designed light mask to get sharp segments, made from a precisely laser cut 100 microns thin steel plate, also known as an SMT stencil by JLCPCB...

# Technical Key features:
## Lume pen:
 - Built around the power efficient `ATtiny1616` MCU (16kB FLASH, 2kB SRAM)
 - 2x I²C ICs for the RTC (`RX8111`) and capacitive touch management (`AW93105`)
 - Onboard `TLV7A0333` 3.3V LDO with ultra low quiescent current (250nA)
 - 3.7V Li-ion rod shaped battery, 25mAh, and its `BQ25170` charging IC
 - interfaces with the charger thanks to 4 gold plated contacts (pogopins on the charger): VIN, GND, UPDI and a mating detect pin.
 - Charlieplexed 30x 0402 orange LEDs 4 digit 7-segment display
 - Flexible PCB, ENIG, with stiffener: 125x40mm² panel with both the LUME and charger PCB
## Magnetic charger:
 - Smart charger with the $0.25 `CH32V003` MCU (16kB FLASH, 2kB SRAM)
 - Load switch (`TPS2553DRVR-1`) with latch off overcurrent and short circuit protection, MCU FAULT assertion, MCU ENABLE
 - mating detection to enable/disable charging
 - 5 white LEDs to display charging animation, and 1 RED FAULT LED

Learn more about how I build it on [Forge](https://forge.hackclub.com/projects/1613)

# Schematic:
## Lume Pen schematic
<img width="2432" height="1151" alt="LUME_pen_schematic_V1.1" src="SCHEMATICs/LUME_pen_schematic_V1.1.svg" />


## Charger shematic

<img width="2444" height="1484" alt="LUME_pen_charger_schematic_V1.1" src="SCHEMATICs/LUME_pen_charger_schematic_V1.1.svg" />

# PCB Layout:
## LUME flexible Panel:
I decided to panelize it with 2 Lume variant, where I have a line pattern silkscreen on one variant, and a blank silkscreen on the other one. Ordered for $55 dollars 10 PCBs in black coverlay, enough for 20 LUME Pens.

<img width="2418" height="1239" alt="LUME PANEL 3D" src="PCB/LUME PANEL 3D.png" />
<img width="2824" height="932" alt="LUME PANEL Top 2" src="PCB/LUME PANEL Top 2.png" />
<img width="2824" height="952" alt="LUME PANEL Bottom 2" src="PCB/LUME PANEL Bottom 2.png" />

<img width="2824" height="952" alt="LUME LAYOUT PANEL TOP" src="PCB/LUME LAYOUT TOP.png" />
<img width="2824" height="952" alt="LUME LAYOUT PANEL  BOTTOM" src="PCB/LUME LAYOUT BOTTOM.png" />

# Firmware:
## Lume pen firmware (ATtiny1616): 
The ATtiny1616 is programmed with the Arduino IDE. I'm using 2 custom made libraries as I needed a lightweight library for the RX8111 (only implementing the clock feature) and a library for the poorly documented AW93105 IC. I used the help of Claude AI to code 2 really basic libraries, especially for the AW93105 (handling the many registers), and giving the raw channel values. I built on top of it my own layer, implementing the gesture algorithm and event reports. The library for the custom charlieplexed segmented display and the main logic with the clock, pomodoro timer, etc. were coded by myself. The code is available in /Firmware/LUME_PEN

## Charger firmware (CH32V003):
The CH32V003 is programmed with the Mounriver Studio IDE. The code handles power management, fault handling, LED animation (PWM), mating detection and is available in /Firmware/CHARGER/main.c

<br><br>
# Design Renders

<img width="2880" height="1472" alt="RM2" src="https://github.com/user-attachments/assets/47af0656-6f62-4a7e-a554-95b07c3d9cbc" />
<img width="2880" height="1182" alt="RM1" src="https://github.com/user-attachments/assets/ebf52f72-c1ef-46a1-be63-17cc2ee66163" />
<img width="2880" height="1182" alt="RM3" src="https://github.com/user-attachments/assets/492b62a3-5d38-4e0f-bbec-d0da3abca9e1" />
<img width="2090" height="1284" alt="RM4" src="https://github.com/user-attachments/assets/859e555e-2a6e-48de-8d62-545873b5caa0" />



<br><br>
## ... and under the shell:

<img width="2880" height="1472" alt="RM5" src="https://github.com/user-attachments/assets/a9b91585-9425-474d-a5b2-5406c603ceac" />

<img width="2880" height="1472" alt="RM6" src="https://github.com/user-attachments/assets/25b49f20-1afe-4310-a220-91135badc4d0" />

<img width="2880" height="1472" alt="RM7" src="https://github.com/user-attachments/assets/ed2d8bcf-1383-4600-b63a-5d51c8928fd2" />


## finally, the magnetic charger:

<img width="2880" height="1472" alt="RM8" src="https://github.com/user-attachments/assets/23ab1efe-0134-46da-a996-cce272bfc14d" />

<img width="2880" height="1472" alt="RM9" src="https://github.com/user-attachments/assets/5c14674c-89a4-4c08-b59d-c76b6f70fee0" />

# Other build images:
<img width="4096" height="3072" alt="IMG_20261226_195209104" src="https://github.com/user-attachments/assets/5d7374ea-11e7-41cf-a9fd-f87535398559" />

<img width="4096" height="1674" alt="IMG_20261223_180947120 2" src="https://github.com/user-attachments/assets/ccd87ed7-c48a-437d-b1fa-1a98d457eb0b" />

<img width="4096" height="3072" alt="IMG_20261223_194058138" src="https://github.com/user-attachments/assets/d3e7f26b-3282-4cc8-8399-581ec5f79570" />
<img width="4096" height="3072" alt="IMG_20261228_133244683" src="https://github.com/user-attachments/assets/dac8e217-0189-43c0-9008-9dbdd4e08c5c" />
<img width="4096" height="3072" alt="IMG_20261228_133151425" src="https://github.com/user-attachments/assets/8e2642f6-9ecc-40e2-a663-4353a6d6c431" />

Learn more about how I build it on [Forge](https://forge.hackclub.com/projects/1613)

# Assembly
Once the Flexible PCB is assembled, it can be bent into position using 3D printed FPC spacers (P7 and P8) and double sided adhesive to hold the '3 flap sandwich' together before soldering the battery. The assembly can then be placed into the middle body part (P1) before using double sided adhesive to secure the capacitive slider and the pogopin interface against the 3DP part. The top middle part P1 bis and P3 can be glued to the assembly with cyanoacrylate. For the segment shaper, a piece of tracing paper laser cut to the right outline can be glued to the 3D printed part (P4) with two drops of cyanoacrylate, same for the metal coupon once it has been detached from the stencil (using a knife to cut the tabs). After it has been placed on the LED array, the clear tip can be slided in then glued in place (the small peg can be cut if the assembly is too tight)

Shortening (cutting) a BIC® style ink cartridge to the right dimension completes the build

For the charger, I'm using a stripped USB A cable and using the green wire (D+) as the SWIO programming line. For programming a USB A breakout board is thus required to use it with the WCHLinkE. Once SMT assembled and GND, VBUS and D+ connected to the different pads on the FPC, the flexible PCB can be fold while adding in between the two flaps a sheet of isulation (I used double sided adhesive) to ensure the pads don't short. It can then be secured in place in the charger cover (P5) thanks to epoxy glue. The charger plate (P6) finishes the assembly.

# BOM:

| Product | Qty | Part | Value | LCSC Part number | Price/unit | minimum Price [MOQ] | Extended description | Link | Price for 2 pens 1 debug boards & 2 chargers combined |
| --- | --- | --- | --- | --- | --- | --- | --- | ---  | --- |
| LUME PEN | 1 | ATTINY1616-MNR |  | C507118 | $1.09 | $1.09 | Main MCU | https://www.lcsc.com/product-detail/C507118.html | $3.29 |
| LUME PEN | 1 | TI TLV7A0333PDQNR | 3.3V | C49261922 | $0.1967 | $0.98 [5] | LDO | https://www.lcsc.com/product-detail/C49261922.html | $0.98 |
| LUME PEN | 1 | BQ25170DSGR |  | C5208201 | $0.59 | $0.59 | Li ion battery charger IC | https://www.lcsc.com/product-detail/C5208201.html | $1.77 |
| LUME PEN | 1 | EPSON RX8111CE-B |  | C2929261 | $1.1739 | $1.1739 | RTC | https://www.lcsc.com/product-detail/C2929261.html | $3.52 |
| LUME PEN | 1 | AW93105DNR |  | C5241002 | $0.5438 | $0.5438 | Capacitive touch IC (5 channels) | https://www.lcsc.com/product-detail/C5241002.html | $1.63 |
| LUME PEN | 1 | LESD5D5.0CT1G |  | C5199850 | $0.0166 | $0.83 [50] | TVS diode | https://www.lcsc.com/product-detail/C5199850.html | $0.83 |
| LUME PEN | 30 | XL-1005UOC | Vf: 2.0V | C965791 | $0.0142 | $0.71 [50] | 0402 Orange LED (display) | https://www.lcsc.com/product-detail/C965791.html | $1.42 |
| LUME PEN | 31 | XL-1005SURC | Vf: 2.0V | C25503345 | $0.0083 | $0.42 [50] | 0402 Red LED (display (alternate color) and /PG charging) | https://www.lcsc.com/product-detail/C25503345.html | $0.42 |
| LUME PEN | 5 | CL05A104KA5NNNC | 100nF | C100072 | $0.0063 | $0.63 [100] | 0402 MLCC | https://www.lcsc.com/product-detail/C100072.html | $0.63 |
| LUME PEN | 3 | CL05A105KO5NNNC | 1µF | C29266 | $0.0102 | $1.02 [100] | 0402 MLCC | https://www.lcsc.com/product-detail/C29266.html | $1.02 |
| LUME PEN | 2 | GRM155R61E475ME15D | 4.7µF | C2858031 | $0.15 | $1.51 [10] | 0402 MLCC | https://www.lcsc.com/product-detail/C2858031.html | $1.51 |
| LUME PEN | 1 | XL-1005UBC | Vf: 3.0V | C22355736 | $0.008 | $0.40 [50] | 0402 Blue LED (STAT Charging) | https://www.lcsc.com/product-detail/C22355736.html | $0.40 |
| LUME PEN | 2 | CRCW04024K70FKED | 4.7k | C482193 | $0.0037 | $0.37 [100] | 0402 Resistor | https://www.lcsc.com/product-detail/C482193.html | $0.37 |
| LUME PEN | 3 | CRCW040220K0FKED | 20k | C482096 | $0.0043 | $0.43 [100] | 0402 Resistor | https://www.lcsc.com/product-detail/C482096.html | $0.43 |
| LUME PEN | 1 | CRCW040224K0FKED | 24k | C295000 | $0.0042 | $0.42 [100] | 0402 Resistor | https://www.lcsc.com/product-detail/C295000.html | $0.42 |
| LUME PEN | 1 | CRCW040227K0FKEDC | 27k | C1730799 | $0.0052 | $0.52 [100] | 0402 Resistor | https://www.lcsc.com/product-detail/C1730799.html | $0.52 |
| LUME PEN | 3 | CRCW040210K0JNED | 10k | C191984 | $0.0035 | $0.35 [100] | 0402 Resistor | https://www.lcsc.com/product-detail/C191984.html | $0.35 |
| LUME PEN | 2 | AC0402FR-07680KL | 680k | C144741 | $0.0021 | $0.21 [100] | 0402 Resistor | https://www.lcsc.com/product-detail/C144741.html | $0.21 |
| LUME PEN | 6 | FRC0402F4700TS | 470 | C2909361 | $0.0047 | $0.47 [100] | 0402 Resistor | https://www.lcsc.com/product-detail/C2909361.html | $0.47 |
| LUME PEN | 5 | CRCW04020000Z0ED | 0 | C190119 | $0.0043 | $0.43 [100] | 0402 shunt Resistor (capacitive tuning; other values may be needed for tuning) | https://www.lcsc.com/product-detail/C190119.html | $0.43 |
|  |  |  |  |  |  |  |  |  |  |
| CHARGER | 5 | XL-1005UWC | Vf: 2.8V | C20613596 | $0.0112 | $0.56 [50] | 0402 White LED | https://www.lcsc.com/product-detail/C20613596.html | $0.56 |
| CHARGER | 1 | XL-1005SURC | Vf: 2.0V | C25503345 | $0.0083 | $0.42 [50] | 0402 Red LED | https://www.lcsc.com/product-detail/C25503345.html | / |
| CHARGER | 2 | CRCW040220K0FKED | 20k | C482096 | $0.0043 | $0.43 [100] | 0402 Resistor | https://www.lcsc.com/product-detail/C482096.html | / |
| CHARGER | 1 | CRCW0402100KFKEDC | 100k | C844712 | $0.0063 | $0.63 [100] | 0402 Resistor | https://www.lcsc.com/product-detail/C844712.html | / |
| CHARGER | 1 | CRCW040210K0JNED | 10k | C191984 | $0.0035 | $0.35 [100] | 0402 Resistor | https://www.lcsc.com/product-detail/C191984.html | / |
| CHARGER | 3 | CL05A104KA5NNNC | 100nF | C100072 | $0.0063 | $0.63 [100] | 0402 MLCC | https://www.lcsc.com/product-detail/C100072.html | / |
| CHARGER | 6 | CRCW0402330RFKED | 330 | C71626 | $0.0042 | $0.42 [100] | 0402 Resistor | https://www.lcsc.com/product-detail/C71626.html | $0.42 |
| CHARGER | 1 | CL05A106MP8NUB8 | 10µF | C307415 | $0.15 | $0.73 [5] | 0402 MLCC | https://www.lcsc.com/product-detail/C307415.html | $0.73 |
| CHARGER | 1 | TPS2553DRVR-1 |  | C411878 | $0.39 | $1.94 [5] | Load switch IC | https://www.lcsc.com/product-detail/C411878.html | $1.94 |
| CHARGER | 1 | CH32V003F4U6 |  | C5299908 | $0.32 | $1.58 [5] | Main MCU | https://www.lcsc.com/product-detail/C5299908.html | $1.58 |
| CHARGER | 1 | LESD5D5.0CT1G |  | C5199850 | $0.0168 | $0.84 [50] | TVS diode | https://www.lcsc.com/product-detail/C5199850.html | / |
| CHARGER | 1 | RB520SM-40T2R |  | C253514 | $0.03 | $0.56 [20] | Schottky diode | https://www.lcsc.com/product-detail/C253514.html | $0.56 |
| CHARGER | 4 | BWCD-L4.5W2.0H2.3 |  | C2826546 | $0.07 | $0.36 [5] | Pogopin | https://www.lcsc.com/product-detail/C2826546.html | $0.72 |
| CHARGER | 1 | section of USB cable |  |  |  |  | can be any USB cable; that got the ends stripped |  | / |
|  |  |  |  |  |  |  |  |  |  |
| ADDITIONAL PARTS (DEBUG PCB) | 1 | LESD5D5.0CT1G |  | C5199850 | $0.0166 | $0.83 [50] | TVS diode | https://www.lcsc.com/product-detail/C5199850.html | / |
| ADDITIONAL PARTS (DEBUG PCB) | 1 | RB520SM-40T2R |  | C253514 | $0.03 | $0.56 [20] | Schottky diode | https://www.lcsc.com/product-detail/C253514.html | / |
| ADDITIONAL PARTS (DEBUG PCB) | 2 | MK-12C02-G015 |  | C2911519 | $0.014 | $0.67 [5] | Slide Switch SPDT | https://www.lcsc.com/product-detail/C2911519.html | $0.67 |
| ADDITIONAL PARTS (DEBUG PCB) | 2 | HC-PM254-8.5H-1x3PW-02A |  | C22373927 | $0.09 | $0.46 [5] | 90° 2.54mm 1x3 HEADERS | https://www.lcsc.com/product-detail/C22373927.html | $0.46 |
| ADDITIONAL PARTS (DEBUG PCB) | 5 | FR4 Debug PCB |  |  | $2.00 | $2.00 |  | https://jlcpcb.com | $2.00 |
| ADDITIONAL PARTS (CHARGER) |  | Epoxy |  |  |  |  | mixed with white acrilyc paint (light diffusing) |  | - |
|  |  |  |  |  |  |  |  |  |  |
| GENERAL | 5 | Flex PCB PANEL |  |  | $41.42 | $41.42 |  | https://jlcpcb.com | $41.42 |
| GENERAL | - | 3D printed parts |  |  | $4.87 | $4.87 | see 3D-CAD/3D-Printed-PARTS | https://jlc3dp.com | $9.74 |
| GENERAL | 1 | Stencil |  |  | $3.07 | $3.07 |  | https://jlcpcb.com | $3.07
| GENERAL | 2 | neodymium magnets 5x5x5mm (cube) 10pcs |  |  |  | $4.53 | ($2.54 + $1.99 shipping) | https://fr.aliexpress.com/item/1005011587371110.html | $4.53 |
|  |  |  |  |  |  |  |  |  |  |
|  |  |  |  |  |  |  |  |  |  |
| SHIPPING (first order FR4 debug only + stencil) |  | JLCPCB |  |  | $1.50 x 2 |  |  |  | $3.00 |
| SHIPPING (second order FPC + 3D prints) |  | JLCPCB & 3DP |  |  | $1.50 |  |  |  | $1.50 |
| SHIPPING (first order: components) |  | LCSC (GSDL) |  |  | $10.20 |  |  |  | $10.20 |
|  |  |  |  |  |  |  |  |  |  |
| TOTAL (first order debug only) |  |  |  |  |  |  |  |  | $47.11 |
| TOTAL (second order FPC + 3D prints) |  |  |  |  |  |  |  |  | $52.66 |
|  |  |  |  |  |  |  |  |  |  |
| PROJECT GRAND TOTAL |  |  |  |  |  |  |  |  | $104.30 |


## Debug friendly FR4 board

Before ordering the flexible PCB, I validated the schematic and tested the firmware on a Debug-friendly board, on a cheap FR4 board. With its many test points, separated block design allowing easy cut traces and bodge wires, and also current metering and voltage probing, debugging selection switches and UART communication made the debugging process a lot easier:

<img width="4096" height="3072" alt="IMG_20261219_205206585" src="https://github.com/user-attachments/assets/36f39b41-a2f2-4634-9d9f-3a5553badabb" />

<img width="1967" height="1456" alt="Debug friendly FR4 3D" src="https://github.com/user-attachments/assets/e7fa400f-2be5-4859-83ed-bbff7da3f6f6" />

<img width="1800" height="1375" alt="Debug friendly FR4 3D back" src="https://github.com/user-attachments/assets/806b5b81-2c45-4fd1-982c-bc36c6f03cb4" />
<img width="1772" height="1482" alt="Debug friendly FR4 layout" src="https://github.com/user-attachments/assets/60dcf7fe-ba7e-4d32-8754-e6496f3b1ee7" />

I'm using my dual UPDI programmer and Serial communication debug tool I made for AngstromIO [^2], which explains the specific 'daugther board' footprint, but any UPDI programmer and USB to UART would work perfectly too.

# Sponsored by EasyEDA
<p align = "center">
  <img width="600" alt="image" src="https://github.com/user-attachments/assets/021e68ef-6025-4316-8b8e-f186353976a5" />
</p>

For the [2026 Spark contest](https://oshwlab.com/activities/easyeda-spark-2026) 



<br><br>

[^1]: Inspired from the **Seamless** font, a design by Michiel de Boer (_Pozy_): https://www.youtube.com/watch?v=RTB5XhjbgZA&t=6s and https://www.michieldb.nl/other/segments/
[^2]: more info on my other repository: https://github.com/Dieu-de-l-elec/AngstromIO-devboard
